# RHI 마스터리 커리큘럼 — 레거시 격리 + DX11/DX12/Vulkan 3-백엔드 완성

```text
Session - RHI 트랙 목표 고정 + 사용자 이해 중심 커리큘럼 정본 수립 (이 문서는 코드 무변경)
좌표: 신규 좌표 후보 (RHI 3-백엔드 진실 게이트 체인) · 축: C1 기준계 · C8 검증이 병목
관련: 2026-07-21_RHI_{BACKEND_SELECTION_TRUTH_GATE,BACKEND_REGISTRY_FACTORY,CAPABILITY_TRUTH_CONTRACT,DX12_BUFFER_STATE_TRANSITION,SHADER_RESOURCE_TEXTURE_TRANSITION}_{PLAN,RESULT}.md · 마스터 2026-07-13/2026-07-15
```

이 문서는 트랙의 **정본 나침반**이다. 개별 구현 슬라이스는 매번 별도의 dated 계획서를 `.md/계획서작성규칙.md` v2(비평 게이트 P0/P1 잔존 0)로 작성한 뒤에만 소스를 수정한다.

## 0. 목표 (완료 조건 — 전부 기계 판독 게이트)

1. **같은 실행 파일, 환경 선택**: `--rhi=`/`WINTERS_RHI`로 dx11·dx12·vulkan 선택. 명시 요청 실패는 fallback 없이 종료(fail-closed), Auto만 정책 fallback 허용. — *1A/1B에서 이미 달성, truth gate 8케이스가 회귀 게이트.*
2. **동일 제품 렌더러**: LoL 장면(F5 정상 플레이)의 모든 렌더 기능이 공통 RHI 계약만 호출. 백엔드 분기·native 타입이 렌더러에 0.
3. **네이티브 격리**: `ID3D11*`은 `Engine/Private/RHI/DX11/`+승인된 ImGui 어댑터에만, `ID3D12*`는 DX12 백엔드+ImGui에만, `Vk*`는 Vulkan 백엔드에만. rg 게이트 0건.
4. **셰이더 다중 타깃**: 단일 컴파일러 서비스가 DXBC/DXIL/SPIR-V 생산, 동일 바인딩 매니페스트 공유.
5. **3-백엔드 parity**: 동일 scripted 장면 캡처 비교(허용 오차), validation 오류 0, resize/종료/재실행 안정.

## 1. 현재 위치 실측 (2026-07-25, 9영역 병렬 정찰)

### 이미 완성 (Codex 07-21 실행 체인, 전부 비평 P0/P1 0 + 실측 통과)
- **1A 선택 진실화**: `Client/Private/main.cpp` exact-token 파서(CLI>env>Auto), fail-closed, probe report. truth gate 8/8.
- **1B Registry/Factory**: `Engine/Private/RHI/RHIBackendRegistry.*` 정적 2모듈(DX11/DX12), 실패 4상태 구조화, Vulkan=module_not_registered fail-closed.
- **2A Capability 진실 계약**: `GetCapabilities()` pure virtual, supports*(현재 검증됨)/apiRequires*(API 의무) 의미 분리. DX11=LegacyDX11/slots1, DX12=ExplicitDesktop/slots2.
- **2B 버퍼 전이**: DX12 `CDX12Buffer::state` wrapper + 실제 ResourceBarrier, DX11 검증된 semantic no-op. `WaitIdle` 신설. diagnostics(barrier count/InfoQueue).
- **2C-1 텍스처 전이**: ShaderResource/CopyDest 2종 한정, DX12 배리어 정확히 2회 실측, 음성 케이스 전부 거부.

### 남은 것 (요약 — 근거는 워크플로 실측)
- **레거시 직접 DX11**: 17파일 344 hits (전부 Engine/Private). 밀도순: PostFX 112(스왑체인+전 스테이지, 최고난도) > FOW 49(동적 텍스처 Map) > UI 57 > FX 47 > 자원 39(WIC 로더) > 모델 33 > ImGui(백엔드별 native 필수 — 영구 예외 후보). `GetNativeHandle` 그래픽 유출 16파일 35 hits, 백엔드 헤더 직접 include 9파일, `CEngineApp` downcast 2곳(:704, :1088).
- **DX12 위험 미구현**: Dispatch 빈 몸체, default-heap UpdateBuffer 무음 return, deferred deletion 부재(use-after-free 위험), resize 전무, RT/DS/UAV 생성·전이 거부(2C-2/2C-3 대상), `supportsResourceTransitions=false` 의도 유지.
- **셰이더**: 100% 런타임 FXC(DXBC), 컴파일 지점 5계열 분산, 인라인 HLSL 4곳, reflection 0, space/set 표현 부재.
- **환경**: Vulkan SDK **미설치**($env:VULKAN_SDK 없음, C:\VulkanSDK 없음; vulkan-1.dll 런타임 로더만 존재 1.4.321). dxc.exe는 Windows SDK 동봉(10.0.22621/26100). d3d12.dll 존재, DX12 백엔드는 FL 12_0 고정.
- **빌드 체인**: Engine →(PostBuild UpdateLib.bat)→ EngineSDK → Client 정적 링크. ProjectReference 없음 → **Engine 선빌드 필수**.

## 2. 커리큘럼 (Lane A=기존 코드 재이해, Lane B=신규 구현)

| 단계 | Lane | 내용 | 완료 판정 |
|---|---|---|---|
| M0 지도·개념 | A | API 3세대 차이, RHI 5축, Winters 두 세계 지도 | 사용자 이해 확인 질문 통과 |
| M1 선택의 진실 | A | 1A/1B 코드 독해 + truth gate 직접 실행 실습 | 8케이스 실행·리포트 해석 |
| M2 상태 계약 | A | 2A/2B/2C-1 독해 — capability, 배리어, 업로드 경로 | probe report 필드 전부 설명 가능 |
| M3 RT/Depth/UAV | B | 2C-2: 오프스크린 RT 생성+전이+RTV descriptor, 2C-3: Depth/UAV | 신규 probe + truth gate 확장 |
| M4 정적 메시 슬라이스 | B | RenderMeshItem→RHI 세로 절편, DX12에서 동일 장면 | DX11/DX12 화면 비교 |
| M5 리소스 소유권 | B | Texture/Mesh/Model의 native 소유 제거, GetNativeSRV 폐쇄 | 핸들만으로 렌더 |
| M6 셰이더 수렴 | B | 5계열→단일 컴파일러 서비스, DXC 도입, 매니페스트 | DXBC/DXIL 동일 매니페스트 |
| M7 기능별 이관 | B | 모델→UI→FX→FOW→Normal/SSAO→PostFX (역밀도순 아님 — 검증 용이순) | 기능별 캡처 비교+레거시 삭제 |
| M8 DX11 폐쇄 | B | rg 게이트: RHI 밖 ID3D11 0 (ImGui 승인 예외만) | 정적 게이트 0건 |
| M9 DX12 parity | B | Dispatch/resize/deferred deletion/descriptor 성장 | scripted 캡처 비교+soak |
| M10 Vulkan | B | LunarG SDK 설치(사용자)→Device/SwapChain→conformance | validation 0 + 3-백엔드 비교 |

## 3. 세션 운영 방식 (매 유닛 고정 형식)

1. 왜 필요한가 → 2. 개념·API 차이 강의 → 3. 현재 Winters 호출 경로(파일:라인) → 4. 문제/목표 구조 → 5. (Lane B) dated 계획서+비평 게이트 → 6. 최소 구현 → 7. 빌드+truth gate+스모크 검증 → 8. **사용자 이해 확인 질문** → 통과 후 다음 유닛.
- 빌드 순서 고정: Engine → (UpdateLib.bat) → Client. 스키마/병렬 함정은 `.claude/gotchas.md` 준수.
- 재개 규칙: 사용자가 "RHI 이어서"라고 하면 §5 진행 마커부터.

## 4. 진행 마커

- 2026-07-25: M0 강의 + 질문 5문항 응답 접수(정답 2.5/5 — Auto 의미·배리어 실패 기전·세대 핸들·PostFX 난도 보완 강의 제공).
- **현재 위치: M1 (선택의 진실) 진행 중.** 코드 워크스루(main.cpp 파서→CEngineApp→Registry 상태기계) 제공, truth gate 8/8 실측 재확인(당일 빌드), dx12 성공/vulkan fail-closed probe report 실물 해석 완료. 다음 = M1 이해 확인 질문 5개 응답 → M2 진입.
