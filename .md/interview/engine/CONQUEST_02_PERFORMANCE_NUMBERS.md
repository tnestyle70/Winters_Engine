# Winters Engine 정복 02 — 성능 숫자를 읽는 법

Session - Frame·Tick 측정값을 과장 없이 읽고, 수치의 조건과 한계를 면접에서 설명할 수 있게 만든다.

작성일: 2026-07-19  
상태: `LEARNING` — 코드·원장 근거 확인 및 답변 환전 완료, 본인 말하기 확인 전  
선행: `CONQUEST_01_FRAME_TICK_GAME_LOOP.md`

---

# 0. 이번 도메인의 핵심

성능 숫자는 자동차 계기판과 같다.

```text
평균 속도 하나만 봄
→ 평소에는 빠르지만 가끔 급정지하는 차를 좋은 차라고 오판

Frame median만 봄
→ 평소에는 빠르지만 가끔 심하게 끊기는 게임을 빠르다고 오판
```

따라서 Winters는 한 숫자만 보지 않는다.

```text
median + p95 + p99 + max
+ 표본 수
+ 측정 조건
+ CPU/GPU 구분
+ 계측 오버헤드
+ 실행 간 변동
```

---

# 1. Latency와 Throughput

## 1.1 Latency

Latency는 작업 하나가 끝나는 데 걸린 시간이다.

```text
Client Frame latency = 화면 한 장 처리 시간
Server Tick latency  = 게임 세계 한 번 계산 시간
Job latency          = Job 하나가 제출부터 완료까지 걸린 시간
```

단위는 보통 `ms`, `us`를 쓴다.

낮을수록 작업 하나가 빨리 끝난다.

## 1.2 Throughput

Throughput은 일정 시간 동안 몇 개를 처리했는가다.

```text
frames/s
ticks/s
jobs/s
packets/s
```

높을수록 같은 시간에 많은 일을 처리한다.

## 1.3 둘은 같은 숫자가 아니다

Worker를 늘려 1초에 처리하는 Job 수는 늘었지만, 특정 Job 하나가 Queue에서 기다리는 시간이 길어질 수도 있다.

```text
Throughput 증가
≠ 모든 개별 작업 latency 감소
```

Winters JobSystem의 `439,389→550,902 jobs/s`는 처리량 수치다. Client 한 Frame이 그만큼 빨라졌다는 뜻이 아니다.

---

# 2. Mean과 Median

다음 다섯 Tick 시간이 있다고 하자.

```text
1ms, 1ms, 1ms, 1ms, 46ms
```

## 2.1 Mean

Mean은 산술 평균이다.

```text
(1 + 1 + 1 + 1 + 46) / 5 = 10ms
```

전체 시간과 전체 처리량을 계산할 때 중요하지만, 큰 outlier 하나의 영향을 많이 받는다.

## 2.2 Median

Median은 정렬했을 때 가운데 값이다. p50과 같다.

```text
1ms, 1ms, [1ms], 1ms, 46ms
median = 1ms
```

평소 사용자가 경험하는 대표값을 보기 좋지만, 마지막 46ms 끊김을 숨긴다.

## 2.3 둘을 같이 보는 이유

- median: 평소에는 어떤가?
- mean: 전체 처리 비용은 어떤가?
- p95/p99/max: 나쁜 순간은 어떤가?

## 2.4 Winters의 유효 FPS는 median 역수가 아니다

`Tools/Profiler/analyze_profiler_capture.py:244-295`에서 유효 FPS는 다음처럼 CPU **mean**으로 계산한다.

```python
effective_fps = 1000.0 / cpu_mean
```

예를 들어 ledger의 한 run은:

```text
median 0.808ms
effective FPS 1167.3
```

`1000 / 0.808 ≈ 1237.6`이지만 원장 FPS는 1167.3이다. 평균 Frame time에는 median보다 느린 표본들도 들어가기 때문이다.

면접에서는 `1000 / median`을 평균 FPS라고 부르면 안 된다.

---

# 3. p50, p95, p99, max

## 3.1 Percentile의 쉬운 뜻

Tick 100개를 빠른 순서대로 세웠다고 생각하자.

- p50: 가운데 부근
- p95: 95% 지점
- p99: 99% 지점
- max: 실제 가장 느린 하나

p99가 `3.551ms`라는 말은 대략 99%의 표본이 그 부근 이하였다는 뜻이다. 모든 표본이 3.551ms 이하였다는 뜻이 아니다.

## 3.2 54,000 Tick에서 p99

54,000개의 1%는 540개다.

따라서 p99는 상위 약 540개의 느린 Tick이 시작되는 경계 부근이라고 생각하면 된다. 실제 구현은 인접 표본을 보간하므로 정확히 특정 한 Tick만 가리키지는 않는다.

## 3.3 6,000 Frame에서 p99

6,000개의 1%는 60개다.

한 번의 6,000-frame 캡처에서 p99는 가장 느린 약 60개 Frame 영역을 보여준다. 하지만 단 한 번의 최악값은 max에서만 보인다.

## 3.4 Winters의 실제 Percentile 계산

Client 분석기:

`Tools/Profiler/analyze_profiler_capture.py:14-26`

Server soak:

`Tools/Harness/GameRoomBotMatchSoak.cpp:401-412`

두 구현 모두 다음 흐름이다.

```text
유효 표본을 정렬
→ position = (N - 1) × percentile
→ position 양옆 표본을 선형 보간
```

Percentile 계산법에는 여러 종류가 있다. 예를 들어 Snapshot payload 측정 도구는 nearest-rank를 사용한다. 서로 다른 도구의 p95를 비교할 때는 계산법도 확인해야 한다.

---

# 4. Budget와 Headroom

## 4.1 Budget

목표 주기를 지키기 위해 한 번에 사용할 수 있는 최대 시간이다.

```text
60 FPS  Frame budget = 16.67ms
144 FPS Frame budget = 6.94ms
30 Hz   Tick budget  = 33.33ms
```

## 4.2 Headroom

예산에서 실제 사용량을 빼고 남은 여유다.

Server Run 2의 p99를 사용하면:

```text
p99 사용 비율 = 3.551 / 33.333 ≈ 10.7%
p99 여유       = 100% - 10.7% ≈ 89.3%
```

이것은 **p99 headroom**이다. 모든 Tick에 89.3%가 남았다는 뜻이 아니다.

Run 1의 max는 `40.926ms`로 33.33ms 예산을 넘었다.

## 4.3 Headroom이 필요한 이유

지금 딱 예산에 맞으면 다음 상황에서 바로 넘친다.

- 한타로 Entity와 FX가 증가
- OS scheduling 지연
- Asset upload나 allocator spike
- Network burst
- 발열로 CPU clock 하락

그래서 평균만 예산 아래인 것이 아니라 tail과 여유를 본다.

---

# 5. Work, Wall, Cadence

Client Frame time이라는 이름 아래에도 서로 다른 시간이 있다.

## 5.1 Work time

실제로 계측한 `Frame` scope 안에서 CPU가 작업한 시간이다.

Winters의 `Frame` scope는 메시지, Timer, Engine service, Update, Render를 감싼다. Input 마감, limiter wait, Profiler End는 scope 밖에 있다.

## 5.2 Wall time

한 Frame 시작부터 limiter 대기 뒤까지 흐른 실제 시간이다.

`CEngineApp.cpp:375-381`의 `Frame::WallUs`가 기록한다.

```text
실제 작업 5ms + limiter 대기 약 11.67ms
→ 60FPS capped wall time 약 16.67ms
```

## 5.3 Cadence

이전 Frame 시작부터 이번 Frame 시작까지의 간격이다.

`CEngineApp.cpp:296-310`의 `Frame::CadenceUs`다.

Profiler End나 프레임 밖 후처리까지 다음 시작을 늦춘다면 cadence에 나타난다.

## 5.4 분석기가 무엇을 우선하는가

`analyze_profiler_capture.py:244-251`:

```text
Cadence 표본이 있으면 Cadence
→ 없으면 Wall
→ 그것도 없으면 Work
```

지속 FPS를 말하려면 단순 scope 시간보다 실제 Frame 시작 간격이 더 정직하기 때문이다.

---

# 6. CPU time과 GPU time

CPU와 GPU는 서로 다른 작업자이며 일부 구간을 겹쳐 실행한다.

```text
CPU: 다음 Frame 명령 준비
GPU: 이전에 제출된 Frame 렌더
```

따라서 둘을 별도로 봐야 한다.

- CPU p95가 높고 GPU가 낮음: CPU 병목 후보
- GPU p95가 높고 CPU가 낮음: GPU 병목 후보
- 둘 다 낮음: limiter, VSync, 외부 대기, 다른 경계 확인

DX11 GPU timestamp 결과는 늦게 돌아올 수 있다. Winters 분석기는 `GPU::SourceRHIFrame`을 보존해 측정값이 어느 원본 Frame에서 나온 것인지 연결하고, 90% 이상 coverage와 단조 증가를 gate로 확인한다.

---

# 7. 측정 도구도 비용이 든다

Profiler는 공짜가 아니다.

Scope마다 시간 읽기, 이벤트 저장, 정렬, history 복사가 발생한다.

`Engine/Private/Core/Profiler/CPUProfiler.cpp:187-330`은 `EndFrame()` 전체 시간을 측정해 다음 Frame에 다음 counter로 남긴다.

```text
Profiler::PreviousEndFrameUs
```

Client 분석기는 144FPS budget의 1%를 Profiler overhead 예산으로 잡는다.

```text
6.944ms × 1% ≈ 0.0694ms
```

ledger의 한 run은 overhead p95가 `0.016ms`였다. 해당 gate 아래였다.

또한 다음 누락을 별도로 확인한다.

- dropped scope stats
- dropped counters
- dropped raw events
- cadence coverage
- GPU timing coverage

측정 중 데이터가 떨어졌다면 숫자가 예뻐도 증거가 약하다.

---

# 8. 표본 수와 측정 조건

## 8.1 한 Frame으로 p99를 말할 수 없는 이유

표본 하나에는 분포가 없다.

분석기 코드도 single-frame capture에 다음 경고를 남긴다.

```text
Single-frame capture cannot establish percentile or sustained-FPS claims.
```

## 8.2 Winters Client 캡처 조건

`PROFILING_LEDGER.md` 기준:

- Release `/O2 + WINTERS_PROFILING`
- i5-13500HX, RTX 4060 Laptop
- Windows 11
- 1280x720
- WRPL replay
- uncapped, no-vsync
- 6,000 performance frames

이것은 반복 가능한 진단용 입력이다. 분석기의 정상 F5 1080p acceptance scenario와는 다르므로 정상 플레이 전체를 대표한다고 말하지 않는다.

## 8.3 Winters Server 캡처 조건

S024 정본 기준:

- Release x64
- seed 42
- 10 Bot 5:5
- 실제 `CGameRoom::Tick`
- run당 54,000 ticks
- accelerated headless
- Client rendering/socket/IOCP fanout/JobSystem Fiber 제외

숫자를 말할 때 조건까지 말해야 다른 사람이 재현하고 반박할 수 있다.

---

# 9. 실행 간 변동과 A/B 비교

같은 코드도 다음 이유로 실행마다 달라질 수 있다.

- OS background process
- CPU scheduling
- 노트북 발열과 clock
- 캐시 상태
- 캡처가 포함한 Replay 구간

Winters 동일 코드 Client run에서 Frame median이 `1.316ms`와 `1.076ms`, 약 `±18%` 차이를 보였다.

따라서 Scheduler 전후 범위가 다음처럼 겹친다면:

```text
Before: 0.989 ~ 1.086ms
After:  0.808 ~ 1.325ms
```

`After가 빨라졌다`고 확정할 수 없다.

정확한 결론:

> 병렬 Batch와 Worker 실행은 확인했지만, 실행 간 변동 범위를 넘는 전체 Frame 개선은 분리해 입증하지 못했다.

## 9.1 A/B에서 고정할 것

- 동일 빌드 구성
- 동일 코드 외 변경 차단
- 동일 Replay/seed
- 동일 해상도
- 동일 cap/VSync
- 동일 warm-up과 캡처 구간
- background load 기록
- 여러 run 중앙값 비교

---

# 10. Debug와 Release를 섞으면 안 되는 이유

Debug는 디버깅을 쉽게 하기 위해 최적화를 줄이고 검사를 늘린다. Release는 최적화된 실제 성능 판단용이다.

Winters gotcha는 Debug에서 `Map::Render 28ms`가 1위처럼 보였지만 Release에서 상위권에서 사라지고 실제 상위 후보가 Animation Pose였던 사례를 기록한다.

따라서:

```text
Debug = 기능 오류와 상태 관찰
Release + profiling = 병목 순위와 이력서 성능 수치
```

과거 Debug `17.8→9ms`와 현재 Release ledger 수치를 한 개선 그래프로 연결하면 안 된다. 구성과 입력이 다르다.

---

# 11. Server soak가 실제로 검사하는 Gate

`GameRoomBotMatchSoak.cpp:1535-1546`은 각 Tick 전후를 `steady_clock`으로 재고, `33,333.333us`를 넘으면 deadline miss를 증가시킨다.

종료 시 다음을 계산한다.

- p50
- p95
- p99
- max
- deadline miss count

그리고 다음 조건을 확인한다.

- p99가 33.33ms 초과 시 FAIL
- 단일 Tick 500ms 이상 stall이면 FAIL
- deadline miss 비율이 0.5% 초과하면 FAIL

즉 p99 하나만 보고 PASS시키지 않는다.

---

# 12. 숫자별로 무엇을 말할 수 있는가

| 숫자 | 말할 수 있는 것 | 말하면 안 되는 것 |
|---|---|---|
| median | 평소 대표 시간 | 끊김이 전혀 없음 |
| p95 | 느린 5% 경계 | 최악의 Frame |
| p99 | 느린 1% 경계 | 모든 표본의 상한 |
| max | 관측된 최악값 | 미래에도 절대 넘지 않을 상한 |
| mean | 전체 평균 비용·처리량 | 평소 체감 하나만 대표 |
| jobs/s | 대량 Job 처리량 | 실게임 Frame 개선율 |
| headroom | 특정 지표 기준 예산 여유 | 모든 순간의 보장 여유 |

---

# 13. 이력서로 환전하기

## 측정 인프라 문장

> CPU scope, frame cadence/wall time, 지연 readback GPU timestamp, Draw/Bind counter와 계측 오버헤드를 JSON timeline으로 기록하는 Release Profiler를 구축하고, 6,000-frame replay에서 표본 누락·측정 조건·실행 간 변동까지 함께 관리했습니다.

## Server 성능 문장

> 실제 10-bot GameRoom을 54,000 tick씩 두 차례 실행하고 p50/p95/p99/max를 `1.868/3.043/3.440/40.926ms`, `1.979/3.294/3.551/22.644ms`로 측정했으며, 30Hz deadline miss `6/0`과 결정론 hash를 함께 보존했습니다.

## 판단을 강조한 문장

> 동일 코드 Client 실행 간 약 `±18%`의 Frame 변동을 확인해 단일 run 개선율을 폐기하고, 동일 Replay·Release 구성의 반복 측정과 scope 수준 증거가 변동 폭을 넘을 때만 최적화를 채택하는 기준을 수립했습니다.

---

# 14. 면접 답변으로 환전하기

## 30초 답변

> 성능은 평균 하나로 판단하지 않습니다. 평소 비용은 median, tail은 p95와 p99, 실제 관측 최악은 max와 deadline miss로 분리합니다. Winters Client Profiler는 CPU cadence, GPU source frame, Draw/Bind, 계측 오버헤드와 누락 여부를 함께 JSON으로 기록하고, Server soak는 실제 GameRoom Tick 54,000개의 p50/p95/p99/max와 deadline miss를 계산합니다. 같은 코드도 실행 간 약 ±18% 변했기 때문에 단일 run Frame 개선율은 주장하지 않습니다.

## 1분 답변

> 먼저 latency와 throughput을 구분합니다. Frame이나 Tick 하나가 걸린 시간은 latency이고 jobs/s처럼 초당 처리량은 throughput이므로 합성 Job 처리량을 실게임 Frame 개선으로 바꾸어 말하지 않습니다. 분포는 median으로 평소를, p95와 p99로 tail을, max와 deadline miss로 실제 outlier를 봅니다. Client에서는 Frame scope보다 실제 시작 간격인 cadence를 우선하고 CPU/GPU 시간을 분리하며, Profiler EndFrame overhead와 dropped sample도 gate로 확인합니다. Server에서는 10-bot GameRoom을 54,000 tick씩 두 번 측정해 p99 3.440/3.551ms였지만 max 40.926/22.644ms와 miss 6/0도 함께 기록했습니다. 그래서 약 89%라는 표현도 전체 보장이 아닌 p99 headroom이라고 한정합니다.

---

# 15. 예상 꼬리 질문

## Q1. 왜 평균만 보면 안 되나요?

Outlier가 체감 hitch와 deadline miss를 만들기 때문이다. 평균과 median이 좋아도 p99와 max가 크면 사용자는 끊김을 느낄 수 있다.

## Q2. p99와 max 중 무엇이 더 중요하나요?

목적이 다르다. p99는 반복되는 tail의 안정성을, max는 관측된 최악 사건을 보여준다. p99는 안정적인데 max 한 번이 큰 경우 그 한 번의 원인을 별도로 추적한다.

## Q3. 1000/median이 FPS 아닌가요?

median Frame의 역수일 뿐 평균 지속 FPS가 아니다. Winters 분석기는 실제 cadence mean의 역수로 effective FPS를 계산한다.

## Q4. Profiler를 켜면 숫자가 오염되지 않나요?

오염된다. 그래서 `Profiler::PreviousEndFrameUs`를 별도로 측정하고, 144Hz budget의 1% 이하인지 gate하며 dropped sample도 확인한다.

## Q5. p99 3.551ms인데 왜 miss가 있나요?

p99 밖의 상위 약 1% 표본이 더 느릴 수 있기 때문이다. Run 1 max는 40.926ms로 33.33ms를 넘어서 miss 6회가 기록됐다.

---

# 16. 코드·문서 근거 지도

| 주장 | 근거 |
|---|---|
| Client percentile·mean 계산 | `Tools/Profiler/analyze_profiler_capture.py:14-49` |
| 예산·overhead gate | `Tools/Profiler/analyze_profiler_capture.py:106-110,306-333` |
| Work/Wall/Cadence 수집 | `Tools/Profiler/analyze_profiler_capture.py:177-215` |
| CPU/GPU source join·coverage | `Tools/Profiler/analyze_profiler_capture.py:244-329` |
| Profiler EndFrame overhead | `Engine/Private/Core/Profiler/CPUProfiler.cpp:187-330` |
| Server Tick timing | `Tools/Harness/GameRoomBotMatchSoak.cpp:1535-1546` |
| Server percentile 구현 | `Tools/Harness/GameRoomBotMatchSoak.cpp:401-412` |
| Server 성능 gate | `Tools/Harness/GameRoomBotMatchSoak.cpp:1750-1773` |
| Client Release 실측 | `.md/plan/performance/PROFILING_LEDGER.md` |
| Server 54,000-tick 실측 | `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md` |

---

# 17. 졸업 확인

1. median, p99, max는 각각 무엇을 알려주는가?
2. 왜 `1000 / median`을 평균 FPS라고 하면 안 되는가?
3. p99 `3.551ms`인데 deadline miss가 존재할 수 있는 이유는 무엇인가?
4. JobSystem 처리량 `+25.4%`와 Client Frame 개선을 같은 말로 쓰면 왜 안 되는가?

자기 말로 설명할 수 있으면 `CONQUERED`로 바꾸고 Engine 구조와 경계로 넘어간다.
