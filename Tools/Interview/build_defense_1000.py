#!/usr/bin/env python3
"""Build the Winters portfolio defense question bank.

The bank is intentionally organized as 250 concrete defense topics with four
questions each: function, implementation flow, judgment, and proof/change.
That makes the requested total mechanically verifiable instead of relying on a
hand-maintained question count.
"""

from __future__ import annotations

import csv
import re
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
OUTPUT_DIR = ROOT / ".md" / "interview" / "defense-1000"


@dataclass(frozen=True)
class Domain:
    title: str
    anchors: tuple[str, ...]
    boundary: str
    topics: tuple[str, ...]


DOMAINS: tuple[Domain, ...] = (
    Domain(
        "공개 주장·포트폴리오 정직 경계",
        (
            ".md/interview/resume.md",
            ".md/interview/experience-projects.md",
            ".md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md",
        ),
        "현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.",
        (
            "Winters를 1분 안에 정의하는 핵심 문제와 가치",
            "1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권",
            "30Hz 서버 권위 MOBA라는 표현의 정확한 의미",
            "현재 HEAD와 과거 보존 실측을 분리하는 법",
            "완료·부분 구현·실험·계획 네 상태의 구분",
            "성능 수치의 분모·scope·percentile·표본 조건",
            "공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거",
            "Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것",
            "개인 구현·팀 구현·통합 기여를 분리해 말하는 법",
            "AI 보조 산출물과 본인 이해·수정 능력의 경계",
        ),
    ),
    Domain(
        "C++ 언어·객체 모델",
        (
            ".md/interview/cpp.md",
            "Engine/Public/ECS/Entity.h",
            "Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp",
        ),
        "언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.",
        (
            "값·참조·포인터 전달과 API 소유권 표현",
            "자동 저장 기간·동적 저장 기간·RAII",
            "Rule of Zero·Three·Five와 자원 소유 클래스",
            "복사 생성·이동 생성·copy elision",
            "virtual dispatch·vtable·virtual destructor",
            "template·concept·컴파일 타임 다형성",
            "const·constexpr·const correctness",
            "static_cast·dynamic_cast·reinterpret_cast와 UB",
            "정렬·padding·표준 레이아웃·직렬화 ABI",
            "예외·noexcept·오류 코드·결과 타입 선택",
        ),
    ),
    Domain(
        "수명·메모리·소유권",
        (
            ".md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md",
            "Engine/Public/ECS/Entity.h",
            "Engine/Private/Resource/ResourceCache.cpp",
        ),
        "shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.",
        (
            "unique_ptr의 단일 소유권과 이동",
            "shared_ptr control block과 비용",
            "weak_ptr로 순환 참조와 비동기 관찰 해결",
            "raw pointer를 비소유 관찰자로 제한하는 규약",
            "shared_ptr control block의 thread-safe와 객체 thread-safe 차이",
            "메모리 풀·arena·일반 heap의 선택 기준",
            "캐시 지역성·false sharing·AoS와 SoA",
            "generation handle과 ABA·wrap-around 위험",
            "GPU·리소스 수명과 deferred destruction",
            "종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙",
        ),
    ),
    Domain(
        "자료구조·알고리즘",
        (
            ".md/interview/data-structures-algorithms.md",
            "Engine/Public/ECS/ComponentStore.h",
            "Engine/Public/Manager/Navigation/NavGrid.h",
        ),
        "Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.",
        (
            "vector·list·deque의 메모리 배치와 iterator invalidation",
            "hash table의 충돌·load factor·rehash",
            "balanced tree와 ordered query",
            "heap·priority queue와 A* open set",
            "sparse set의 조회·순회·삭제 복잡도",
            "bitset·bit packing과 NavGrid 메모리",
            "graph 표현과 4방향·8방향 A*",
            "stable sort·불안정 sort·결정론적 tie-break",
            "amortized complexity와 실시간 frame budget",
            "점근 복잡도와 cache locality가 충돌할 때의 판단",
        ),
    ),
    Domain(
        "OS·동시성·스케줄링 기초",
        (
            ".md/interview/os-systems-programming.md",
            ".md/interview/computer-architecture.md",
            "Engine/Public/Core/JobSystem.h",
        ),
        "병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.",
        (
            "process·thread·address space 차이",
            "context switch·kernel transition·scheduling 비용",
            "mutex·spinlock·atomic의 선택 기준",
            "C++ memory order와 acquire-release",
            "condition_variable의 predicate와 spurious wakeup",
            "deadlock 네 조건과 lock ordering",
            "cache line·false sharing·contention",
            "producer-consumer queue와 backpressure",
            "persistent thread pool과 매번 thread 생성의 차이",
            "fiber·coroutine·OS thread의 역할 구분",
        ),
    ),
    Domain(
        "Frame·Tick·Game Loop",
        (
            ".md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md",
            "Engine/Private/Framework/CEngineApp.cpp",
            "Server/Private/Game/GameRoom/Tick/GameRoomTick.cpp",
        ),
        "Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.",
        (
            "render frame과 simulation tick의 차이",
            "fixed timestep accumulator의 입력·누적·소비",
            "30Hz에서 33.333ms 예산이 나오는 이유",
            "input sampling과 command 생성 시점",
            "권위 simulation system 실행 순서",
            "snapshot 사이 client interpolation",
            "spiral of death와 catch-up 제한",
            "pause·time scale·wall clock과 simulation clock",
            "CEngineApp::Run과 CGameRoom::Tick의 분리",
            "tick overrun을 median·p95·p99로 읽는 법",
        ),
    ),
    Domain(
        "Engine 계층·의존성 경계",
        (
            ".md/architecture/WINTERS_CODEBASE_COMPASS.md",
            "Tools/Harness/Check-SharedBoundary.ps1",
            "CLAUDE_Legacy.md",
        ),
        "Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.",
        (
            "Engine·Shared·Client·Server·Tools 다섯 계층의 책임",
            "누가 authoritative truth를 소유하는가",
            "Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유",
            "Server가 Client visual code를 참조하면 생기는 문제",
            "Client가 권위 결과를 직접 만드는 legacy 경로의 위험",
            "RHI interface와 backend private 구현의 dependency inversion",
            "정적 경계 검사와 build target으로 규칙을 강제하는 법",
            "runtime resource를 Client/Bin/Resource 하나로 고정한 이유",
            "새 기능의 올바른 owner를 결정하는 질문",
            "경계를 넘는 변경을 작은 adapter로 격리하는 법",
        ),
    ),
    Domain(
        "ECS·EntityHandle",
        (
            ".md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md",
            "Engine/Public/ECS/Entity.h",
            "Engine/Public/ECS/ComponentStore.h",
            "Tools/Interview/AIOff/EntityHandle/README.md",
        ),
        "ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.",
        (
            "index+generation EntityHandle의 표현과 invalid 값",
            "sparse·dense·data 배열의 대응 관계",
            "Entity create·destroy·free-list 재사용",
            "swap-remove가 dense index를 갱신하는 과정",
            "generation 증가와 stale handle 거절",
            "generation wrap-around의 현실적 위험과 완화",
            "component add·get·remove의 불변식",
            "system iteration과 component query",
            "deferred destruction·command buffer가 필요한 이유",
            "ECS와 GameObject/OOP 혼합 구조의 trade-off",
        ),
    ),
    Domain(
        "JobSystem·Scheduler",
        (
            ".md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md",
            "Engine/Public/Core/JobSystem.h",
            "Engine/Private/Core/JobSystem.cpp",
            "Engine/Public/Core/JobSystem/WorkStealingDeque.h",
            "Tools/Harness/RunJobSystemStress.ps1",
        ),
        "합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.",
        (
            "job 제출부터 worker 실행까지의 전체 흐름",
            "Chase-Lev owner push-pop과 thief steal",
            "last-item race와 memory ordering",
            "persistent worker lifecycle과 shutdown",
            "worker별 pooled fiber와 stack 수명",
            "counter wait·wake와 nested wait",
            "SystemAccess 기반 dependency batch 구성",
            "결정론이 필요한 writer system과 병렬 read-only system 분리",
            "작은 job에서 scheduling 고정비가 이득을 먹는 이유",
            "Client 실제 Scheduler 수치와 Server 미연결 경계",
        ),
    ),
    Domain(
        "Renderer·RHI·GPU 파이프라인",
        (
            ".md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md",
            "Engine/Public/RHI/Interface/IRHIDevice.h",
            "Engine/Public/RHI/Interface/IRHICommandList.h",
            "Engine/Private/Renderer/RHIResources/RHISceneRenderer.cpp",
        ),
        "DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.",
        (
            "Renderer·RHI·backend 세 책임의 구분",
            "IRHIDevice가 소유해야 하는 생성·capability 계약",
            "IRHICommandList의 기록·제출 경계",
            "buffer·texture·view·sampler 자원 모델",
            "shader·bind group·resource table 계약",
            "pipeline state와 render pass 상태",
            "RenderWorldSnapshot과 render thread 입력 경계",
            "CPU-GPU 동기화·frame latency·fence",
            "CPU timer·GPU timestamp·draw counter의 차이",
            "RHI 추상화가 숨겨야 할 것과 노출해야 할 capability",
        ),
    ),
    Domain(
        "DirectX 11 production 경로",
        (
            ".md/interview/graphics-dx11.md",
            "Engine/Private/RHI/DX11/CDX11Device.cpp",
            "Engine/Private/RHI/DX11/DX11Pipeline.cpp",
            "Engine/Private/Renderer/RHIResources/RHISceneRenderer.cpp",
        ),
        "DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.",
        (
            "D3D11 device·device context·swap chain",
            "immediate context와 deferred context",
            "resource·SRV·RTV·DSV·UAV view 모델",
            "input layout·vertex buffer·index buffer",
            "vertex·pixel shader와 constant buffer",
            "blend·rasterizer·depth-stencil state cache",
            "draw indexed까지 IA→VS→RS→PS→OM 흐름",
            "read-write binding hazard와 unbind",
            "resize·swap-chain buffer 재생성·device lost 경계",
            "6,000-frame CPU·GPU·draw 기준선 해석",
        ),
    ),
    Domain(
        "DirectX 12·API 이식성·Vulkan 경계",
        (
            "Engine/Private/RHI/DX12/DX12Device.cpp",
            "Engine/Private/RHI/Interface/RHIBackendRegistry.cpp",
            "Engine/Public/RHI/Interface/RHICapabilities.h",
            "Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1",
        ),
        "DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.",
        (
            "DX12 device·factory·swap chain 초기화",
            "command queue·allocator·command list lifecycle",
            "frame ring과 per-frame resource 재사용",
            "descriptor heap과 CPU/GPU descriptor handle",
            "root signature와 pipeline state object",
            "upload heap·default heap·staging copy",
            "resource state transition과 barrier",
            "fence·event·GPU completion 대기",
            "DX11 암묵 상태와 DX12 명시 상태의 차이",
            "DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계",
        ),
    ),
    Domain(
        "Resource·Asset·Animation",
        (
            ".md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md",
            "Engine/Private/Tools/AssetConverter/main.cpp",
            "Engine/Public/AssetFormat/Common/WintersFileHeader.h",
            "Engine/Private/Resource/Animator.cpp",
        ),
        "2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.",
        (
            "FBX·Assimp 입력을 offline cook하는 이유",
            "Winters file header·magic·version·endianness",
            "wmesh geometry·index·submesh 데이터",
            "wskel bone hierarchy·inverse bind pose",
            "wanim track·keyframe·sampling",
            "wmat material·texture reference",
            "ResourceCache key·중복 load·소유권",
            "CPU load에서 GPU upload까지의 경계",
            "skeletal skinning과 matrix palette",
            "lazy pose evaluation의 호출 시점과 측정 경계",
        ),
    ),
    Domain(
        "UI·ImGui Tool·Data Pipeline",
        (
            ".md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md",
            ".md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md",
            "Tools/LoLData/Build-LoLDefinitionPack.py",
            "Client/Private/UI/ChampionTuner/ChampionTuner.cpp",
        ),
        "Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.",
        (
            "Client View-State와 Engine UI renderer의 책임",
            "Runtime UI·debug tool·editor의 차이",
            "ImGui tuner의 read-edit-apply-save 흐름",
            "WFX JSON에서 Client ECS emitter까지의 흐름",
            "canonical JSON·schema·validator의 역할",
            "server gameplay pack과 client visual pack 이중 codegen",
            "F4 runtime overlay와 canonical source authoring 구분",
            "atomic save·temp file·validation·rollback",
            "balance 배열과 scalar·ranked variant 계약",
            "static atlas·sprite metadata·RHI quad 경로",
        ),
    ),
    Domain(
        "Server Authority·GameSim",
        (
            ".md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md",
            "Server/Private/Game/GameRoom/Commands/CommandIngress.cpp",
            "Server/Private/Game/GameRoom/Tick/GameRoomTick.cpp",
            "Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp",
        ),
        "Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.",
        (
            "Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름",
            "CommandIngress에서 session·sequence·pending command 소유권",
            "기본 공격 validation 순서와 reject·chase·begin attack",
            "30Hz GameRoom tick의 system 실행 순서",
            "single-writer authoritative world의 불변식",
            "Player와 Bot이 같은 GameCommand 관문을 통과하는 이유",
            "Move coalescing과 Skill·Attack 비병합",
            "서버 권위 결과와 Client 약한 prediction의 경계",
            "6-tick history·swept collision과 command rewind 미구현 경계",
            "ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름",
        ),
    ),
    Domain(
        "Gameplay·Damage·Champion Data",
        (
            "Shared/GameSim/Systems/Damage/DamagePipeline.cpp",
            "Shared/GameSim/Systems/Combat/CombatActionSystem.cpp",
            "Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json",
            "Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp",
        ),
        "balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.",
        (
            "DamageRequest→mitigation→shield→health→event 파이프라인",
            "basic attack windup·hit·backswing·cooldown 단계",
            "SkillCooldownSystem과 cast legality",
            "Death·respawn·reward·assist 처리 순서",
            "buff·status effect·stat recomputation",
            "projectile spawn·previous-tick swept collision·hit",
            "champion별 GameSim module과 공통 executor 경계",
            "ranked damage array와 variant parameter 계약",
            "JSON→generated definition→immutable server query 흐름",
            "server event와 client animation·FX hook 분리",
        ),
    ),
    Domain(
        "TCP·IOCP·Session",
        (
            ".md/interview/network.md",
            "Server/Private/Network/IOCP/IOCPCore.cpp",
            "Server/Private/Network/Session/ServerSessionHub.cpp",
            "Server/Private/Network/FrameParser.cpp",
        ),
        "Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.",
        (
            "blocking·non-blocking·select·IOCP 모델 비교",
            "IOCP completion port와 worker loop",
            "OVERLAPPED·buffer·session lifetime",
            "AcceptEx·ConnectEx·socket association",
            "connectionId+generation으로 stale callback 거절",
            "length-prefix framing과 FrameParser",
            "partial receive·packet accumulation·multiple frames",
            "partial send·send queue·completion ordering",
            "bounded ingress·backpressure·slow client",
            "TCP를 현재 production baseline으로 둔 이유",
        ),
    ),
    Domain(
        "UDP·Reliability·보안 경계",
        (
            "Shared/Network/UdpPacketHeader.h",
            "Shared/Network/UdpFragmentHeader.h",
            "Shared/Network/UdpReliabilityChannel.cpp",
            "Server/Private/Network/UDP/UdpIocpCore.cpp",
            "Client/Private/Network/Client/UdpClient.cpp",
        ),
        "localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.",
        (
            "UDP datagram 경계·loss·duplicate·reorder",
            "packet header의 connection·generation·sequence·ack 필드",
            "MTU와 fragmentation header",
            "reassembly buffer의 key·timeout·memory bound",
            "ACK bitfield·retransmission·RTT 추정",
            "ReliableOrdered와 UnreliableSequenced semantics",
            "sequence wrap과 replay window",
            "cookie·ticket·handshake와 amplification 방지",
            "MAC·AEAD 미구현이 만드는 보안 경계",
            "congestion pacing·WAN chaos·HEAD 재검증이 남은 이유",
        ),
    ),
    Domain(
        "Replication·Prediction·Interpolation",
        (
            ".md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md",
            "Server/Private/Game/SnapshotBuilder.cpp",
            "Client/Private/Network/Client/SnapshotApplier.cpp",
            "Client/Private/Network/Client/EventApplier.cpp",
            "Shared/Schemas/Snapshot.fbs",
        ),
        "현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.",
        (
            "Snapshot 상태와 Event 사건의 차이",
            "EntitySnapshot full-state schema와 field ownership",
            "recipient별 SnapshotBuilder와 visibility filter",
            "server tick·sequence·stale snapshot 거절",
            "snapshot buffer와 interpolation alpha",
            "local prediction의 허용 범위와 authoritative correction",
            "correction smoothing과 teleport threshold",
            "delta snapshot·baseline·ack 설계",
            "AOI·interest management·payload diet 우선순위",
            "spawn·despawn·event exactly-once와 visual lifetime",
        ),
    ),
    Domain(
        "Determinism·Replay·Profiler",
        (
            ".md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md",
            "Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp",
            "Shared/Replay/ReplayFormat.h",
            "Engine/Private/Core/Profiler/CPUProfiler.cpp",
        ),
        "54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.",
        (
            "fixed tick과 deterministic time",
            "deterministic RNG state·seed·consumption order",
            "unordered iteration과 stable entity ordering",
            "Replay stream·World keyframe·final SHA 이중·삼중 검증",
            "implicit padding 393B→26B→0 추적",
            "keyframe version·ABI assertion·migration",
            "product playback과 faithful resimulation의 차이",
            "Chrono restore·branch와 command journal 미완성 경계",
            "Release CPU/GPU profiler scope와 overhead gate",
            "median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법",
        ),
    ),
    Domain(
        "AI·Navigation·Movement",
        (
            ".md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md",
            "Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp",
            "Engine/Private/Manager/Navigation/NavGrid.cpp",
            "Shared/GameSim/Systems/Move/MoveSystem.cpp",
        ),
        "AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.",
        (
            "AI·Navigation·Movement 세 계층 구분",
            "perception snapshot과 last-seen memory",
            "Retreat·Fight·Farm·Siege utility scoring",
            "rule-based policy·champion combo·GameCommand 생성",
            "512×512 0.5-unit bit-packed NavGrid",
            "8방향 octile A*와 heuristic admissibility",
            "reachability cache·path result enum·tick당 4 path budget",
            "MoveSystem waypoint advance와 collision",
            "5cm progress·3초 90-tick stuck·Recall 복구",
            "8 actor process scale-out와 BC shadow-only 경계",
        ),
    ),
    Domain(
        "Backend·Database·Docker·CI",
        (
            ".md/interview/database.md",
            "Services/docker-compose.yml",
            "Services/internal/matchmaking/service.go",
            "Services/internal/replay/service.go",
            ".github/workflows/backend-ci.yml",
        ),
        "개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.",
        (
            "Go service의 handler·service·repository 계층",
            "PostgreSQL transaction·constraint·index",
            "Redis cache·TTL·source of truth 경계",
            "Kafka producer·consumer·at-least-once와 idempotency",
            "migration up·down·호환 순서",
            "account·shop·profile·leaderboard 데이터 일관성",
            "matchmaking ticket·game server capacity·admission",
            "replay metadata·object storage·upload retry",
            "Docker Compose의 DB·Redis·Kafka health dependency",
            "backend-ci 실패를 unit·integration·service boot로 분해하는 법",
        ),
    ),
    Domain(
        "StarCraft WinAPI 프로젝트",
        (
            "C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md",
            "C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp",
            ".md/interview/experience-projects.md",
        ),
        "WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.",
        (
            "WinMain·message loop·WndProc 전체 흐름",
            "GDI double buffering과 화면 갱신",
            "scene·object·manager 구조와 update-render 순서",
            "unit·building 상태와 command 처리",
            "grid·A* pathfinding 구현",
            "attack-move에서 이동·탐색·공격 전환",
            "collision·occupancy·unit separation",
            "projectile·damage·pending delete lifetime",
            "resource·animation·sound manager 역할",
            "프로젝트에서 배운 저수준 구조와 현재 한계",
        ),
    ),
    Domain(
        "Minecraft Dungeons 팀 프로젝트",
        (
            "C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h",
            "C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp",
            "C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp",
            ".md/interview/experience-projects.md",
        ),
        "5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.",
        (
            "DirectX9 Engine DLL과 Client 실행 경계",
            "select 기반 TCP 전용 서버와 20TPS loop",
            "PacketDef framing·type·client-server 계약",
            "snapshot broadcast와 client state 적용",
            "Ender Dragon 패턴·IK·공격 판정",
            "ImGui map editor의 block picking·save·load",
            "stage별 batch·quadtree·face culling 선택",
            "Sine·Gerstner·FFT ocean 실험과 최종 선택",
            "5명 시작·4명 완주에서 팀장 역할과 인수",
            "commit·PR·통합 수치가 코드 기여율과 다른 이유",
        ),
    ),
    Domain(
        "Liberation·NYPC·행동·AI 저작권",
        (
            ".md/interview/experience-projects.md",
            "C:/Users/user/Desktop/NYPC/mushroom/README.md",
            "C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp",
            "Tools/Interview/AIOff/README.md",
        ),
        "Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.",
        (
            "Liberation의 기획·Blueprint 구현·Steam 출시 목표",
            "1인 출시에서 scope·완성·배포를 끝낸 과정",
            "Liberation 소스 미공개 상태에서 방어 가능한 증거",
            "NYPC 규칙 모델·deterministic simulator·oracle",
            "self-play·league·MCTS·평가와 Winters integration 금지 경계",
            "왜 게임 서버·클라이언트·엔진 직무를 선택했는가",
            "실패를 재현·측정·수정·회귀로 닫은 대표 사례",
            "팀 갈등·퇴사·인수 상황에서 리더로 한 판단",
            "Codex·Claude 사용 범위와 본인 저작·검증 증명",
            "입사 후 90일 학습·기여 계획과 모르는 질문 대응",
        ),
    ),
)


FOUNDATION_SOURCES: tuple[tuple[str, str, str, int], ...] = (
    ("F-CPP", "C++", ".md/interview/cpp.md", 34),
    ("F-OS", "운영체제·시스템", ".md/interview/os-systems-programming.md", 39),
    ("F-CA", "컴퓨터 구조", ".md/interview/computer-architecture.md", 37),
    ("F-DSA", "자료구조·알고리즘", ".md/interview/data-structures-algorithms.md", 35),
    ("F-NET", "네트워크", ".md/interview/network.md", 35),
    ("F-DB", "데이터베이스", ".md/interview/database.md", 35),
    ("F-GFX", "DirectX 11·그래픽스", ".md/interview/graphics-dx11.md", 35),
    ("F-MATH", "수학·그래픽스·물리", ".md/interview/math-graphics-physics.md", 183),
    ("F-WINTERS", "Winters Engine", ".md/interview/winters-engine.md", 35),
    ("F-TOOLS", "툴·에디터", ".md/interview/tool-development.md", 35),
    ("F-EXP", "프로젝트·협업·출시", ".md/interview/experience-projects.md", 62),
    ("F-RESUME", "이력서·포트폴리오", ".md/interview/resume.md", 33),
)


def priority_for(topic_index: int) -> str:
    if topic_index <= 2:
        return "P0"
    if topic_index <= 6:
        return "P1"
    return "P2"


def resolve_anchor(anchor: str) -> Path:
    path = Path(anchor)
    return path if path.is_absolute() else ROOT / path


def format_anchors(anchors: tuple[str, ...]) -> str:
    return ", ".join(f"`{anchor}`" for anchor in anchors)


def questions(topic: str, anchors: tuple[str, ...], boundary: str) -> tuple[str, ...]:
    anchor_text = format_anchors(anchors)
    return (
        f"[동작 원리] **{topic}**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.",
        f"[한계] {anchor_text}에서 **{topic}**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?",
        f"[트레이드오프] **{topic}**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: {boundary}",
        f"[선택·대안·증명] **{topic}**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?",
    )


def build_bank(selected_priority: str | None = None) -> tuple[str, list[dict[str, str]]]:
    title = "Winters 포트폴리오 완전 방어 1000문항" if selected_priority is None else "Winters 포트폴리오 1차 방어 P0 200문항"
    lines = [
        f"# {title}",
        "",
        "> 각 주제는 `동작 원리 → 한계 → 트레이드오프 → 선택·대안·AI 없이 증명` 네 문항으로 고정한다.",
        "> 답안을 읽는 문서가 아니라 실제 코드 탐색·구두 설명·수정 시험에 쓰는 시험지다.",
        "",
    ]
    rows: list[dict[str, str]] = []
    question_count = 0

    for domain_index, domain in enumerate(DOMAINS, start=1):
        domain_lines: list[str] = []
        included = 0
        for topic_index, topic in enumerate(domain.topics, start=1):
            priority = priority_for(topic_index)
            if selected_priority is not None and priority != selected_priority:
                continue

            included += 1
            topic_id = f"D{domain_index:02d}-T{topic_index:02d}"
            q_start = (domain_index - 1) * 40 + (topic_index - 1) * 4 + 1
            prompt_lines: list[str] = []
            for offset, prompt in enumerate(questions(topic, domain.anchors, domain.boundary)):
                question_count += 1
                prompt_lines.append(f"- Q{q_start + offset:04d} {prompt}")
            q_end = q_start + 3

            domain_lines.extend(
                [
                    f"### {topic_id} · {topic}",
                    "",
                    f"- 우선순위: `{priority}`",
                    f"- 코드·문서 앵커: {format_anchors(domain.anchors)}",
                    f"- 과장 금지선: {domain.boundary}",
                    "",
                    *prompt_lines,
                    "",
                ]
            )
            rows.append(
                {
                    "topic_id": topic_id,
                    "domain": domain.title,
                    "priority": priority,
                    "topic": topic,
                    "q_start": f"Q{q_start:04d}",
                    "q_end": f"Q{q_end:04d}",
                    "anchors": " | ".join(domain.anchors),
                    "boundary": domain.boundary,
                }
            )

        if included:
            lines.extend([f"## D{domain_index:02d}. {domain.title}", "", *domain_lines])

    lines.extend(
        [
            "---",
            "",
            "## 기계 검증 결과",
            "",
            f"- 도메인: `{len(DOMAINS) if selected_priority is None else sum(1 for d in DOMAINS if d.topics[:2])}`",
            f"- 주제: `{len(rows)}`",
            f"- 질문: `{question_count}`",
            "- 한 주제당 질문: `4`",
            "",
        ]
    )
    return "\n".join(lines), rows


def build_index(
    all_rows: list[dict[str, str]],
    p0_rows: list[dict[str, str]],
    foundation_rows: list[dict[str, str | int]],
) -> str:
    counts = {priority: sum(row["priority"] == priority for row in all_rows) for priority in ("P0", "P1", "P2")}
    return f"""# Winters 포트폴리오 완전 방어 1000

## 결과물

- [전체 1000문항](01_QUESTION_BANK_1000.md): 25개 도메인 × 10개 주제 × 4문항.
- [첫 P0 200문항](03_FIRST_200.md): 각 도메인의 핵심 2개 주제, 총 50개 주제.
- [250주제 방어 장부](02_DEFENSE_LEDGER.csv): 구두·흐름·판단·AI-OFF 수정·48시간 재시험 기록.
- [기본기→면접 최종 완결 체계](04_FOUNDATION_TO_INTERVIEW_COMPLETION.md): 학습·구현·답변·꼬리질문·재시험의 단일 졸업 규칙.
- [기본기 598문항 장부](05_FOUNDATION_598_LEDGER.csv): 기존 12개 기본기 문서의 실제 질문 제목을 빠짐없이 추출한 체크리스트.
- [코드 리뷰·면접 신호 장부](06_CODE_REVIEW_AND_INTERVIEW_SIGNAL_LOG.csv): STAR 전달, 설계 방어, 피드백 반영, 동료 신호를 기록하는 10회 Review Gate.
- [백지 구현 40 Labs](07_BUILD_FROM_SCRATCH_40_LABS.csv): 핵심 자료구조·동시성·네트워크·수학·그래픽스·엔진 원리를 AI 없이 직접 만드는 증명 장부.
- 생성기: `Tools/Interview/build_defense_1000.py`.

기존 `.md/interview`의 `{len(foundation_rows)}`문항은 기본기 학습·모범답안 원본이다. 1000문항은 그 숫자에 단순 가산하는 문제가 아니라, 기본기를 **실제 포트폴리오 주장과 코드의 방어 시험으로 전이**하는 별도 계층이다.

## 숫자 계약

| 우선순위 | 주제 | 질문 | 의미 |
|---|---:|---:|---|
| P0 | {counts['P0']} | {counts['P0'] * 4} | 먼저 닫을 핵심 200문항 |
| P1 | {counts['P1']} | {counts['P1'] * 4} | 직무별 심화 |
| P2 | {counts['P2']} | {counts['P2'] * 4} | 압박·변형·주변 경계 |
| **합계** | **{len(all_rows)}** | **{len(all_rows) * 4}** | **정확히 1000문항** |

## 한 주제의 통과 조건

1000문항의 각 주제는 `동작 원리·한계·트레이드오프·선택/대안/증명` 네 질문으로 시험한다. `02_DEFENSE_LEDGER.csv`에서는 이를 정의·원리·유도·백지 구현/추적·프로젝트 전이·타인/AI 설계 흡수·한계·트레이드오프·대안·90초 답변·꼬리질문의 11개 점수로 세분화한다. 기본기 598문항도 별도 장부에서 같은 전이 과정을 통과한다.

1. `동작 원리`: 자료 없이 입력→상태→출력, owner와 불변식을 말한다.
2. `한계`: 5분 안에 실제 파일을 열고 적용 범위와 실패 조건을 추적한다.
3. `트레이드오프`: 얻는 것과 잃는 것을 성능·복잡도·안전성 기준으로 비교한다.
4. `선택·대안·증명`: 당시 제약과 대안 2개를 말하고 AI 없이 최소 구현·수정·회귀를 수행한다.

`PASSED`는 11개 점수가 모두 `3/4 이상`, 원리·백지 구현/추적·한계·트레이드오프·대안·90초 답변이 각각 `4/4`, 합계 `40/44 이상`일 때만 기록한다. `MASTERED`는 여기에 코드 앵커 `60초 내 탐색`, AI-OFF 시험, `48시간·7일` 재시험까지 모두 통과해야 한다.

## 실행 순서

```text
1. 03_FIRST_200.md에서 하루 5주제(20문항)를 무자료로 답한다.
2. 답한 뒤에만 기존 CONQUEST·CS 문서에서 빠진 부분을 확인한다.
3. 매일 한 주제는 Tools/Interview/AIOff의 실제 수정 시험으로 환전한다.
4. 48시간 뒤 같은 주제를 순서를 섞어 재시험한다.
5. P0 200을 닫은 뒤 지원 직무에 맞춰 P1, 마지막으로 P2를 진행한다.
```

면접 준비가 지원을 멈추는 새 완벽주의가 되면 안 된다. 하루 준비 시간의 최대 70%만 이 장부에 쓰고, 최소 30%는 실제 지원·모의면접·공고 맞춤 출력에 쓴다.

## 답변 형식

```text
본질: 쉬운 한 문장
흐름: 입력 → owner → 상태 변화 → 출력
근거: 함수/자료구조/수치/실패 사례 하나
한계: 적용 범위와 실패 조건
트레이드오프: 얻는 것과 잃는 것
선택: 당시 제약과 대안 두 개
경계: 현재/과거, 완료/부분/계획, 측정 scope
변경: AI 없이 바꿀 파일과 회귀 테스트
```

## 즉시 연결할 AI-OFF 실전 랩

- `EntityHandle`: `Tools/Interview/AIOff/EntityHandle/README.md`
- `CommandIngress`: `Tools/Interview/AIOff/CommandIngress/README.md`
- `BasicAttack`: `Tools/Interview/AIOff/BasicAttack/README.md`

질문을 읽은 횟수는 진척이 아니다. **말하고, 찾고, 바꾸고, 테스트한 주제 수**만 진척으로 센다.
"""


def write_ledger(rows: list[dict[str, str]]) -> None:
    fieldnames = [
        "topic_id",
        "domain",
        "priority",
        "topic",
        "q_start",
        "q_end",
        "anchors",
        "boundary",
        "foundation_definition_0_4",
        "foundation_mechanism_0_4",
        "whiteboard_derivation_0_4",
        "from_scratch_or_trace_0_4",
        "winters_transfer_0_4",
        "other_or_ai_design_absorption_0_4",
        "limit_boundary_0_4",
        "tradeoff_analysis_0_4",
        "selection_and_two_alternatives_0_4",
        "interview_90s_0_4",
        "tail_questions_3_0_4",
        "boundary_accuracy_0_4",
        "code_located_under_60s",
        "ai_off_test",
        "first_attempt_date",
        "retest_48h_date",
        "retest_7d_date",
        "status_PENDING_RETRY_PASSED_MASTERED",
        "notes",
    ]
    path = OUTPUT_DIR / "02_DEFENSE_LEDGER.csv"
    with path.open("w", encoding="utf-8-sig", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        for row in rows:
            writer.writerow({**row, "status_PENDING_RETRY_PASSED_MASTERED": "PENDING"})


def extract_foundation_questions() -> list[dict[str, str | int]]:
    rows: list[dict[str, str | int]] = []
    global_index = 0
    errors: list[str] = []

    for source_id, domain, source, expected_count in FOUNDATION_SOURCES:
        path = ROOT / source
        if not path.exists():
            errors.append(f"missing foundation source: {source}")
            continue

        source_rows: list[dict[str, str | int]] = []
        for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
            if not line.startswith("### Q"):
                continue
            question = re.sub(r"^###\s+Q(?:\d+)?(?:\.)?\s*", "", line).strip()
            global_index += 1
            source_rows.append(
                {
                    "foundation_id": f"F{global_index:04d}",
                    "source_id": source_id,
                    "domain": domain,
                    "source": source,
                    "source_line": line_number,
                    "question": question,
                }
            )

        if len(source_rows) != expected_count:
            errors.append(
                f"{source_id} question count is {len(source_rows)}, expected {expected_count}"
            )
        rows.extend(source_rows)

    if len(rows) != 598:
        errors.append(f"foundation question count is {len(rows)}, expected 598")
    if errors:
        raise SystemExit("\n".join(errors))
    return rows


def write_foundation_ledger(rows: list[dict[str, str | int]]) -> None:
    fieldnames = [
        "foundation_id",
        "source_id",
        "domain",
        "source",
        "source_line",
        "question",
        "definition_60s_PASS",
        "mechanism_without_notes_PASS",
        "whiteboard_or_derivation_PASS",
        "minimal_code_or_problem_PASS",
        "winters_or_project_connection_PASS",
        "other_or_ai_design_explanation_PASS",
        "limit_boundary_explained_PASS",
        "tradeoff_explained_PASS",
        "selection_and_two_alternatives_PASS",
        "interview_90s_PASS",
        "tail_questions_3_PASS",
        "honest_uncertainty_boundary_PASS",
        "first_attempt_date",
        "retest_48h_PASS",
        "retest_7d_PASS",
        "status_PENDING_RETRY_PASSED_MASTERED",
        "notes",
    ]
    path = OUTPUT_DIR / "05_FOUNDATION_598_LEDGER.csv"
    with path.open("w", encoding="utf-8-sig", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        for row in rows:
            writer.writerow({**row, "status_PENDING_RETRY_PASSED_MASTERED": "PENDING"})


def verify(full_text: str, first_text: str, all_rows: list[dict[str, str]], p0_rows: list[dict[str, str]]) -> None:
    errors: list[str] = []
    if len(DOMAINS) != 25:
        errors.append(f"domain count is {len(DOMAINS)}, expected 25")
    for index, domain in enumerate(DOMAINS, start=1):
        if len(domain.topics) != 10:
            errors.append(f"D{index:02d} topic count is {len(domain.topics)}, expected 10")
        for anchor in domain.anchors:
            if not resolve_anchor(anchor).exists():
                errors.append(f"missing anchor: {anchor}")

    full_ids = re.findall(r"^- Q\d{4} ", full_text, flags=re.MULTILINE)
    first_ids = re.findall(r"^- Q\d{4} ", first_text, flags=re.MULTILINE)
    if len(all_rows) != 250:
        errors.append(f"topic count is {len(all_rows)}, expected 250")
    if len(full_ids) != 1000:
        errors.append(f"question count is {len(full_ids)}, expected 1000")
    if len(p0_rows) != 50:
        errors.append(f"P0 topic count is {len(p0_rows)}, expected 50")
    if len(first_ids) != 200:
        errors.append(f"P0 question count is {len(first_ids)}, expected 200")
    expected_full_ids = [f"- Q{number:04d} " for number in range(1, 1001)]
    if full_ids != expected_full_ids:
        errors.append("full-bank question IDs are not the contiguous Q0001..Q1000 sequence")
    if len(first_ids) != len(set(first_ids)):
        errors.append("duplicate P0 question ID detected")

    normalized = [re.sub(r"^- Q\d{4} ", "", line) for line in full_text.splitlines() if line.startswith("- Q")]
    if len(normalized) != len(set(normalized)):
        errors.append("duplicate question text detected")
    topic_names = [row["topic"] for row in all_rows]
    if len(topic_names) != len(set(topic_names)):
        errors.append("duplicate topic name detected")

    if errors:
        raise SystemExit("\n".join(errors))


def main() -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    full_text, all_rows = build_bank()
    first_text, p0_rows = build_bank("P0")
    foundation_rows = extract_foundation_questions()
    verify(full_text, first_text, all_rows, p0_rows)

    (OUTPUT_DIR / "00_INDEX.md").write_text(
        build_index(all_rows, p0_rows, foundation_rows), encoding="utf-8", newline="\n"
    )
    (OUTPUT_DIR / "01_QUESTION_BANK_1000.md").write_text(full_text, encoding="utf-8", newline="\n")
    (OUTPUT_DIR / "03_FIRST_200.md").write_text(first_text, encoding="utf-8", newline="\n")
    write_ledger(all_rows)
    write_foundation_ledger(foundation_rows)

    print(f"domains={len(DOMAINS)}")
    print(f"topics={len(all_rows)}")
    print("questions=1000")
    print(f"p0_topics={len(p0_rows)}")
    print("p0_questions=200")
    print(f"foundation_questions={len(foundation_rows)}")
    print(f"output={OUTPUT_DIR}")


if __name__ == "__main__":
    main()
