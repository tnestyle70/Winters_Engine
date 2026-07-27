# FX·렌더링 마스터리 커리큘럼 — Niagara형 파티클 런타임 + 롤 퀄리티 렌더 체인 + Effect Tool

```text
Session - FX/렌더링 트랙 목표 고정 + 사용자 이해 중심 커리큘럼 정본 수립 (이 문서는 코드 무변경)
좌표: 신규 좌표 후보 (FX 그래프 실행기·HDR 체인·이펙트 툴) · 축: C1 기준계 · C5 이산화와 오차
관련: 2026-07-25_RHI_MASTERY_CURRICULUM.md(경계 공유) · 2026-06-24_EFFECT_TOOL_UE_STYLE_EDITOR_GUIDE.md ·
      2026-07-14_LOL_FX_LDR_POSTFX_QUALITY_PLAN.md(M20이 대체 심의) · EldenRingEditor/05_NIAGARA_WFX_FX_EDITOR.md
```

이 문서는 트랙의 **정본 나침반**이다. 개별 구현 슬라이스는 매번 별도의 dated 계획서를 `.md/계획서작성규칙.md` v2(비평 게이트 P0/P1 잔존 0)로 작성한 뒤에만 소스를 수정한다. 운영 형식은 RHI 트랙과 동일: 유닛마다 강의 → 코드 워크스루 → (Lane B) 구현 → 검증 → **이해 확인 질문** 통과 후 다음 유닛.

## 0. 목표 (완료 조건 — 전부 기계 판독/캡처 게이트)

1. **Niagara형 파티클 런타임**: emitter가 실제로 N개 파티클을 스폰(burst/rate)·수명 커브(size/color)로 갱신·인스턴싱 1드로우로 렌더. WFX 자산 하위호환 유지, `Data/LoL/FX` 150파일 무수정 재생.
2. **롤 가독성 렌더 체인**: FP16 씬 컬러 + 단일 톤맵 + 멀티밉 블룸 + emissive 채널 + 섀도우맵 + AA. 캡처 비교 게이트(전/후 동일 장면).
3. **FX 깊이·정렬 정상화**: 소프트 파티클(depth fade), 글로벌 반투명 정렬. 스택 스펠 캡처 게이트.
4. **Effect Tool**: F7 WFX 툴에 커브 에디터·타임라인·핫리로드·언두 — 저장은 authority mode C(툴 가이드 §7), 원자 저장.
5. **RHI 정합**: 신규 FX/렌더 코드의 레거시 직접 DX11 호출 0 (rg 게이트) — 처음부터 RHI 계약 위에.
6. **회귀 불변**: SimLab 서명 무접촉(FX는 프레젠테이션), `Test-WfxTintRegression.py` 그린 유지.

## 1. 현재 위치 실측 (2026-07-26, 4영역 병렬 정찰 — 파일:라인은 정찰 보고 기준)

### FX 런타임 (shipped 경로)
- **1 emitter = 1 renderable 엔티티.** `spawnRate`/`maxParticles`는 파싱·툴 편집·저장까지 되지만 **런타임 소비자 0** (`FxSystem.cpp:242-268`, `FxCuePlayer.cpp:456-520`). 파티클 시뮬 자체가 없다.
- 있는 것: 앵커 6종(Bone/Socket 포함), 라이프사이클 5모드, 아틀라스 플립북, 4 블렌드, 머티리얼 스타일 8종(dissolve/cell/radial wipe 등 — `FxSprite.hlsl`), 팀 가시성, 윈드월 상호작용.
- 없는 것: 소프트 파티클(enum만 — depth SRV 미바인딩, RHI 경로는 `depthOp Always`로 깊이 완전 무시 `RHIFxSpriteRenderer.cpp:361-365`), 커브, GPU sim, 정렬(드로우=ECS 순서), 배칭(쿼드당 3CB 갱신+1드로우), 디스토션, 이벤트 체이닝, per-instance 파라미터.
- **휴면 그래프 프로토타입 실존**: `Engine/Public/FX/Graph|Exec/` — 14노드(Spawn/Init/Update/Render 4스테이지)·validator·compiler·SoA pool·네임스페이스 파라미터맵(User/System/Emitter/Particle/Event)·JSON 직렬화. 소비자는 EldenRingEditor 검증 패널뿐(`EldenRingEditorScene.cpp:293-354`) — 실행기·렌더러 브리지 부재. `FxEmitterDesc::nodes`(bytecodeBlob) 슬롯이 런타임 자산에 이미 예약됨.

### 렌더러
- 패스 실측: NormalPass(SSAO시)→GTAO→Map→Champions→Units→ContactShadow(블롭)→Transparent(Viego 소울만 정렬)→FOW→Debug→FX→PostFX(**기본 OFF**·DX11 전용)→HUD (`Scene_InGameRender.cpp:344-806`).
- **LDR 직행**: R8G8B8A8 백버퍼에 감마 공간 합성, 씬 컬러 타깃 없음(PostFX가 백버퍼 CopyResource로 연명), 톤맵은 PBR 셰이더 안 per-material Reinhard. **섀도우맵 0 · AA 0 · 라이트 C++ 하드코딩**(`ModelRenderer.cpp:491-498`). DX12에선 NormalPass/SSAO/PostFX/FOW/ContactShadow 전부 미생성(`Scene_InGameLifecycle.cpp:602-621`).
- 강점: 스타일라이즈드 램프+GrassTint+호버 림(`Mesh3D.hlsl:92-164`), GTAO 컴퓨트, GGX BRDF 라이브러리, 1024+ 본 GPU 스키닝.

### 셰이더
- 17 HLSL, 100% 런타임 FXC, 컴파일 5계열+인라인 4곳, reflection 0, 머티리얼 선택이 **경로 substring**(`ModelRenderer.cpp:240`). b0~b3 레지스터 수동 정합(명시 register 규율은 크로스컴파일 대비 완료). `RHI_CompileHlslShader`가 M6 수렴의 핵.

### 툴
- **F7 WFX Effect Tool 실존**(1215줄, 4탭: Assets/Textures/Inspector/Preview) — 실런타임 프리뷰(레지스트리 교체+큐 재생, 초 미만 반복). EldenRingEditor에 독스페이스+트랜잭션 스택+FX Graph(로드/검증/컴파일만) 선례.
- ImGui 1.92.8 docking. **커브/노드/타임라인 위젯 없음**(External엔 imgui/lua/tracy뿐). **파일 워처 없음**(전 도메인 명시 리로드). 저장 규율 성문화: 툴 가이드 §7 상태기계 + AttackSpeedLab 원자 저장 패턴.

## 2. RHI 트랙과의 경계 (겹침 정리 — 이중 작업 금지)

- **RHI M6이 소유**: 셰이더 컴파일러 서비스·매니페스트·DXC. 이 트랙은 그 산출물의 **소비자**(M27 머티리얼, M12 FX 셰이더 변형).
- **RHI M7이 소유**: 기존 FX/PostFX/FOW의 레거시 DX11 API 이관. 이 트랙의 **신규** 런타임·패스는 처음부터 RHI 계약 위에 짓는다 — 레거시에 새 소비자를 얹지 않는다.
- **이 트랙이 소유**: 파티클 런타임(그래프 실행기·렌더러 브리지), 렌더 품질 체인(HDR/블룸/섀도우/AA/정렬/데칼/아웃라인), Effect Tool, 챔피언 이펙트 양산.
- 의존 방향: M17(GPU sim)은 RHI M9(DX12 Dispatch 구현) 통과 후에만. M28(PostFX 체인 재설계)은 RHI M7 PostFX 이관과 공동 계획서.

## 3. 커리큘럼 M00~M99 (Lane A=독해·개념, Lane B=신규 구현)

| 단계 | Lane | 내용 | 완료 판정 |
|---|---|---|---|
| **Phase 0 지도 (M00~M03)** | | | |
| M00 | A | 롤 아트 스타일 해부·Niagara 멘탈 모델·Winters 두 FX 세계·렌더 체인 현주소 | 이해 확인 질문 통과 |
| M01 | A | FX 런타임 워크스루: cue→spawn→update→render 실추적 + F7 툴 실습 | 경로 설명+1emitter=1entity 실증 재현 |
| M02 | A | 렌더 패스 워크스루: 패스 순서·PostFX 스왑체인 결합·GTAO·FOW 실증 | RenderDebug로 패스별 온오프 해석 |
| M03 | A | 휴면 그래프 스택 독해: FxGraph/Validator/ExecPlan/Pool + EldenRing 패널 실행 | 14노드 역할·미배선 지점 지목 |
| **Phase 1 파티클 런타임 (M10~M17)** | | | |
| M10 | B | ExecPlan 실행기: SpawnBurst/Rate가 실제 pool 틱 | 유닛 카운트 실측 게이트 |
| M11 | B | Pool→RHI 인스턴싱 브리지 (쿼드당 3CB→에미터당 1드로우) | draw/CB 카운터 게이트 |
| M12 | B | Curves over lifetime + WFX v2(nodes 페이로드 활용, v1 하위호환) | 150 자산 무수정 재생 |
| M13 | B | 글로벌 반투명 정렬·블렌드 인터리브 | 스택 스펠 캡처 게이트 |
| M14 | B | 소프트 파티클: scene depth SRV+depth fade, RHI FX 깊이 복원 | 교차 지오 캡처 게이트 |
| M15 | B | 이벤트 체이닝(death→child)·per-instance user param 바인딩 | 게임플레이 구동 파라미터 실증 |
| M16 | B | 리본/트레일: 커브 테이퍼·세그먼트 UV | 캡처 게이트 |
| M17 | B | (선택) GPU 시뮬 — RHI M9 통과 후 | compute 카운터+parity |
| **Phase 2 렌더 품질 체인 (M20~M28)** | | | |
| M20 | B | FP16 씬 컬러+단일 톤맵 (per-material Reinhard 제거, 07-14 LDR 계획 대체 심의) | 캡처+히스토그램 게이트 |
| M21 | B | 멀티밉 블룸 피라미드+emissive 채널 | 글로우 캡처 게이트 |
| M22 | B | 디렉셔널 섀도우맵+PCF (탑다운 1캐스케이드) | 캡처 게이트 |
| M23 | B | 포스트 AA (FXAA→SMAA) | 엣지 캡처 게이트 |
| M24 | B | 라이트 저작 데이터화(C++ 하드코딩→맵 JSON)+FOW 댐핑 | 리로드 실증 |
| M25 | B | 스텐실/스크린스페이스 아웃라인(호버·선택·적 하이라이트) | 캡처 게이트 |
| M26 | B | 스킬 인디케이터 데칼 투영(경사 지형 클리핑 해소) | 경사 캡처 게이트 |
| M27 | B | 머티리얼 시스템: 매니페스트 기반(M6 소비)·팀컬러 마스크·램프 텍스처 | per-material 저작 실증 |
| M28 | B | PostFX RHI 체인 재설계 (RHI M7과 공동 계획서 — 씬컬러 소유권 이관) | DX12에서 PostFX 동작 |
| **Phase 3 Effect Tool (M30~M35)** | | | |
| M30 | A | 툴 가이드·EldenRing 셸/트랜잭션 워크스루 | 모드 C 계약 설명 |
| M31 | B | 커브 에디터 위젯 (ImDrawList 자작 vs ImPlot 벤더링 — 계획서에서 심의) | 커브 편집→런타임 반영 |
| M32 | B | F7 스택형 에디터 확장 (06-24 가이드 판결: 그래프 캔버스보다 스택 우선) | 모듈 스택 편집 실증 |
| M33 | B | 파일 워처 핫리로드+라이브 엔티티 갱신+타임라인 스크럽 | 외부 편집→즉시 반영 |
| M34 | B | 격리 FX 프리뷰 랩 (서버 스모크 로스터 규칙 준수 — gotchas 05-14) | 단독 재생 랩 |
| M35 | B | 언두/트랜잭션+원자 저장(AttackSpeedLab 패턴)+WFX v1→v2 마이그레이터 | 왕복 무손실 게이트 |
| **Phase 4 양산 (M40~)** | B | 챔피언별 롤 스킬 이펙트 리프로덕션 (TintRegression 게이트 확장) | 챔피언 단위 캡처 대조 |
| M90~M99 | — | 예약: 성능 예산 원장(Release+WINTERS_PROFILING 3×3 중앙값)·최종 폴리시 | — |

## 4. 세션 운영 방식 (매 유닛 고정 — RHI §3과 동일 골격)

1. 왜 필요한가 → 2. 개념·UE(Niagara)/롤 대조 강의 → 3. 현재 Winters 호출 경로(파일:라인) → 4. 목표 구조 → 5. (Lane B) dated 계획서+비평 게이트 → 6. 최소 구현 → 7. 빌드+캡처/카운터 게이트+SimLab 서명 대조(GameSim 무접촉 확인) → 8. **사용자 이해 확인 질문** → 통과 후 다음 유닛.

- FX는 프레젠테이션이다: 서버 큐 1회 재생 원칙(AGENTS.md), 게임플레이 진실·GameCommand 무접촉.
- 팔레트 보호: 보호 틴트 변경은 최신 명시 요구+`Test-WfxTintRegression.py` 동반 갱신(gotchas 07-20).
- 렌더 품질 실험에서 로스터/미니언/스냅샷 은폐 금지(AGENTS.md) — 격리는 M34 랩 경로로만.
- 재개 규칙: 사용자가 "FX 이어서"라고 하면 §5 진행 마커부터.

## 5. 진행 마커

- 2026-07-26: 트랙 개설. 4영역 병렬 정찰 완료(FX 런타임·렌더러·셰이더·툴 — §1 실측 근거).
- **현재 위치: M00 (지도·개념) 진행 중.** 강의 제공 + 이해 확인 질문 5문항 발제 → 응답 대기.
