Session - 자료구조·알고리즘의 본질을 Winters 13개 도메인으로 재유도하는 학습 포털 구현

좌표: 이해→환전 · 축: CS 기본기 × Winters 실코드 × 면접 발화

관련: `.md/interview/cards/11_자료구조_알고리즘_본질_Winters실물.html`, `.md/interview/engine/CONQUEST_01~13`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`

# 1. 문제와 성공 기준

① 현재 HTML은 `미리 아는 것·비용 이동·불변식·물리·가지치기`와 사례 12개를 잘 설명하지만, Winters 핵심 13개 도메인을 같은 축으로 전부 펼치는 지도와 실제 봇 의사결정의 정확한 구조가 없다.  
② 기존 2MB급 포털을 복제하거나 개념 목록만 늘리면 탐색 비용이 커지고, “잊어도 다시 유도한다”는 목적과 충돌한다.  
③ 모든 내용을 `문제 → 미리 심은 지식 → 불변식 → 안 하는 일 → 이동한 비용 → 물리적 결과 → 검증·깨지는 조건` 한 줄로 관통시킨다. 단 “안 보는 법”은 강력한 최적화 휴리스틱이지 모든 알고리즘의 문자 그대로의 정의는 아니다.  
④ `속도=정보량`, `모든 알고리즘=가지치기`, `이름만 읽으면 충분` 같은 강한 문장은 유지 비용·지역성·변환/재사용·부작용 확인을 포함하도록 경계를 세운다.  
⑤ 결과물은 외부 의존성 없는 단일 HTML로 유지한다. 화면 가독성·브라우저 기본 찾기·native `details`·인쇄를 사용하고, 검색/필터 JavaScript·학습 상태 저장·새 프레임워크는 추가하지 않는다.  

성공 기준:

- 13개 핵심 도메인이 각각 쉬운 비유, 미리 아는 것, 안 하는 일, 이동한 비용, 불변식, 실코드 앵커, 면접 한 문장, 깨지는 조건을 가진다.
- C1~C8을 compact lens table로 연결한다.
- AI는 단일 선형 파이프라인으로 그리지 않는다. `Dead 선행 guard`, `30Hz 전술 Perception·Utility evidence`, `기본 0.20초 macro snapshot·influence·정규 판단`, `LaneCombat 안의 stored-score→Brain`, `Recall·Emergency·Combo·Debug 우회 경로`, `GameCommand → authoritative executor`를 분리한다.
- `ChampionAIPerception`, `ChampionAIBrainInput`, `State/Intent/Action`의 현재 필드·열거형을 빠짐없이 묶어 설명한다.
- `selfGold/enemyGold`는 wallet이 아닌 관찰 가능한 구매 가치, Brain은 stateless이고 상태는 Component 소유, Decision brain은 현재 RuleBased fallback이라는 경계를 명시한다.
- native `details` 인쇄 노출과 HTML ID/링크 무결성을 검증한다.

# 2. 구현 계획

## 2.1 기존 파일: `.md/interview/cards/11_자료구조_알고리즘_본질_Winters실물.html`

구현은 §2.2의 `기존 코드`/`아래에 추가`/`아래로 교체` fenced block만 적용한다. 새 JavaScript는 만들지 않고 기존 인쇄 버튼과 native `details`를 사용한다. 아래 매트릭스는 §2.2 HTML 카드의 completeness 계약이다.

13개 도메인 내용 계약:

| # | 도메인 | 쉬운 비유·지식·피한 일·비용 | 불변식·canonical 코드 앵커 | 수치 경계·깨지는 조건 | 면접 한 문장 |
|---|---|---|---|---|---|
| 01 | Frame · Tick · Game Loop | 화면을 만드는 시계와 진실을 만드는 시계. budget·고정 순서를 알아 무제한 dt와 단계 혼합을 막고 이산화 지연을 낸다. | Client frame과 Server truth 분리. `Client/Private/main.cpp`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Core/Determinism/DeterministicTime.h` | 30Hz=`33.333ms`; `16.67ms`는 60FPS 목표의 산술 예시이지 현재 측정값이 아니다. p99만으로 max를 숨기면 깨진다. | “Frame은 화면 한 장, Tick은 진실 한 칸이며 서로 다른 예산과 책임으로 측정합니다.” |
| 02 | Performance Numbers | 체온 한 번이 아니라 분포·scope·counter를 알아 노이즈 최적화를 피하고 계측·반복 비용을 낸다. | 같은 binary/replay/설정 비교. `Engine/Private/Core/Profiler/CPUProfiler.cpp`, `Tools/Profiler/analyze_profiler_capture.py`, `Tools/Harness/GameRoomBotMatchSoak.cpp` | `-75.5%`=Update scope, 전체 FPS 아님. `0.0675ms`=Scheduler 전체 scope. | “개선율보다 먼저 분모·scope·median/p95/p99/max를 고정합니다.” |
| 03 | Engine Architecture · Boundary | 도시의 관할 구역처럼 truth/표현/실행 소유자를 알아 중복 truth와 역방향 include를 막고 interface·변환 비용을 낸다. | Shared→Server truth, Engine generic ability, Client visual. `Engine/Include/Engine.vcxproj`, `Shared/GameSim/Include/GameSim.vcxproj`, `Client/Include/Client.vcxproj`, `Server/Include/Server.vcxproj` | 정적 include 0은 semantic coupling 0을 증명하지 않는다. | “기능 이름이 아니라 최종 결정을 누가 소유하는지로 계층을 나눴습니다.” |
| 04 | ECS · EntityHandle | 같은 서류를 같은 서랍에, 방 번호+입실 회차를 적어 선형 조회와 stale pointer를 막고 sparse/dense·generation 유지 비용을 낸다. | sparse↔dense 일치, handle generation==slot generation. `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/World.h` | O(1)은 자료 이동까지 공짜가 아니다. production CommandBuffer 연결은 별도다. | “sparse-set으로 연속 순회하고 index+generation으로 재사용된 슬롯의 낡은 참조를 O(1)에 거절합니다.” |
| 05 | Lifetime · Ownership · Memory | 열쇠 주인과 방문객을 구분해 dangling·반복 allocation을 막고 refcount/pool/drain 비용을 낸다. | owner가 observer보다 오래 산다. `Engine/Public/Framework/CEngineApp.h`, `Engine/Private/Framework/CEngineApp.cpp`, `Engine/Private/Scene/Scene_Manager.cpp` | headless 54k tick 수치가 Client/GPU leak까지 증명하지 않는다. | “수명은 delete 문법이 아니라 owner·observer·파괴 thread·drain 순서의 계약입니다.” |
| 06 | JobSystem · Scheduler | 고정 직원과 개인 바구니를 알아 thread 생성·중앙 queue 경합을 줄이고 submit/atomic/steal/join 비용을 낸다. | last item 단일 소유, 누락·중복 0. `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h` | `+25.4%`=synthetic throughput, LoL FPS 아님. 실제 Scheduler 전체 scope `0.0675ms`. | “JobSystem 구현보다 중요한 판단은 작업이 고정비를 이길 만큼 큰지 측정하는 것입니다.” |
| 07 | Renderer · RHI · GPU | 감독(Renderer)·공용 대본(RHI)·통역(backend)을 나눠 중복 draw/pose와 API 노출을 막고 abstraction·state tracking 비용을 낸다. | Renderer=what, RHI/backend=how. `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Client/Private/Scene/Scene_InGameRender.cpp` | DX12 backend 존재≠production parity. `-75.5%`는 CPU Update. | “CPU/GPU scope를 나눠 중복 pose 계산만 제거하고 production DX11은 유지했습니다.” |
| 08 | Resource · Asset Pipeline | 영업 전에 재료를 손질해 runtime import/parsing을 막고 cook·version migration·disk 비용을 낸다. | header/version/layout/hash 검증. `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/AssetFormat/Mesh/WMeshLoader.cpp` | `48.1배`=geometry-only, 전체 모델 압축률 아님. 27종은 2026-04 batch. | “무거운 해석과 실패를 offline cook으로 옮기고 runtime은 versioned blob만 읽게 했습니다.” |
| 09 | UI · Tools · Editor | 계기판·정비 도구·설계실을 나눠 gameplay truth 중복과 FX 하드코딩을 막고 view state·저작·검증 비용을 낸다. | Server cue→Client view→Engine draw. `Engine/Private/Editor/ImGuiLayer.cpp`, `Engine/Private/Renderer/UIRenderer.cpp`, `Engine/Private/Manager/UI/UI_Manager.cpp`, `Client/Private/UI` | `13/112/452`=2026-07-12 production WFX audit, 현재 143파일 전부 아님. | “UI는 truth를 만들지 않고 Client view state를 Engine이 그리며 Tool은 그 경로를 관찰·저작합니다.” |
| 10 | Server Authority · GameSim | 심판만 득점판을 바꾼다는 지식으로 client/bot의 직접 월드 수정을 막고 왕복 지연·검증 비용을 낸다. | Input/Bot→GameCommand→Server truth→Snapshot/Event. `Server/Private/Game/GameRoomCommands.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Server/Private/Game/GameRoomReplication.cpp` | `54,000`=accelerated 10-bot run, online soak 아님. p99와 max/miss를 같이 공개한다. | “사람과 봇 모두 같은 GameCommand 검증 관문을 지나고 Server만 결과를 확정합니다.” |
| 11 | Network · Replication | 배송(transport)과 보낼 목록(replication)을 구분해 매번 모든 상태와 중복 event를 피하고 header/ACK/reassembly/traffic 비용을 낸다. | 지속=Snapshot, 한 번=Event, `(connectionId,generation)` owner-tick 재검증. `Shared/Network/PacketEnvelope.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Game/GameRoomReplication.cpp` | `19,808B`=2026-07-13 replay v1 Snapshot p95, 현재 HEAD 아님. | “Transport는 바이트를 옮기고 Replication은 무엇을 보낼지 결정하므로 payload diet가 encode 병렬화보다 먼저였습니다.” |
| 12 | Determinism · Replay | 두 공연의 대사뿐 아니라 장부까지 지문으로 대조해 눈으로 전체 상태를 비교하는 일을 피하고 hash/keyframe/storage 비용을 낸다. | 같은 시작+입력+순서→같은 stream/world bytes. `Shared/GameSim/Core/Determinism/DeterministicTime.h`, `Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h`, `Server/Private/Game/ReplayRecorder.cpp` | padding drift `393B→26B→0`; cross-platform bit determinism 증명 아님. | “외부 Replay와 내부 World keyframe을 따로 hash해 보이는 결과와 숨은 상태를 함께 검증했습니다.” |
| 13 | AI · Navigation · Movement | 판단자·길찾기·발을 나누고 관찰 가능 사실·cadence·진전 기준을 알아 특권 열람·매 tick 전체 path·제자리 흔들림을 피하며 cache·근사 비용을 낸다. | command-only writer, progress≥5cm. `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Shared/GameSim/Systems/ChampionAI/ChampionAIPerception.h`, `Server/Private/Game/GameRoomNav.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp` | 기본 `0.20s`, last-seen `5s`, path build `4/tick`, `90 tick`=Retreat liveness criterion. | “봇은 관찰 가능한 사실로 판단해 GameCommand만 만들고, 길과 실제 이동은 별도 계층이 확정합니다.” |

# 2.2 실제 적용 블록

아래 블록만 적용한다. 산문은 구현 대체물이 아니다.

## 기존 코드: 화면 스타일 앵커

```html
code{font:7.9px var(--mono);background:var(--faint);padding:.2mm 1mm}
@page{size:A4;margin:11mm 9mm}
```

## 아래로 교체: 화면·도메인 카드·인쇄 스타일

```html
code{font:7.9px var(--mono);background:var(--faint);padding:.2mm 1mm}
.verdict{border:2px solid var(--ink);padding:3mm;margin:0 0 4mm;background:#fff;display:grid;grid-template-columns:1.1fr 1.9fr;gap:3mm}
.verdict h2{font:800 13px/1.25 var(--kr);margin-bottom:1mm}
.verdict p{font:8.5px/1.6 var(--kr)}
.master{font:700 9px/1.6 var(--mono);background:var(--ink);color:#fff;padding:2.5mm;align-self:stretch;display:flex;align-items:center}
.refine{display:grid;grid-template-columns:repeat(3,1fr);gap:2mm;margin:2.5mm 0 0}
.refine>div{border:.5px solid var(--hair);padding:2mm;font:8px/1.5 var(--kr)}
.lens td:first-child{font:700 8px var(--mono);white-space:nowrap}
.domain-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:2.4mm;margin:0 0 3mm}
.domain-card{border:.6px solid var(--hair);background:#fff;break-inside:avoid}
.domain-card[open]{border-color:var(--ink)}
.domain-card summary{cursor:pointer;list-style:none;padding:2.3mm 2.6mm;display:flex;align-items:baseline;gap:2mm;background:var(--faint);font:700 9px/1.35 var(--kr)}
.domain-card summary::-webkit-details-marker{display:none}
.domain-card summary::before{content:"＋";font:700 9px var(--mono);width:3mm}
.domain-card[open] summary::before{content:"－"}
.domain-card summary:focus-visible{outline:2px solid var(--go);outline-offset:2px}
.domain-no{font:700 7.4px var(--mono);color:var(--grey);white-space:nowrap}
.chips{margin-left:auto;display:flex;gap:1mm;flex-wrap:wrap;justify-content:flex-end}
.chip{border:.4px solid var(--hair);padding:.3mm 1mm;font:700 6.6px/1.2 var(--mono);color:var(--grey);background:#fff}
.domain-body{padding:2.4mm 2.8mm}
.fold{display:grid;grid-template-columns:24mm 1fr;font:8px/1.5 var(--kr);border-top:.4px solid var(--hair)}
.fold dt,.fold dd{padding:1.1mm 0;border-bottom:.4px solid var(--faint)}
.fold dt{font:700 7.2px/1.45 var(--mono);color:var(--grey);padding-right:2mm}
.fold dd code{overflow-wrap:anywhere}
.say{border-left:2px solid var(--go);padding:1.5mm 2mm;margin-top:1.5mm;font:8.3px/1.55 var(--kr);background:#f5fbf8}
.flow{font:8px/1.55 var(--mono);white-space:pre-wrap;background:#101216;color:#f6f7f8;padding:3mm;margin:2.5mm 0;overflow-wrap:anywhere}
.field-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:2mm}
.field-box{border:.5px solid var(--hair);padding:2mm;break-inside:avoid}
.field-box h3{font:700 8px/1.4 var(--mono);margin-bottom:1mm}
.field-box p{font:8px/1.55 var(--kr)}
.field-box code{line-height:1.7;overflow-wrap:anywhere}
.practice{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:2mm;margin-top:3mm}
.practice>div{border:.5px solid var(--hair);padding:2.4mm;font:8.2px/1.6 var(--kr);break-inside:avoid}
.practice h3{font:700 8.5px/1.4 var(--mono);margin-bottom:1mm}
@media screen{
 body{padding:22px}
 .bar,.nav,.sheet{max-width:1180px}
 .sheet{padding:38px 44px}
 .top h1{font-size:30px}.top p{font-size:12px}
 .axes>div,.refine>div{font-size:13px}.axes b{font-size:13px}
 .dh{font-size:17px;margin-top:32px}.dh s{font-size:12px}
 .lead{font-size:14px}table{font-size:13px}th{font-size:12px}td.k{font-size:13px}
 .easy,.core,.qa,.warn,.scan,.end{font-size:13px}.num,.ax,.trap{font-size:12px}
 .domain-card summary{font-size:14px}.domain-no{font-size:11px}.chip{font-size:10px}
 .fold{font-size:13px;grid-template-columns:118px 1fr}.fold dt{font-size:11px}
 .say{font-size:13px}.flow{font-size:12px}.field-box h3{font-size:12px}.field-box p{font-size:13px}
 .practice>div{font-size:13px}.practice h3{font-size:12px}
}
@media(max-width:900px){
 body{padding:0}.sheet{padding:24px 18px}.bar,.nav{margin:0;border-left:0;border-right:0}
 .axes,.verdict,.refine,.domain-grid,.field-grid,.practice{display:grid;grid-template-columns:1fr}
 .cols{column-count:1}.fold{grid-template-columns:92px 1fr}.dh{align-items:flex-start;flex-direction:column}
 table{display:block;overflow-x:auto}
}
@media print{
 details>summary{display:none!important}
 details>.domain-body{display:block!important}
 .domain-grid{display:block}.domain-card{margin-bottom:2mm}
}
@page{size:A4;margin:11mm 9mm}
```

## 기존 코드: 내비게이션

```html
<div class="nav">
<a href="#d0">D0 왜 존재하는가</a><a href="#d1">D1 지식의 배치</a><a href="#d2">D2 비용의 이동</a>
<a href="#d3">D3 불변식</a><a href="#d4">D4 물리</a><a href="#d5">D5 알고리즘=안 보는 법</a>
<a href="#d6">D6 Winters 해부 12</a><a href="#d7">D7 재유도·면접 연결</a>
</div>
```

## 아래로 교체: 내비게이션

```html
<div class="nav">
<a href="#verdict">판정</a><a href="#d0">본질 5축</a><a href="#c8">C1~C8 렌즈</a>
<a href="#domains">Winters 13도메인</a><a href="#ai">봇 의사결정 해부</a>
<a href="#d6">실물 사례 12</a><a href="#d7">재유도·면접</a>
<span style="margin-left:auto;color:var(--grey)">찾기: Ctrl+F · 카드는 summary로 접고 펼침</span>
</div>
```

## 기존 코드: 상단 세 축 마지막 블록

```html
<div><b>일은 사라지지 않는다</b>미리 낼까(쿡)·나눠 낼까(amortized)·미룰까(lazy)·안 낼까(제거). 시간축 위의 위치를 고르는 게 설계.</div>
</div>
```

## 아래로 교체: 판정과 정밀 보정 추가

```html
<div><b>일은 사라지지 않는다</b>미리 낼까(쿡)·나눠 낼까(amortized)·미룰까(lazy)·안 낼까(제거). 시간축 위의 위치를 고르는 게 설계.</div>
</div>

<div class="verdict" id="verdict">
<div>
<h2>판정 · 방향은 맞다</h2>
<p>특히 <b>“미리 아는 것 → 그래서 안 하는 일 → 옮겨간 비용 → 구조를 낳은 문제”</b> 네 줄은 정의를 외우는 대신 설계를 다시 만들어내게 하는 좋은 축이다. Winters의 세대 핸들·lazy pose·GameCommand·A*가 같은 문장으로 재유도된다.</p>
</div>
<div class="master">문제 → 미리 심은 지식 → 지켜야 할 불변식 → 생략·재사용할 일 → 옮겨간 비용 → 캐시·CPU·GPU·네트워크의 물리적 결과 → 측정과 반례</div>
</div>
<div class="refine">
<div><b>보정 1 · 속도는 정보량 하나가 아니다</b><br>지식을 많이 심을수록 조회는 빨라질 수 있지만, 갱신·메모리·캐시 비용도 커진다. 정확한 식은 “접근 패턴에 맞는 지식의 이득 − 유지 비용”이다.</div>
<div><b>보정 2 · 안 보는 법은 강력한 휴리스틱</b><br>가지치기·컬링·lazy는 큰 승리의 공통점이다. 그러나 정렬·변환·동기화처럼 일을 전부 하되 배치·순서·재사용으로 이기는 알고리즘도 있다.</div>
<div><b>보정 3 · 이름은 독해의 시작</b><br>이름 연결로 기능 가설을 세운 뒤 writer/reader, 조건, 부작용, 소유권, 실패 경로로 검증해야 한다. 좋은 이름도 틀린 구현을 대신하지 못한다.</div>
</div>
```

## 기존 코드: D5 제목

```html
<div class="dh" id="d5"><span>D5 · 축⑤ 알고리즘 = 자료구조가 아는 것으로 "안 볼 곳"을 잘라내는 절차</span><s>속도 = 안 하는 일의 양</s></div>
```

## 아래로 교체: 과잉 일반화 제거

```html
<div class="dh" id="d5"><span>D5 · 축⑤ 강력한 최적화 휴리스틱 = 안 볼 곳·다시 할 일을 줄인다</span><s>생략 · 배치 · 재사용 · 근사</s></div>
```

## 기존 코드: D1 제목의 압축 명제

```html
<div class="dh" id="d1"><span>D1 · 축① 자료구조는 "무엇을 미리 알고 있는가"다</span><s>알고리즘의 빠르기 = 구조가 아는 정보의 양</s></div>
```

## 아래로 교체: 정보 이득과 유지 비용을 함께 표기

```html
<div class="dh" id="d1"><span>D1 · 축① 자료구조는 "무엇을 미리 알고 있는가"다</span><s>실제 이득 = 활용한 정보 − 유지·이동 비용</s></div>
```

## 기존 코드: D4의 기계 고정 물리 문장

```html
<div class="lead">빅오는 <b>성장률</b>이지 시간이 아니다. 실제 시간은 메모리 계층이 정한다. L1 약 4사이클 / L2 약 12 / L3 약 40 / DRAM 약 200사이클, 캐시 라인 64바이트, 프리페처는 <b>순차 접근만</b> 예측한다. 그래서 배열 순회는 미스가 숨고, 포인터 추적은 미스를 산다. <b>list가 삽입 O(1)인데도 vector에 지는 이유가 전부 여기 있다.</b></div>
```

## 아래로 교체: 기계 의존 경계를 포함한 물리 문장

```html
<div class="lead">빅오는 <b>성장률</b>이지 시간이 아니다. 실제 시간은 메모리 계층·분기·컴파일러·데이터 크기가 정한다. 현대 데스크톱 CPU에서 L1 hit는 보통 한 자릿수 cycle, DRAM miss는 수십~수백 cycle 규모이고 cache line은 흔히 64바이트지만, 정확한 값은 CPU마다 다르다. 프리페처는 순차 접근뿐 아니라 일부 규칙적 stride도 학습하지만 예측하기 어려운 포인터 추적에는 약하다. 그래서 배열 순회는 latency를 숨기기 쉽고 list는 삽입 O(1)이어도 실제 접근 패턴에서 vector에 질 수 있다. <b>후보는 복잡도로 좁히고 승자는 목표 기계에서 측정한다.</b></div>
```

## 기존 코드: 13도메인 삽입 앵커

```html
<div class="lead">그래서 최적화의 순서가 정해진다 — <b>① 안 할 수 있나(제거·컬링) → ② 미룰 수 있나(lazy) → ③ 미리 할 수 있나(cook) → ④ 그제야 빠르게(SIMD·병렬).</b> 대부분의 큰 승리는 ①에서 나오고, ④는 마지막이다. -75.5%는 계산을 빠르게 한 게 아니라 <b>안 한 것</b>이었다.</div>
```

## 아래에 추가: C1~C8 · Winters 13도메인 · AI 실코드 해부

```html
<div class="dh" id="c8"><span>C1~C8 · 문제를 다시 만드는 여덟 렌즈</span><s>축은 답이 아니라 호출 질문이다</s></div>
<table class="lens">
<tr><th>축</th><th>한 문장</th><th>처음 던질 질문</th><th>Winters 앵커</th></tr>
<tr><td>C1</td><td>기준계·단위·관찰 시점</td><td>무엇을 기준으로, 어느 시점에, 무슨 단위로 보나?</td><td>30Hz tick · serverTick · frame scope</td></tr>
<tr><td>C2</td><td>계산보다 데이터 이동</td><td>연산보다 cache miss·복사·왕복이 더 비싼가?</td><td>dense ComponentStore · cooked blob</td></tr>
<tr><td>C3</td><td>공유·경합·경계 비용</td><td>누가 무엇을 공유하고, 누가 직렬화하나?</td><td>work stealing · Server single writer</td></tr>
<tr><td>C4</td><td>수명·소유권·관찰 가능 상태</td><td>누가 만들고 파괴하며, 참조는 언제까지 유효한가?</td><td>generation handle · shutdown drain</td></tr>
<tr><td>C5</td><td>이산화·근사·오차 예산</td><td>연속 현실을 어디서 자르고 얼마까지 틀려도 되나?</td><td>30Hz · 0.20s cadence · NavGrid</td></tr>
<tr><td>C6</td><td>탐색 공간 가지치기</td><td>가능한 경우 중 무엇을 계산하지 않을 것인가?</td><td>A* · frustum · move ordering</td></tr>
<tr><td>C7</td><td>권위·일관성·복구</td><td>충돌한 상태 중 누가 진실이고 어떻게 되돌리나?</td><td>GameCommand · Snapshot/Event · Recall</td></tr>
<tr><td>C8</td><td>검증 가능성·관측 대역폭</td><td>무엇으로 가장 빨리 반증하고 경계를 보존할까?</td><td>trace · replay hash · p99/max</td></tr>
</table>

<div class="dh" id="domains"><span>Winters Engine 핵심 13도메인</span><s>모든 카드를 같은 재유도 문법으로 읽는다</s></div>
<div class="lead"><b>읽는 순서:</b> 쉬운 비유로 그림을 만들고 → 구조가 미리 아는 정보를 찾고 → 그 정보로 피한 일을 찾고 → 다른 곳으로 옮겨간 비용을 낸 뒤 → 불변식과 실코드로 사실 여부를 확인한다. 마지막에는 반드시 “언제 틀리는가”와 면접 한 문장까지 닫는다.</div>

<div class="domain-grid">
<details class="domain-card" open><summary><span class="domain-no">01</span>Frame · Tick · Game Loop<span class="chips"><i class="chip">C1</i><i class="chip">C5</i><i class="chip">C7</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>Frame은 카메라가 사진 한 장을 만드는 시계, Tick은 심판이 경기 장부를 한 칸 확정하는 시계다. 사진이 많다고 판정이 더 자주 바뀌는 것은 아니다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>Client frame 단계와 Server tick 순서, 30Hz의 고정 <code>kFixedDt=1/30</code>, 각 예산.</dd>
<dt>안 하는 일</dt><dd>가변 dt로 규칙이 흔들리는 일, 입력·시뮬·복제 순서가 뒤섞이는 일을 막는다.</dd>
<dt>이동한 비용</dt><dd>연속 시간을 33.333ms 칸으로 자른 입력 지연·양자화와 accumulator/보간 관리.</dd>
<dt>불변식</dt><dd>Client는 화면을 만들고 Server tick만 gameplay truth를 확정한다. 같은 tick에는 같은 단계 순서를 지킨다.</dd>
<dt>물리적 결과</dt><dd>30Hz Server tick 산술 budget은 <b>33.333ms</b>. 60FPS의 <b>16.67ms</b>는 목표 예시이지 현재 측정값이 아니다.</dd>
<dt>실코드</dt><dd><code>Client/Private/main.cpp</code> · <code>Engine/Private/Framework/CEngineApp.cpp</code> · <code>Server/Private/Game/GameRoomTick.cpp</code> · <code>Shared/GameSim/Core/Determinism/DeterministicTime.h</code></dd>
<dt>깨지는 조건</dt><dd>frame과 tick을 같은 숫자로 말하거나 p99만 보고 max/deadline miss를 숨기면 모델이 깨진다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — Frame은 화면 한 장, Tick은 진실 한 칸이며 서로 다른 예산과 책임으로 측정합니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">02</span>Performance Numbers<span class="chips"><i class="chip">C1</i><i class="chip">C8</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>사람의 건강을 체온 한 번으로 단정하지 않듯, 성능도 평균 하나가 아니라 평소·꼬리·최악과 측정 범위를 함께 본다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>같은 binary·replay·해상도·설정, warm-up, sample count, CPU/GPU scope, median/p95/p99/max.</dd>
<dt>안 하는 일</dt><dd>노이즈를 개선으로 착각하거나 한 구간의 개선을 전체 FPS로 부풀리는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>상시 profiler scope, timestamp, 반복 capture와 분석 비용을 낸다.</dd>
<dt>불변식</dt><dd>Before/After는 같은 조건과 같은 분모로 비교하고, 숫자에는 “증명하지 않는 것”을 붙인다.</dd>
<dt>물리적 결과</dt><dd>Lazy Pose <b>0.723→0.177ms(-75.5%)</b>는 CPU Update scope. Scheduler <b>0.0675ms</b>는 전체 Scheduler scope다.</dd>
<dt>실코드</dt><dd><code>Engine/Private/Core/Profiler/CPUProfiler.cpp</code> · <code>Tools/Profiler/analyze_profiler_capture.py</code> · <code>Tools/Harness/GameRoomBotMatchSoak.cpp</code></dd>
<dt>깨지는 조건</dt><dd>한 번의 실행, 다른 설정, throughput과 latency 혼동, CPU와 GPU 합산은 결론을 무너뜨린다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 개선율보다 먼저 분모·scope·median/p95/p99/max를 고정합니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">03</span>Engine Architecture · Boundary<span class="chips"><i class="chip">C3</i><i class="chip">C7</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>도시는 부서 이름이 아니라 최종 결재권으로 나뉜다. 교통국이 병원 기록까지 확정하면 두 개의 진실이 생긴다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>Shared=규칙 계약, Server=truth, Engine=제품을 모르는 실행 능력, Client=표현, Tools=저작·검증.</dd>
<dt>안 하는 일</dt><dd>게임 결과의 이중 권위와 Engine의 LoL 제품 의존, Client public API의 DX11 누출을 막는다.</dd>
<dt>이동한 비용</dt><dd>계층 사이 DTO·interface·adapter와 경계 검증 비용을 낸다.</dd>
<dt>불변식</dt><dd>Shared/GameSim은 Engine·Client·Renderer·UI를 모르고, Server는 Client visual에 의존하지 않는다.</dd>
<dt>물리적 결과</dt><dd>경계가 좁을수록 빌드·교체·테스트 조합이 줄지만 변환과 간접 호출은 늘 수 있다.</dd>
<dt>실코드</dt><dd><code>Engine/Include/Engine.vcxproj</code> · <code>Shared/GameSim/Include/GameSim.vcxproj</code> · <code>Client/Include/Client.vcxproj</code> · <code>Server/Include/Server.vcxproj</code></dd>
<dt>깨지는 조건</dt><dd>정적 include 0건이 semantic coupling 0을 뜻하지 않는다. 현재 GameSim World alias 같은 잔여 경계도 숨기지 않는다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 기능 이름이 아니라 최종 결정을 누가 소유하는지로 계층을 나눴습니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">04</span>ECS · EntityHandle<span class="chips"><i class="chip">C2</i><i class="chip">C4</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>같은 서류는 같은 서랍에 모아 한 번에 읽고, 사람을 찾을 때는 호텔 방 번호뿐 아니라 “몇 번째 투숙객인지”도 적는다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd><code>sparse[entity]→dense index</code>, dense/data의 연속 배치, slot 재사용 횟수인 generation.</dd>
<dt>안 하는 일</dt><dd>컴포넌트 선형 검색과 재사용된 주소를 옛 객체로 오인하는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>sparse/dense/data 세 배열, swap-remove 시 이동, slot당 generation과 접근마다 비교 1회를 낸다.</dd>
<dt>불변식</dt><dd><code>sparse[dense[i]]==i</code>, handle generation과 slot generation이 같을 때만 유효하다.</dd>
<dt>물리적 결과</dt><dd>조회는 O(1), 같은 컴포넌트 순회는 연속 메모리라 cache line을 잘 쓴다.</dd>
<dt>실코드</dt><dd><code>Engine/Public/ECS/ComponentStore.h</code> · <code>Engine/Public/ECS/Entity.h</code> · <code>Engine/Public/ECS/World.h</code></dd>
<dt>깨지는 조건</dt><dd>안정 주소·정렬 순서가 필요하면 swap-remove가 틀릴 수 있다. O(1)이 자료 이동까지 공짜라는 뜻은 아니다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — sparse-set으로 연속 순회하고 index+generation으로 재사용된 슬롯의 낡은 참조를 O(1)에 거절합니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">05</span>Lifetime · Ownership · Memory<span class="chips"><i class="chip">C4</i><i class="chip">C8</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>열쇠를 가진 집주인, 잠깐 보는 방문객, 문 닫기 전에 모두 나가게 하는 관리인을 구분하는 문제다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>누가 owner인지, observer는 언제까지 유효한지, 마지막 사용 thread와 shutdown 순서.</dd>
<dt>안 하는 일</dt><dd>dangling callback, double delete, hot path의 반복 allocation을 피한다.</dd>
<dt>이동한 비용</dt><dd>필요한 곳의 refcount, pool/free-list의 capacity, worker·loader·session drain 비용을 낸다.</dd>
<dt>불변식</dt><dd>owner가 observer보다 오래 살고, callback producer를 먼저 멈춘 뒤 consumer와 resource를 파괴한다.</dd>
<dt>물리적 결과</dt><dd>hot Entity는 generation handle, 비동기 Session은 shared ownership, 반복 객체는 pool로 비용 위치가 달라진다.</dd>
<dt>실코드</dt><dd><code>Engine/Public/Framework/CEngineApp.h</code> · <code>Engine/Private/Framework/CEngineApp.cpp</code> · <code>Engine/Private/Scene/Scene_Manager.cpp</code></dd>
<dt>깨지는 조건</dt><dd>54,000-tick headless memory 안정성이 Client renderer와 GPU resource leak까지 증명하지 않는다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 수명은 delete 문법이 아니라 owner·observer·파괴 thread·drain 순서의 계약입니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">06</span>JobSystem · Scheduler<span class="chips"><i class="chip">C2</i><i class="chip">C3</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>매 주문마다 직원을 새로 뽑지 않고 고정 직원에게 개인 바구니를 준다. 한가한 직원만 남의 오래된 일을 훔친다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>worker별 4,096-slot Chase–Lev deque, owner bottom/thief top, pooled Fiber 64개.</dd>
<dt>안 하는 일</dt><dd>매 frame thread 생성, 모든 작업의 중앙 queue 경합, lock-free node reclamation을 피한다.</dd>
<dt>이동한 비용</dt><dd>submit·atomic·wake·steal·cache miss·wait/join 고정비와 load imbalance를 낸다.</dd>
<dt>불변식</dt><dd>마지막 한 job은 CAS로 한 쪽만 소유하고 완료 counter는 누락·중복 없이 0에 도달한다.</dd>
<dt>물리적 결과</dt><dd>100,000회 last-item 경합 오류 0. <b>+25.4%</b>는 합성 pure-worker throughput이며 LoL FPS가 아니다.</dd>
<dt>실코드</dt><dd><code>Engine/Public/Core/JobSystem.h</code> · <code>Engine/Private/Core/JobSystem.cpp</code> · <code>Engine/Public/Core/JobSystem/WorkStealingDeque.h</code></dd>
<dt>깨지는 조건</dt><dd>실제 Scheduler 전체 scope median <b>0.0675ms</b>처럼 일이 작으면 고정비가 이득을 먹는다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — JobSystem 구현보다 중요한 판단은 작업이 고정비를 이길 만큼 큰지 측정하는 것입니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">07</span>Renderer · RHI · GPU<span class="chips"><i class="chip">C2</i><i class="chip">C3</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>감독은 무엇을 찍을지 정하고, 공용 대본은 의도를 적으며, DX11/DX12 통역사가 장비 언어로 바꾼다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>pass·shader·resource·visibility와 backend capability, pose를 실제 소비하는 시점.</dd>
<dt>안 하는 일</dt><dd>화면 밖 pose 중복 계산, draw state 중복, Client public API의 concrete DX 노출을 피한다.</dd>
<dt>이동한 비용</dt><dd>RHI handle/table, state tracking, upload와 backend abstraction 비용을 낸다.</dd>
<dt>불변식</dt><dd>Renderer가 what, RHI/backend가 how를 소유하고 gameplay truth는 render path에 들어오지 않는다.</dd>
<dt>물리적 결과</dt><dd>Lazy Pose <b>0.723→0.177ms(-75.5%)</b>는 CPU Update 감소이며 GPU/draw 감소가 아니다.</dd>
<dt>실코드</dt><dd><code>Engine/Public/RHI/IRHIDevice.h</code> · <code>Engine/Public/RHI/IRHICommandList.h</code> · <code>Engine/Private/RHI/DX11/CDX11Device.cpp</code> · <code>Client/Private/Scene/Scene_InGameRender.cpp</code></dd>
<dt>깨지는 조건</dt><dd>DX12 backend가 존재한다고 production port·visual parity·RHI speedup이 증명되지는 않는다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — CPU/GPU scope를 나눠 중복 pose 계산만 제거하고 production DX11은 유지했습니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">08</span>Resource · Asset Pipeline<span class="chips"><i class="chip">C2</i><i class="chip">C4</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>영업 중 주문마다 원재료를 손질하지 않고, 문을 열기 전에 런타임이 바로 먹을 완제품으로 만든다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>asset layout, version, bounds, skeleton hash와 runtime이 실제로 필요한 필드.</dd>
<dt>안 하는 일</dt><dd>runtime Assimp import·문자열 파싱·잘못된 asset의 늦은 실패를 피한다.</dd>
<dt>이동한 비용</dt><dd>offline cook 시간, cooked disk, version migration과 build-time validation을 낸다.</dd>
<dt>불변식</dt><dd>16-byte header·version·고정 layout·상한·hash를 통과한 blob만 loader가 읽는다.</dd>
<dt>물리적 결과</dt><dd>Irelia <b>48.1배</b> 감소는 geometry-only. animation 포함 texture 제외 cooked set은 3.15배다.</dd>
<dt>실코드</dt><dd><code>Engine/Private/Tools/AssetConverter/main.cpp</code> · <code>Engine/Public/AssetFormat/Common/WintersFileHeader.h</code> · <code>Engine/Private/AssetFormat/Mesh/WMeshLoader.cpp</code></dd>
<dt>깨지는 조건</dt><dd>27종 FAIL 0은 2026-04 당시 batch 범위이며 현재 모든 asset freshness를 뜻하지 않는다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 무거운 해석과 실패를 offline cook으로 옮기고 runtime은 versioned blob만 읽게 했습니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">09</span>UI · Tools · Editor<span class="chips"><i class="chip">C7</i><i class="chip">C8</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>플레이어 계기판, 정비사의 진단기, 공장 설계실은 모두 화면이 있어도 목적과 저장 책임이 다르다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>Runtime UI=view state, Tool=관찰·조정, Editor=영속 데이터 저작이라는 역할.</dd>
<dt>안 하는 일</dt><dd>UI가 gameplay truth를 만들거나 champion FX를 코드마다 하드코딩하는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>view model, cue mapping, preview·validation·undo/atomic save 같은 도구 비용을 낸다.</dd>
<dt>불변식</dt><dd>Server Event cue → Client visual mapping → Engine draw. UI는 결과를 표현할 뿐 확정하지 않는다.</dd>
<dt>물리적 결과</dt><dd><b>13 champion / 112 effect / 452 emitter block</b>은 2026-07-12 production WFX audit.</dd>
<dt>실코드</dt><dd><code>Engine/Private/Editor/ImGuiLayer.cpp</code> · <code>Engine/Private/Renderer/UIRenderer.cpp</code> · <code>Engine/Private/Manager/UI/UI_Manager.cpp</code> · <code>Client/Private/UI</code></dd>
<dt>깨지는 조건</dt><dd>현재 .wfx 143개 전체가 production cue 연결 검증을 끝냈다는 뜻은 아니다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — UI는 truth를 만들지 않고 Client view state를 Engine이 그리며 Tool은 그 경로를 관찰·저작합니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">10</span>Server Authority · GameSim<span class="chips"><i class="chip">C5</i><i class="chip">C7</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>선수와 관중은 요청하거나 볼 수 있지만 득점판은 심판만 바꾼다. 봇도 특별한 손을 갖지 않는다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>command issuer·sequence·상태·사거리·자원과 Server가 유일한 writer라는 규칙.</dd>
<dt>안 하는 일</dt><dd>Client/Bot이 HP·위치·쿨다운을 직접 수정하는 이중 권위를 피한다.</dd>
<dt>이동한 비용</dt><dd>network round trip, command validation, reject reason, snapshot/event replication 비용을 낸다.</dd>
<dt>불변식</dt><dd><code>Input/Bot → GameCommand → Server GameSim → Snapshot/Event → Client Visual</code>.</dd>
<dt>물리적 결과</dt><dd>10-bot run당 <b>54,000 ticks</b>, p99 3.440/3.551ms. accelerated run이지 online soak가 아니다.</dd>
<dt>실코드</dt><dd><code>Server/Private/Game/GameRoomCommands.cpp</code> · <code>Server/Private/Game/GameRoomTick.cpp</code> · <code>Server/Private/Game/GameRoomReplication.cpp</code></dd>
<dt>깨지는 조건</dt><dd>첫 run max 40.926ms·miss 6건을 숨기거나 single-writer serial을 병렬 서버로 말하면 깨진다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 사람과 봇 모두 같은 GameCommand 검증 관문을 지나고 Server만 결과를 확정합니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">11</span>Network · Replication<span class="chips"><i class="chip">C3</i><i class="chip">C7</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>택배차가 바이트를 나르는 Transport라면, 누구에게 어떤 물건을 넣을지는 Replication이 정한다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>지속 상태는 Snapshot, 한 번 발생한 사실은 Event, lane별 ACK·fragment·generation.</dd>
<dt>안 하는 일</dt><dd>모든 상태를 모든 수신자에게 매번 보내거나 one-shot 사건을 상태처럼 반복하는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>header, ACK/retry, fragment/reassembly, AOI/delta 장부와 traffic budget을 낸다.</dd>
<dt>불변식</dt><dd>IO callback은 World를 직접 쓰지 않고 owner tick이 <code>(connectionId,generation)</code>을 다시 검증한다.</dd>
<dt>물리적 결과</dt><dd><b>19,808B</b>는 2026-07-13 replay v1 Snapshot p95이며 약 18 datagram. 현재 HEAD 수치가 아니다.</dd>
<dt>실코드</dt><dd><code>Shared/Network/PacketEnvelope.h</code> · <code>Shared/Network/UdpReliabilityChannel.cpp</code> · <code>Server/Private/Game/GameRoomReplication.cpp</code></dd>
<dt>깨지는 조건</dt><dd>TCP 제품 기준선과 UDP 개발 vertical slice를 혼동하거나 payload diet 전에 encode worker부터 늘리면 순서가 틀린다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — Transport는 바이트를 옮기고 Replication은 무엇을 보낼지 결정하므로 payload diet가 encode 병렬화보다 먼저였습니다.</div>
</div></details>

<details class="domain-card"><summary><span class="domain-no">12</span>Determinism · Replay<span class="chips"><i class="chip">C1</i><i class="chip">C4</i><i class="chip">C8</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>두 공연이 같았는지 대사 녹음만 비교하지 않고 무대 뒤 장부까지 지문으로 접어 대조한다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>seed·입력·tick 순서, deterministic iterator, Replay stream과 World keyframe의 서로 다른 관찰 범위.</dd>
<dt>안 하는 일</dt><dd>수백만 상태를 눈으로 비교하거나 외부 결과만 같다고 숨은 drift를 놓치는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>매 tick hash, keyframe serialization, replay storage와 schema/version 관리 비용을 낸다.</dd>
<dt>불변식</dt><dd>같은 시작 상태+입력+규칙+순서면 Replay stream과 내부 World bytes가 같다.</dd>
<dt>물리적 결과</dt><dd>padding drift를 <b>393B→26B→0</b>으로 좁혔고 54,000-tick A/B hash를 맞췄다.</dd>
<dt>실코드</dt><dd><code>Shared/GameSim/Core/Determinism/DeterministicTime.h</code> · <code>Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h</code> · <code>Server/Private/Game/ReplayRecorder.cpp</code></dd>
<dt>깨지는 조건</dt><dd>같은 compiler/architecture 표본이 cross-platform bit determinism을 증명하지 않는다. current source schema version도 구분한다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 외부 Replay와 내부 World keyframe을 따로 hash해 보이는 결과와 숨은 상태를 함께 검증했습니다.</div>
</div></details>

<details class="domain-card" open><summary><span class="domain-no">13</span>AI · Navigation · Movement<span class="chips"><i class="chip">C5</i><i class="chip">C6</i><i class="chip">C7</i><i class="chip">C8</i></span></summary><div class="domain-body">
<div class="easy"><i>쉽게</i>AI는 어디 갈지 정하는 머리, Navigation은 길을 찾는 지도, Movement는 이번 tick에 발을 한 칸 옮기는 다리다.</div>
<dl class="fold">
<dt>미리 아는 것</dt><dd>관찰 가능한 Perception, 기본 0.20s cadence, last-seen 5s, 512² bit NavGrid, waypoint progress 기준.</dd>
<dt>안 하는 일</dt><dd>적 wallet 특권 열람, 매 tick full path build, 좌표만 흔들리는 것을 진행으로 오판하는 일을 피한다.</dd>
<dt>이동한 비용</dt><dd>stale perception·근사 utility·path cache·tick당 build 4개 제한과 실패 복구 비용을 낸다.</dd>
<dt>불변식</dt><dd>봇은 GameCommand만 만들고 executor가 truth를 쓴다. waypoint까지 5cm 이상 가까워져야 progress다.</dd>
<dt>물리적 결과</dt><dd>3초=<b>90 tick</b> 무진전 Retreat는 Recall로 복구. NavGrid 512×512×1bit≈32KiB.</dd>
<dt>실코드</dt><dd><code>Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp</code> · <code>Shared/GameSim/Systems/ChampionAI/ChampionAIPerception.h</code> · <code>Server/Private/Game/GameRoomNav.cpp</code> · <code>Shared/GameSim/Systems/Move/MoveSystem.cpp</code></dd>
<dt>깨지는 조건</dt><dd>8 actor는 process-isolated room이고, 64-record BC top1 1.0은 bot 실력/RL 성과가 아니다.</dd>
</dl><div class="say"><b>면접 한 문장</b> — 봇은 관찰 가능한 사실로 판단해 GameCommand만 만들고, 길과 실제 이동은 별도 계층이 확정합니다.</div>
</div></details>
</div>

<div class="dh" id="ai"><span>AI 실코드 해부 · GameState → Perception → Behavior?</span><s>먼저 용어를 바로잡으면 흐름이 맑아진다</s></div>
<div class="warn"><b class="t">정확한 판정</b>
<b>GameState라는 단일 만능 구조체</b>가 있는 것이 아니라, 현재 truth는 <code>CWorld</code>의 ECS components와 <code>TickContext</code>, GameRoom 상태에 분산돼 있다. <b>Behavior라는 단일 구조체</b>도 없다. 장기 상태는 <code>ChampionAIComponent</code>, 관찰 묶음은 <code>ChampionAIPerception</code>, 선택 언어는 State·Intent·Action, LaneCombat 선택기는 Brain이다.</div>

<div class="flow">Dead guard → return
→ tick timers/profile
→ Perception 구성
   ├─ 전술 사실은 매 server tick
   └─ turret-loss·mid anchor·teamfight count 일부는 macro due일 때
→ 매 tick evidence + UtilityScores + legal mask + trace 갱신
→ Active Recall 유지 → ExecuteRecalling → return
→ cadence/interrupt gate (기본 0.20초)
   ├─ 아직 때가 아니고 override/emergency/local-combat 없음 → skill-level 정도만 처리 → return
   └─ macro due → 9×9 influence와 macro state 판단
→ ActionLock / Yone return / Retreat 도착·90-tick stuck 우회
→ Emergency low HP·turret danger → Brain 없이 EmitRetreat
→ Debug / Kalista contract / Item purchase / Retreat 유지 / Team ping 등 우회
→ state dispatch
→ LaneCombat
   ├─ active dive/combo 먼저 tick
   ├─ 저장된 scores → BrainInput → stateless Brain → Intent
   └─ champion tactics / BA / farm / follow → GameCommand
→ authoritative executor → Snapshot/Event</div>

<table>
<tr><th>처음 모델</th><th>실제 코드</th><th>왜 중요한가</th></tr>
<tr><td>30Hz마다 모든 행동을 argmax</td><td>Perception·Utility evidence는 매 tick 갱신하지만 정규 거시 gate는 기본 <b>0.20s≈5Hz</b>. emergency/local combat/debug는 그 tick에 gate를 우회한다.</td><td>“즉시”는 별도 thread나 0ms가 아니라 다음 server tick 안이라는 뜻이다.</td></tr>
<tr><td>Retreat/Fight/Farm/Siege가 곧 Behavior 전체</td><td>네 Utility는 evidence다. Brain은 LaneCombat에서 threshold·margin·hold 규칙으로 Intent를 고른다.</td><td>점수 계산과 행동 선택의 cadence·책임이 다르다.</td></tr>
<tr><td>Recall도 점수 후보</td><td>Active Recall 유지, Retreat 도착, 90-tick 무진전 같은 FSM·liveness 복구 경로다.</td><td>안전 불변식을 utility 경쟁에 맡기지 않는다.</td></tr>
<tr><td>Brain이 봇 상태를 소유</td><td>Brain은 stateless singleton이고 상태는 <code>ChampionAIComponent</code>에 있다.</td><td>엔티티 간 공유·재진입과 결정론 경계가 명확하다.</td></tr>
</table>

<div class="field-grid">
<div class="field-box"><h3>Perception 01 · 시간과 대상 참조 (10)</h3><p><code>factTick</code><br><code>enemyChampion</code> · <code>lowHpEnemyChampion</code> · <code>diveTarget</code> · <code>enemyMinion</code> · <code>enemyStructure</code> · <code>alliedWave</code> · <code>abilityTarget</code> · <code>mobilityTarget</code> · <code>lastSeenEnemyChampion</code></p></div>
<div class="field-box"><h3>Perception 02 · 전투 가치 (6)</h3><p><code>selfHpRatio</code> · <code>enemyHpRatio</code> · <code>selfGold</code> · <code>enemyGold</code> · <code>selfLevel</code> · <code>enemyLevel</code><br><b>주의:</b> V1 이름이 Gold일 뿐 wallet gold가 아니라 관찰 가능한 inventory purchase value다.</p></div>
<div class="field-box"><h3>Perception 03 · 거리·위험 (8)</h3><p><code>enemyDistance</code> · <code>lowHpEnemyRatio</code> · <code>lowHpEnemyDistance</code> · <code>attackRange</code> · <code>engageRange</code> · <code>waveDistance</code> · <code>turretDanger</code> · <code>observedEnemyComboDamageRatio</code></p></div>
<div class="field-box"><h3>Perception 04 · 기억·거시 상태 (9)</h3><p><code>midDefenseAnchor</code> · <code>midTeamfightAnchor</code> · <code>lastSeenEnemyChampionPos</code> · <code>lastSeenEnemyChampionTick</code> · <code>lastSeenEnemyAgeSec</code> · <code>lastSeenEnemyConfidence</code> · <code>activeSkillMask</code> · <code>alliedMidChampionCount</code> · <code>enemyMidChampionCount</code></p></div>
<div class="field-box"><h3>Perception 05 · capability·world flags (13)</h3><p><code>bEnemyChampionTargetable</code> · <code>bCanMove</code> · <code>bCanAttack</code> · <code>bCanCast</code> · <code>bAlliedWaveNearby</code> · <code>bStructureWaveTanking</code> · <code>bInsideEnemyTurretDanger</code> · <code>bAlliedOuterTurretLost</code> · <code>bMidLaneTurretLost</code> · <code>bEnemyMidOuterTurretLost</code> · <code>bHasLastSeenEnemyChampion</code> · <code>bSelfInventoryValueComplete</code> · <code>bEnemyInventoryValueComplete</code></p></div>
<div class="field-box"><h3>BrainInput · LaneCombat에 넘기는 8필드</h3><p><code>fDt</code> · <code>bCanAttackChampion</code> · <code>bCanAttackStructure</code> · <code>bPostComboBAWindow</code> · <code>fRetreatScore</code> · <code>fChampionScore</code> · <code>fFarmScore</code> · <code>fStructureScore</code></p></div>
</div>

<table>
<tr><th>언어</th><th>현재 전체 값</th><th>역할</th></tr>
<tr><td class="k">State 8</td><td><code>MoveToOuterTurret</code> · <code>WaitForWave</code> · <code>LaneCombat</code> · <code>Diving</code> · <code>Retreat</code> · <code>Recalling</code> · <code>Dead</code> · <code>GroupMidDefense</code></td><td>지금 어느 장기 국면에 있는가</td></tr>
<tr><td class="k">Intent 7</td><td><code>FarmMinion</code> · <code>AttackChampion</code> · <code>ExecuteDive</code> · <code>SiegeStructure</code> · <code>Retreat</code> · <code>Recall</code> · <code>DefendMid</code></td><td>무엇을 하려는가</td></tr>
<tr><td class="k">Action 8</td><td><code>MoveToSafeAnchor</code> · <code>FollowWave</code> · <code>AttackMinion</code> · <code>AttackChampion</code> · <code>AttackStructure</code> · <code>UseFlashEscape</code> · <code>Retreat</code> · <code>Recall</code></td><td>이번에 실제로 방출한 행동 기록</td></tr>
</table>

<div class="scan"><b>Brain의 진짜 선택법</b>
<ol>
<li><b>RuleBased:</b> Retreat score가 0.65 이상이면 우선 철수한다. 그 뒤 hold timer와 can-조건을 지키고, Fight는 Farm+margin 이상이면서 Siege 이상일 때만 선택한다. 즉 단순 최대값 함수가 아니다.</li>
<li><b>PlayerLike:</b> 같은 구조에 decision commitment 1.5배와 심각한 HP 열세 gate를 더한다.</li>
<li><b>Decision:</b> 외부 판단 모듈 연결 자리지만 현재는 RuleBased fallback이다. 학습 정책이 production을 제어한다고 말하면 틀린다.</li>
<li><b>공통:</b> Brain은 stateless. <code>decisionTimer=0.20f</code>, <code>intentHoldDuration=0.80f</code>, target·combo·trace는 Component가 소유한다.</li>
</ol></div>

<div class="say"><b>AI 면접 한 문장</b> — “CWorld의 권위 상태에서 관찰 가능한 사실을 Perception으로 평탄화하고 Utility evidence를 매 tick 갱신하지만, 거시 판단은 기본 0.20초 cadence와 안전 interrupt로 제한합니다. Brain은 LaneCombat intent만 고르는 stateless 정책이고, Recall·Emergency·Active Combo는 별도 우회 경로이며, 최종 결과는 봇이 아니라 GameCommand executor가 확정합니다.”</div>
```

## 기존 코드: D7 최종 암기 문장 2

```html
<li>구조는 <b>무엇을 미리 아는가</b>로 정의되고, 속도는 그 지식의 양이다. <b>필요한 만큼만 아는 구조가 이긴다.</b></li>
```

## 아래로 교체: 조회 이득과 유지 비용을 함께 재생

```html
<li>구조는 <b>어떤 관계와 질의를 미리 표현하는가</b>로 해부한다. 조회 이득은 갱신·메모리·지역성 비용과 함께 판단하며, <b>접근 패턴에 필요한 만큼만 아는 구조</b>가 이긴다.</li>
```

## 기존 코드: 실물 사례 제목

```html
<div class="dh" id="d6"><span>D6 · Winters·스타·던전스·NYPC 실물 12개 해부</span><s>각 항목: 쉬운 비유 → 실제 구조 → 어느 축의 사례 → 면접 각도</s></div>
```

## 아래로 교체: 참고 사례 역할 명시

```html
<div class="dh" id="d6"><span>실물 사례 12 · 원리를 코드 사건으로 굳히기</span><s>13도메인 지도를 읽은 뒤 반례·비용·면접 각도를 복습</s></div>
```

## 기존 코드: 마지막 훈련 문단

```html
<div class="end"><b>훈련법</b> — 코드를 치기 전에 네 줄을 먼저 쓴다: <b>①이 구조가 미리 아는 것 ②그래서 안 하는 일 ③낸 비용 ④낳은 원인.</b> 네 줄이 채워지면 코드는 그 번역일 뿐이라 손이 알아서 쓴다. 그리고 이 네 줄이 그대로 표지 루브릭 4문항(원리·한계·트레이드오프·대안)이고, 그대로 면접 답변이다. <b>읽는 법·만드는 법·답하는 법을 하나로 묶어야 잊혀도 재유도된다.</b></div>
```

## 아래로 교체: 코드 독해·접고 펴기 훈련

```html
<div class="practice">
<div><h3>코드 독해 · 가설에서 증명으로</h3><b>1 이름 연결</b>로 기능 가설을 만든다 → <b>2 함수 계약</b>을 한 문장으로 접는다 → <b>3 writer/reader</b>를 따라 값의 출생과 사망을 본다 → <b>4 조건·부작용·소유권·실패 경로</b>로 가설을 반증한다. 이름은 지도이지 실행 결과가 아니다.</div>
<div><h3>축 설치 · 5회전</h3><b>접기</b>: 한 문장 → <b>펼치기</b>: 사례 재유도 → <b>반례</b>: 언제 깨지나 → <b>교차 적용</b>: 다른 도메인에서도 작동하나 → <b>가르치기</b>: 답을 말하지 않고 질문으로 상대가 유도하게 하나.</div>
<div><h3>Day 1 · 세대 핸들</h3><b>아는 것</b>: slot 재사용 횟수 · <b>안 하는 일</b>: 전 목록에서 dead reference 탐색 · <b>낸 비용</b>: slot당 generation + 접근마다 비교 · <b>낳은 문제</b>: 같은 주소가 새 Entity가 되는 dangling.</div>
<div><h3>면접 · 4문장</h3><b>결론</b>: 무엇을 만들었나 → <b>근거</b>: 흐름·수치 → <b>판단</b>: 왜 채택/보류했나 → <b>경계</b>: 무엇을 증명하지 않나. 외운 답이 아니라 설계 재생 로그를 말한다.</div>
</div>
<div class="end"><b>마지막 축</b> — 코드를 치기 전에 일곱 칸을 쓴다: <b>문제 → 미리 아는 것 → 불변식 → 안 하는/다시 하지 않는 일 → 이동한 비용 → 물리적 결과 → 검증·반례.</b> 그리고 네 줄로 접는다: <b>①아는 것 ②안 하는 일 ③낸 비용 ④낳은 원인.</b> 읽는 법·만드는 법·답하는 법이 이 한 축이면 지식을 잃어도 다시 만들 수 있다.</div>
```

# 3. 검증 계획과 사전 예측

| 검증 | 사전 예측 | 합격 기준 |
|---|---|---|
| HTML 구조 정적 검사 | 긴 단일 파일 편집에서 중복 ID나 닫힘 태그 누락 위험이 가장 크다 | 중복 ID 0, 내부 링크 미해결 0, `details/table` 주요 태그 수 일치 |
| 도메인 콘텐츠 계약 | 카드 수만 맞고 행별 계약이 빠질 수 있다 | 위 13개 정확한 제목과 각 카드의 9개 항목(비유·지식·생략·비용·불변식·물리적 결과·앵커·깨지는 조건·면접 한 문장) 존재 |
| AI 선언 계약 | 구조체/열거형이 요약 과정에서 빠질 수 있다 | Perception 46, BrainInput 8, State 8, Intent 7, Action 8을 source regex count와 HTML token count로 대조 |
| AI 의미 계약 | 선형화·privileged gold·가짜 Decision 구현으로 오해할 수 있다 | 30Hz tactical/0.20s macro/우회 경로, purchase value, stateless brain/component state, Decision fallback, Recall 비-argmax 문구 존재 |
| 수치 경계 계약 | 숫자만 남고 분모·날짜·비주장이 사라질 수 있다 | `33.333≠client`, Update `-75.5%`, synthetic `+25.4%`, Scheduler `0.0675ms`, replay-v1 `19,808B`, geometry-only `48.1배`, 2026-04 `27종`, 2026-07-12 `13/112/452`, accelerated `54,000`, padding `393→26→0`, liveness `90 tick` 모두 경계와 함께 존재 |
| 접근성·반응형·인쇄 정적 검사 | 접이식 카드가 키보드/모바일/인쇄에서 사라질 수 있다 | native `summary`, `focus-visible`, 900px 이하 1열, print에서 `details` 본문 강제 표시 규칙 존재 |
| 변경 범위 검사 | 더러운 작업 트리의 사용자 변경과 섞일 수 있다 | 대상 HTML과 동일 이름 PLAN/RESULT 외 수정 0 |

# 4. 독립 비평 게이트

상태: `PASS — P0 0 / P1 0 / accepted·held P0·P1 0`

1차 비평 disposition:

| 항목 | 판정 | 반영 |
|---|---|---|
| P1 AI 선형 과잉 일반화 | 수용 | Brain은 LaneCombat 일부임을 명시하고 Recall/Emergency/Combo/Debug 등 우회 경로를 분리했다. |
| P1 “30Hz 사실 갱신” 부정확 | 수용 | 매 tick 전술 사실/guard와 0.20초 macro snapshot·influence를 분리했다. interrupt는 같은 tick의 cadence 우회로 정의했다. |
| P1 13도메인 검토 불가 | 수용 | 정확한 13개 제목과 카드별 8개 내용 계약을 매트릭스로 고정했다. |
| P1 수치 분모·비주장 누락 | 수용 | 7개 핵심 숫자의 scope/date/non-claim을 도메인 행과 검증표에 고정했다. |
| P1 변경 명세·AI 계약 불완전 | 수용 | 기존 문자열 exact anchor A~H, Perception 46/BrainInput 8/enum count, gold/state/fallback 의미를 추가했다. |
| P2 “모든 알고리즘=가지치기” | 수용 | 보편 정의가 아니라 강력한 최적화 휴리스틱으로 교정한다. |
| P2 UI 과설계 | 부분 수용 | C1~C8을 compact table로 축소하고 검색/필터/상태 저장/새 JS를 제거한다. 13도메인과 기존 12사례는 사용자가 모두 원했고 기존 사례 보존이므로 유지한다. |
| P2 행동 smoke 필요 | 수용 후 소멸 | 새 JavaScript를 제거해 행동 계약 자체를 없앴다. native details와 print CSS는 정적으로 검증한다. |
| P2 필터·인쇄 상호작용 | 수용 후 소멸 | 필터를 제거했다. print에서는 닫힌 details 본문을 CSS로 강제 노출한다. |

2차 비평 disposition:

| 항목 | 판정 | 반영 |
|---|---|---|
| P1 exact 구현 블록 부재 | 수용 | §2.2에 CSS·nav·판정·D5·C1~C8·13 cards·AI·사례 제목·훈련 문단의 실제 `기존 코드`와 `추가/교체` fenced block을 전부 고정했다. |
| P1 Utility cadence·Dead 순서 오류 | 수용 | Dead를 Perception 이전 최우선 guard로 옮기고, UtilityScores는 cadence 이전 매 tick evidence, BrainInput/Brain만 LaneCombat으로 분리했다. |
| P1 면접 문장·canonical path 누락 | 수용 | 13행과 실제 HTML 카드마다 면접 한 문장과 repo-relative canonical path를 넣고 검증 계약에 독립 항목으로 고정했다. |
| P2 60FPS 수치 경계 | 수용 | 16.67ms를 현재 측정값이 아닌 60FPS 목표의 산술 예시로 명시했다. |
| P2 나머지 숫자 경계 | 수용 | 27종·13/112/452·54,000·393→26→0까지 검증표에 추가했다. |
| P2 물리적 결과 필드 | 수용 | 13개 HTML 카드 모두 독립 `물리적 결과` 행을 갖고 검증 항목 수를 9개로 올렸다. |

3차 비평 disposition:

| 항목 | 판정 | 반영 |
|---|---|---|
| P1 D7 최종 암기 문장 충돌 | 수용 | `속도는 지식의 양`을 `질의 표현의 조회 이득은 갱신·메모리·지역성 비용과 함께 판단`으로 실제 fenced replacement에 넣었다. |
| P2 D4 고정 cycle·순차-only prefetch | 수용 | CPU 의존 범위와 규칙적 stride prefetch를 명시하고 목표 기계 측정으로 결론을 닫았다. |
| P2 Emergency/Debug·Item 순서 | 수용 | 실제 코드처럼 ActionLock/Yone/Retreat recovery → Emergency → Debug/Kalista/Item 순으로 다이어그램을 수정했다. |

최종 독립 비평: 구현 시작 통과. §2.2 완결성, 13×9필드, canonical path, AI 선언 개수와 실행 순서, 수치 경계, JavaScript 제거 계약을 확인했다.

재비평 통과선: accepted/held P0/P1 0개.

# 5. 구현 후 산출물

- `.md/interview/cards/11_자료구조_알고리즘_본질_Winters실물.html`
- `.md/plan/2026-07-23_DATA_STRUCTURE_ALGORITHM_ESSENCE_WINTERS_DOMAIN_PORTAL_RESULT.md`
