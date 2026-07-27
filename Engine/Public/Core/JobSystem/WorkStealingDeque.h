#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <cstddef>
#include <type_traits>

template <typename T>
class CWorkStealingDeque
{
public:
	static constexpr std::size_t kCapacity = 4096;
	static_assert((kCapacity& (kCapacity - 1)) == 0, "kCapacity must be power of two");
	static_assert(std::is_trivially_copyable_v<T>,
		"Chase-Lev slots must contain an atomic trivially-copyable token");
	//기본 생성자
	CWorkStealingDeque() = default;
	//worker 스레드마다 1개씩 소유하는 개인 바구니. 여러 스레드가 이 객체의 주소를 잡고
	//동시에 접근하므로 복사/이동이 생기는 순간 "어느 바구니가 진짜인가"가 깨진다.
	//복사 생성 금지
	CWorkStealingDeque(const CWorkStealingDeque&) = delete;
	//대입 연산 금지
	CWorkStealingDeque& operator=(const CWorkStealingDeque&) = delete;
	//&& = rvalue 참조(이동). 스레드들이 주소를 잡고 있는 객체는 이사도 불가 — 이동 금지
	CWorkStealingDeque(CWorkStealingDeque&&) = delete;
	CWorkStealingDeque& operator=(CWorkStealingDeque&&) = delete;

	//push - bottom - top 과 capacity를 비교해서 용량이 남아있을 경우 push
	bool Push(T v)
	{
		std::int64_t b = m_iBottom.load(std::memory_order_relaxed);
		std::int64_t t = m_iTop.load(std::memory_order_acquire);
		if (b - t >= static_cast<std::int64_t>(kCapacity))
			return false;
		//짐을 먼저 싣고(슬롯 store), 그 다음 bottom+1을 release로 공표한다.
		//release인 이유: thief가 bottom 증가를 본 순간 push한 값도 함께 보여야 한다 — 순서가 뒤집히면 빈 슬롯을 훔친다.
		m_arrBuf[static_cast<std::size_t>(b) & (kCapacity - 1)].store(
			v, std::memory_order_relaxed);
		m_iBottom.store(b + 1, std::memory_order_release);
		return true;
	}
	//Pop - owner만 호출. 가장 최신 일감(bottom-1)을 가져간다 (LIFO).
	//잔량 2개 이상이면 CAS 없이 가져가고, 마지막 1개일 때만 top CAS로 Steal과 경합한다.
	//top을 쓰는 연산은 오직 CAS뿐 — bottom은 owner만 쓴다.
	bool Pop(T& out)
	{
		//현재 bottom 값 꺼내오기 bottom 값은 여백이기 때문에 -1로 실질 bottom 값을 꺼내온다. 
		std::int64_t b = m_iBottom.load(std::memory_order_relaxed) - 1;
		m_iBottom.store(b, std::memory_order_release);
		//예약 공표(bottom 내려쓰기)가 top 읽기보다 먼저 전 세계에 보이게 강제한다.
		//없으면: 낡은 top으로 잔량을 과대평가해 t != b라 착각하고 CAS 없이 가져가는 동안
		//thief가 같은 칸을 CAS로 가져가 같은 job이 두 번 실행된다.
		std::atomic_thread_fence(std::memory_order_seq_cst);
		std::int64_t t = m_iTop.load(std::memory_order_relaxed);
		//t > b = 애초에 비어 있었음 → bottom을 top으로 복원(빈 정규형)하고 false
		if (t > b)
		{
			m_iBottom.store(t, std::memory_order_release);
			return false;
		}
		const T value = m_arrBuf[static_cast<std::size_t>(b) & (kCapacity - 1)].load(
			std::memory_order_acquire);
		//t != b라는 뜻은 남아있는 work가 있다라는 뜻이기 때문에 m_arrBuf에 있던 work를 out에 넘겨줌
		if (t != b)
		{
			//넘겨 주고 return true
			out = value;
			return true;
		}
		const std::int64_t iLastIndex = t;
		//마지막 1개 — Steal과 경합. CAS = "top이 아직 t면 t+1로": 그대로면 성공(내 소유), 달라졌으면 실패(thief가 먼저).
		//실패 시 t가 현재 값으로 덮여 오염되기 때문에 복원용으로 iLastIndex를 따로 보관한다.
		//order 두 개 = 성공 시 seq_cst / 실패 시 relaxed.
		bool ok = m_iTop.compare_exchange_strong(
			t, t + 1,
			std::memory_order_seq_cst,
			std::memory_order_relaxed);
		//승패 무관 복원: 일감은 어느 쪽이든 나갔으므로 bottom == top 빈 정규형으로 되돌린다.
		m_iBottom.store(iLastIndex + 1, std::memory_order_release);
		if (ok)
			out = value;
		return ok;
	}
	//Steal - thief(다른 worker)가 호출. 가장 오래된 일감(top)을 가져간다 (FIFO).
	//thief는 여럿일 수 있으므로 가져가기는 잔량과 무관하게 항상 CAS다 — 그대로면 성공, 달라졌으면(누가 먼저 다녀감) 실패.
	bool Steal(T& out)
	{
		std::int64_t t = m_iTop.load(std::memory_order_acquire);
		//top 읽기와 bottom 읽기 사이의 순서 고정 — Pop의 예약 공표(bottom 내려쓰기)를 놓치고
		//낡은 bottom으로 잔량을 과대평가하지 않게 한다.
		std::atomic_thread_fence(std::memory_order_seq_cst);
		std::int64_t b = m_iBottom.load(std::memory_order_acquire);
		//steal할 거 없음. 
		if (t >= b)
			return false;
		//m_arrBuf에 저장되어있던 값 가지고 오기
		const T value = m_arrBuf[static_cast<std::size_t>(t) & (kCapacity - 1)].load(
			std::memory_order_acquire);
		if (!m_iTop.compare_exchange_weak(
			t, t + 1,
			std::memory_order_seq_cst,
			std::memory_order_relaxed))
			return false;
		out = value;
		return true;
	}

	std::int64_t SizeApprox() const
	{
		std::int64_t b = m_iBottom.load(std::memory_order_relaxed);
		std::int64_t t = m_iTop.load(std::memory_order_relaxed);
		return (b >= t) ? (b - t) : 0;
	}

private:
	alignas(64) std::atomic<std::int64_t> m_iBottom{ 0 };
	alignas(64) std::atomic<std::int64_t> m_iTop{ 0 };
	std::array<std::atomic<T>, kCapacity> m_arrBuf{};
};