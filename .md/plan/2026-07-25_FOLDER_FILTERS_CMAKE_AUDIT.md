# Winters 물리 폴더 vs vcxproj vs filters 전수 감사 (2026-07-25)

소스 확장자: h/hpp/inl/c/cpp/cc/cxx/hlsl/hlsli/fx/natvis/rc/ico/fbs/def · 제외 dir: .git/.vs/out/x64/Debug/Release/obj/bin

> ⚠ 수치 스냅샷 캐비앗: 본 감사는 2026-07-25 dirty working tree 기준이다. 측정 시점에 병행 세션이 vcxproj/filters 7개 파일(Client·Engine·Server·GameSim)을 미커밋 수정 중이었다 (MatchLoadingPresenter·RHIBackendRegistry·TeamPingDef 등 신규 등록 + Client 필터 98/99→06/07 재번호). 계획 적용 전 Phase 0에서 재실측할 것.

## 0. 요약 표

| Project | disk src | registered | filter defs | 미등록(disk만) | stale | 미러 불일치 |
|---|---|---|---|---|---|---|
| Engine | 662 | 323 | 119 | 339 | 0 | 316 |
| Client | 344 | 338 | 127 | 8 | 0 | 338 |
| Server | 69 | 70 | 35 | 0 | 0 | 70 |
| GameSim | 271 | 241 | 64 | 31 | 0 | 241 |
| WintersAssetConverter | 0 | 14 | 8 | 0 | 0 | 14 |
| SimLab | 1 | 2 | 2 | 0 | 0 | 2 |
| ReplayClientSmoke | 11 | 4 | 0 | 10 | 0 | 4 |
| EldenRingClient | 10 | 11 | 8 | 0 | 0 | 11 |


---

## Engine  (`Engine\Include\Engine.vcxproj`)

- disk scan root: `Engine`
- per-tag: {"ClInclude": 180, "ClCompile": 143}
- filters file: 있음

### 필터 트리 (119개 정의)

```text
00. Core
  00. Timer
    Manager
  01. Transform
  02. Platform
    00. Window
  03. Paths
  04. Input
  05. PCH
  06. Profiler
    00. CPU
01. Runtime
  00. EngineApp
  01. WintersEngine
  02. GameInstance
  03. Scene
02. RHI
  00. Interface
  01. DX11
    00. Device
    01. Pipeline
    02. Shader
    03. Buffer
    04. StateCache
  02. DX12
  03. Texture
  04. Geometry
03. Renderer
  00. Camera
  01. Cube
  02. Model
    00. Renderer
    01. NormalPass
    02. SSAOPass
    03. PostFxPass
  03. Plane
  04. FX
    00. Asset
    01. DepthMode
    02. DeterministicRandom
    03. StaticMeshRenderer
    04. MaterialDesc
    05. ShaderConstant
    06. ParticlePool
    07. ParameterMap
    08. RHI
    09. UIRenderer
    10. Exec
    11. Graph
  05. Material
  06. FogOfWar
04. Resource
  00. Mesh
  01. Texture
  02. Model
  03. Bone
  04. Skeleton
  05. Animation
  06. Animator
  07. ResourceCache
  08. AssetFormat
    Anim
    Common
    Material
    Mesh
05. ECS
  00. Core
    00. World
    01. ComponentStore
    02. Entity
    03. JobSystem
      00. Core
  01. System
    00. Navigation
    01. CommandBuffer
    02. SystemScheduler
    03. TransformSystem
  02. Components
    00. Core
    01. Transform
    03. MeshGroupVisibility
    04. Navigation
    05. NavigationThrottle
    06. FX
    07. Renderer
    08. SpatialAgent
    09. Vision
    10. VisionVolume
  03. Systems
    00. Core
    01. UnitFlow
      01. NavigationThrottle
    02. Entity
    03. Vision
    04. Navigation
    05. StatusEffect
06. Navigation
  MapSurface
  NavGrid
  Pathfinder
07. UI
  00. AtlasManifest
  01. HUD
  02. Font
  03. Lua
08. Sound
09. AI
  00. BT
  01. MCTS
  02. RL
10. Editor
  00. ProfilerOverlay
  Imgui
11. Scripting
  00. Lua VM
12. Cinematic
13. Physics3D
14. World
Include
```

### 필터 → 실제 물리 dir 매핑

```text
00. Core
    <- Public
00. Core\00. Timer
    <- Private\Core
    <- Public\Core
00. Core\00. Timer\Manager
    <- Private
    <- Public\Core
00. Core\01. Transform
    <- Private\Core
    <- Public\Core
00. Core\02. Platform
    <- Public\Platform
00. Core\02. Platform\00. Window
    <- Private\Platform
    <- Public\Platform
00. Core\03. Paths
    <- Private\Core
00. Core\04. Input
    <- Private\Platform
    <- Public\Core
00. Core\05. PCH
    <- Private\Core
    <- Public
00. Core\06. Profiler
    <- Include
    <- Private\Core\Profiler
    <- Public\Core\Profiler
00. Core\06. Profiler\00. CPU
    <- Private\Core\Profiler
    <- Public\Core\Profiler
01. Runtime\00. EngineApp
    <- Private\Framework
    <- Public\Framework
01. Runtime\01. WintersEngine
    <- Private
01. Runtime\02. GameInstance
    <- Include
    <- Private
01. Runtime\03. Scene
    <- Include
    <- Private\Scene
    <- Public\Scene
02. RHI\00. Interface
    <- Private\RHI
    <- Public\RHI
02. RHI\01. DX11\00. Device
    <- Private\RHI\DX11
02. RHI\01. DX11\01. Pipeline
    <- Private\RHI\DX11
02. RHI\01. DX11\02. Shader
    <- Private\RHI\DX11
02. RHI\01. DX11\03. Buffer
    <- Private\RHI\DX11
02. RHI\01. DX11\04. StateCache
    <- Private\RHI\DX11
02. RHI\02. DX12
    <- Private\RHI\DX12
02. RHI\03. Texture
    <- Private\RHI
    <- Public\RHI
02. RHI\04. Geometry
    <- Public\RHI\Geometry
03. Renderer\00. Camera
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\01. Cube
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\02. Model\00. Renderer
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\02. Model\01. NormalPass
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\02. Model\02. SSAOPass
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\02. Model\03. PostFxPass
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\03. Plane
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\04. FX\00. Asset
    <- Private\FX
    <- Public\FX
03. Renderer\04. FX\01. DepthMode
    <- Public\FX
03. Renderer\04. FX\02. DeterministicRandom
    <- Private\FX
    <- Public\FX
03. Renderer\04. FX\03. StaticMeshRenderer
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\04. FX\04. MaterialDesc
    <- Public\FX
03. Renderer\04. FX\05. ShaderConstant
    <- Public\Renderer
03. Renderer\04. FX\06. ParticlePool
    <- Private\FX
    <- Public\FX
03. Renderer\04. FX\07. ParameterMap
    <- Public\FX
03. Renderer\04. FX\08. RHI
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\04. FX\09. UIRenderer
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\04. FX\10. Exec
    <- Private\FX\Exec
    <- Public\FX\Exec
03. Renderer\04. FX\11. Graph
    <- Private\FX\Graph
    <- Public\FX\Graph
03. Renderer\05. Material
    <- Private\Renderer
    <- Public\Renderer
03. Renderer\06. FogOfWar
    <- Private\Renderer
    <- Public\Renderer
04. Resource\00. Mesh
    <- Private\Resource
    <- Public\Resource
04. Resource\01. Texture
    <- Private\Resource
    <- Public\Resource
04. Resource\02. Model
    <- Private\Resource
    <- Public\Resource
04. Resource\03. Bone
    <- Private\Resource
    <- Public\Resource
04. Resource\04. Skeleton
    <- Private\Resource
    <- Public\Resource
04. Resource\05. Animation
    <- Private\Resource
    <- Public\Resource
04. Resource\06. Animator
    <- Private\Resource
    <- Public\Resource
04. Resource\07. ResourceCache
    <- Private\Resource
    <- Public\Resource
04. Resource\08. AssetFormat\Anim
    <- Private\AssetFormat\Anim
    <- Public\AssetFormat\Anim
04. Resource\08. AssetFormat\Common
    <- Private\AssetFormat\Common
    <- Public\AssetFormat\Common
04. Resource\08. AssetFormat\Material
    <- Private\AssetFormat\Material
    <- Public\AssetFormat\Material
04. Resource\08. AssetFormat\Mesh
    <- Private\AssetFormat\Mesh
    <- Public\AssetFormat\Mesh
05. ECS\00. Core\00. World
    <- Private\ECS
    <- Public\ECS
05. ECS\00. Core\01. ComponentStore
    <- Public\ECS
05. ECS\00. Core\02. Entity
    <- Public\ECS
05. ECS\00. Core\03. JobSystem
    <- Private\Core
    <- Public\Core
05. ECS\00. Core\03. JobSystem\00. Core
    <- Public\Core
    <- Public\Core\Fiber
    <- Public\Core\JobSystem
05. ECS\01. System
    <- Public\ECS
05. ECS\01. System\00. Navigation
    <- Private\ECS\Systems
    <- Public\ECS\Systems
05. ECS\01. System\01. CommandBuffer
    <- Private\ECS
    <- Public\ECS
05. ECS\01. System\02. SystemScheduler
    <- Private\ECS
    <- Public\ECS
05. ECS\01. System\03. TransformSystem
    <- Private\ECS\Systems
    <- Public\ECS\Systems
05. ECS\02. Components\00. Core
    <- Public\ECS\Components
05. ECS\02. Components\01. Transform
    <- Private\ECS\Components
    <- Public\ECS\Components
05. ECS\02. Components\03. MeshGroupVisibility
    <- Public\ECS\Components
05. ECS\02. Components\04. Navigation
    <- Private\ECS
    <- Public\ECS
    <- Public\ECS\Components
05. ECS\02. Components\05. NavigationThrottle
    <- Public\ECS\Components
05. ECS\02. Components\06. FX
    <- Public\ECS\Components
05. ECS\02. Components\07. Renderer
    <- Public\ECS\Components
05. ECS\02. Components\08. SpatialAgent
    <- Public\ECS\Components
05. ECS\02. Components\09. Vision
    <- Public\ECS\Components
05. ECS\02. Components\10. VisionVolume
    <- Private\ECS
    <- Public\ECS
05. ECS\03. Systems\00. Core
    <- Private\ECS\Systems
    <- Public\ECS\Systems
05. ECS\03. Systems\01. UnitFlow\01. NavigationThrottle
    <- Private\ECS\Systems
    <- Public\ECS\Systems
05. ECS\03. Systems\03. Vision
    <- Private\ECS\Systems
    <- Public\ECS\Systems
05. ECS\03. Systems\04. Navigation
    <- Private\ECS\Systems
    <- Public\ECS\Systems
06. Navigation\MapSurface
    <- Private\Manager\Navigation
    <- Public\Manager\Navigation
06. Navigation\NavGrid
    <- Private\Manager\Navigation
    <- Public\Manager\Navigation
06. Navigation\Pathfinder
    <- Private\Manager\Navigation
    <- Public\Manager\Navigation
07. UI
    <- Private\Manager\UI
    <- Public\Manager\UI
07. UI\00. AtlasManifest
    <- Private\Manager\UI
    <- Public\Manager\UI
07. UI\01. HUD
    <- Private\Manager\UI
    <- Public\Manager\UI
07. UI\02. Font
    <- Private\Manager\UI
    <- Public\Manager\UI
07. UI\03. Lua
    <- Private\Manager\UI
    <- Public\Manager\UI
08. Sound
    <- Private\Sound
    <- Public\Sound
09. AI\00. BT
    <- Private\AI
    <- Private\ECS\Systems
    <- Public\AI
    <- Public\ECS\Systems
09. AI\01. MCTS
    <- Private\AI
    <- Private\ECS\Systems
    <- Public\AI
    <- Public\ECS\Systems
09. AI\02. RL
    <- Private\AI
    <- Public\AI
10. Editor
    <- Private\Editor
    <- Public\Editor
10. Editor\00. ProfilerOverlay
    <- Private\Manager\Profiler
    <- Public\Manager\Profiler
10. Editor\Imgui
    <- External\imgui
    <- External\imgui\backends
11. Scripting
    <- Private\Scripting
    <- Public\Scripting
11. Scripting\00. Lua VM
    <- External\lua-5.4.8\src
12. Cinematic
    <- Private\Cinematic
    <- Public\Cinematic
13. Physics3D
    <- Private\Physics3D
    <- Public\Physics3D
14. World
    <- Private\World
    <- Public\World
Include
    <- Include
    <- Public
```

### 디스크에 있으나 vcxproj 미등록 (339)

```text
[Engine\External\imgui] 84 files (생략, 대표 3):
  Engine\External\imgui\backends\imgui_impl_allegro5.cpp
  Engine\External\imgui\backends\imgui_impl_allegro5.h
  Engine\External\imgui\backends\imgui_impl_android.cpp
[Engine\External\lua-5.4.8] 30 files (생략, 대표 3):
  Engine\External\lua-5.4.8\src\lapi.h
  Engine\External\lua-5.4.8\src\lauxlib.h
  Engine\External\lua-5.4.8\src\lcode.h
[Engine\External\tracy] 74 files (생략, 대표 3):
  Engine\External\tracy\TracyClient.cpp
  Engine\External\tracy\client\TracyAlloc.cpp
  Engine\External\tracy\client\TracyArmCpuTable.hpp
Engine\Private\Core\Profiler\RenderFrameStats.h
Engine\Private\Tools\AssetConverter\main.cpp
[Engine\ThirdPartyLib\Assimp] 89 files (생략, 대표 3):
  Engine\ThirdPartyLib\Assimp\Inc\assimp\AssertHandler.h
  Engine\ThirdPartyLib\Assimp\Inc\assimp\Base64.hpp
  Engine\ThirdPartyLib\Assimp\Inc\assimp\BaseImporter.h
[Engine\ThirdPartyLib\DirectXTK] 20 files (생략, 대표 3):
  Engine\ThirdPartyLib\DirectXTK\Inc\directxtk\BufferHelpers.h
  Engine\ThirdPartyLib\DirectXTK\Inc\directxtk\CommonStates.h
  Engine\ThirdPartyLib\DirectXTK\Inc\directxtk\DDSTextureLoader.h
Engine\ThirdPartyLib\FMOD\Inc\fmod.h
Engine\ThirdPartyLib\FMOD\Inc\fmod.hpp
Engine\ThirdPartyLib\FMOD\Inc\fmod_codec.h
Engine\ThirdPartyLib\FMOD\Inc\fmod_common.h
Engine\ThirdPartyLib\FMOD\Inc\fmod_dsp.h
Engine\ThirdPartyLib\FMOD\Inc\fmod_dsp_effects.h
Engine\ThirdPartyLib\FMOD\Inc\fmod_errors.h
Engine\ThirdPartyLib\FMOD\Inc\fmod_output.h
[Engine\ThirdPartyLib\FlatBuffers] 32 files (생략, 대표 3):
  Engine\ThirdPartyLib\FlatBuffers\Inc\flatbuffers\allocator.h
  Engine\ThirdPartyLib\FlatBuffers\Inc\flatbuffers\array.h
  Engine\ThirdPartyLib\FlatBuffers\Inc\flatbuffers\base.h
```


---

## Client  (`Client\Include\Client.vcxproj`)

- disk scan root: `Client`
- per-tag: {"ClInclude": 178, "ClCompile": 160}
- filters file: 있음

### 필터 트리 (127개 정의)

```text
00. MainApp
01. Scene
  00. Login
  01. MainMenu
  02. CustomMode
  03. BanPick
    00. LobbyRosterHelper
  04. Loading
    Loader
  04. MatchLoading
  05. InGame
    00. GameplayQuery
    12. RosterSpawner
    14. RenderVisibilityFilter
  06. Editor
    Map
02. GameObject
  00. DynamicCamera
  01. Champions
    00. Champion
      00. Irelia
      02. Yasuo
      03. Kalista
      04. Garen
      05. Zed
      06. Riven
      07. Ezreal
      08. Fiora
      09. Jax
      10. Annie
      11. Ashe
      12. Yone
      13. Viego
      14. Kindred
      15. LeeSin
      16. MasterYi
      17. Sylas
    01. Def
    02. Table
    03. SpawnService
  02. FX
    00. Mesh
    01. WindWall
    02. Beam
    03. Billboard
    04. CuePlayer
    05. LifeCycle
    06. Ribbon
    07. FxSystem
    08. Legacy
      00. AssetDumper
      01. Manifest
      02. Adapter
    09. WFX
  03. Projectile
  04. Skill
03. GamePlay
  00. System
    00. Damage
    01. Input
  01. Skill
    00. Dispatch
    01. HookContext
    02. HookRegistry
    03. Registry
    04. VisualHookRegistry
  02. Champion
    00. Catalog
    01. ModuleBootstrap
    02. Registry
    03. Champion
      00. Yone
  03. CommandQueue
  04. VisualHookRegistry
  05. Smoke
04. Manager
  00. Structure
  01. Jungle
  02. Minion
  03. Bush
05. UI
  00. CombatDebug
  01. MapTuner
  02. RenderDebug
  03. DebugDraw
  05. SkillTiming
  06. ChampionTuner
  07. EffectTuner
  08. Minimap
  09. AIDebug
  10. ImageScenePresenter
  11. WfxEffectTool
    00. AssetCatalog
  12. ModelAnim
06. Network
  Backend
    00. Auth
    01. Shop
    02. Match
    03. Payment
    04. Profile
    05. Http
    06. Replay
  Client
    00. InputBuffer
    01. CommandSerializer
    02. EventApplier
    03. SnapshotApplier
    04. NetworkEventTrace
    05. GameSessionClient
    06. UDPClientNetwork
    07. TCPClientNetwork
07. Data
  00. Generated
08. Dev
09. GameModule
  00. LOL
  01. LaunchConfig
  02. ModuleRegistry
  03. GameProduct
10. Shell
11. GameMode
  00. LOL
  01. Catalog
  02. Def
12. Replay
99. Defines
```

### 필터 → 실제 물리 dir 매핑

```text
00. MainApp
    <- Private
    <- Public
01. Scene
    <- Public\Scene
01. Scene\00. Login
    <- Private\Scene
    <- Public\Scene
01. Scene\01. MainMenu
    <- Private\Scene
    <- Public\Scene
01. Scene\02. CustomMode
    <- Private\Scene
    <- Public\Scene
01. Scene\03. BanPick
    <- Private\Scene
    <- Public\Scene
01. Scene\03. BanPick\00. LobbyRosterHelper
    <- Private\Scene
    <- Public\Scene
01. Scene\04. Loading
    <- Private\Scene
    <- Public\Scene
01. Scene\04. Loading\Loader
    <- Private\Scene
    <- Public\Scene
01. Scene\04. MatchLoading
    <- Private\Scene
    <- Public\Scene
01. Scene\05. InGame
    <- Private\Scene
    <- Public\Scene
01. Scene\05. InGame\00. GameplayQuery
    <- Private\Scene
    <- Public\Scene
01. Scene\05. InGame\12. RosterSpawner
    <- Private\Scene
    <- Public\Scene
01. Scene\05. InGame\14. RenderVisibilityFilter
    <- Public\Scene
01. Scene\06. Editor
    <- Private\Scene
    <- Public\Scene
01. Scene\06. Editor\Map
    <- Private\Map
    <- Public\Map
02. GameObject\00. DynamicCamera
    <- Private
    <- Public
02. GameObject\01. Champions\00. Champion\00. Irelia
    <- Private\GameObject\Champion\Irelia
    <- Public\GameObject\Champion\Irelia
02. GameObject\01. Champions\00. Champion\02. Yasuo
    <- Private\GameObject\Champion\Yasuo
    <- Public\GameObject\Champion\Yasuo
02. GameObject\01. Champions\00. Champion\03. Kalista
    <- Private\GameObject\Champion\Kalista
    <- Public\GameObject\Champion\Kalista
02. GameObject\01. Champions\00. Champion\04. Garen
    <- Private\GameObject\Champion\Garen
    <- Public\GameObject\Champion\Garen
02. GameObject\01. Champions\00. Champion\05. Zed
    <- Private\GameObject\Champion\Zed
    <- Public\GameObject\Champion\Zed
02. GameObject\01. Champions\00. Champion\06. Riven
    <- Private\GameObject\Champion\Riven
    <- Public\GameObject\Champion\Riven
02. GameObject\01. Champions\00. Champion\07. Ezreal
    <- Private\GameObject\Champion\Ezreal
    <- Public\GameObject\Champion\Ezreal
02. GameObject\01. Champions\00. Champion\08. Fiora
    <- Private\GameObject\Champion\Fiora
    <- Public\GameObject\Champion\Fiora
02. GameObject\01. Champions\00. Champion\09. Jax
    <- Private\GameObject\Champion\Jax
    <- Public\GameObject\Champion\Jax
02. GameObject\01. Champions\00. Champion\10. Annie
    <- Private\GameObject\Champion\Annie
    <- Public\GameObject\Champion\Annie
02. GameObject\01. Champions\00. Champion\11. Ashe
    <- Private\GameObject\Champion\Ashe
    <- Public\GameObject\Champion\Ashe
02. GameObject\01. Champions\00. Champion\12. Yone
    <- Private\GameObject\Champion\Yone
    <- Public\GameObject\Champion\Yone
02. GameObject\01. Champions\00. Champion\13. Viego
    <- Private\GameObject\Champion\Viego
    <- Public\GameObject\Champion\Viego
02. GameObject\01. Champions\00. Champion\14. Kindred
    <- Private\GameObject\Champion\Kindred
    <- Public\GameObject\Champion\Kindred
02. GameObject\01. Champions\00. Champion\15. LeeSin
    <- Private\GameObject\Champion\LeeSin
    <- Public\GameObject\Champion\LeeSin
02. GameObject\01. Champions\00. Champion\16. MasterYi
    <- Private\GameObject\Champion\MasterYi
    <- Public\GameObject\Champion\MasterYi
02. GameObject\01. Champions\00. Champion\17. Sylas
    <- Private\GameObject\Champion\Sylas
    <- Public\GameObject\Champion\Sylas
02. GameObject\01. Champions\01. Def
    <- Public\GameObject
02. GameObject\01. Champions\02. Table
    <- Private\GameObject
02. GameObject\01. Champions\03. SpawnService
    <- Private\GameObject
    <- Public\GameObject
02. GameObject\02. FX
    <- Public\GameObject\FX
02. GameObject\02. FX\00. Mesh
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\01. WindWall
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\02. Beam
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\03. Billboard
    <- Public\GameObject\FX
02. GameObject\02. FX\04. CuePlayer
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\05. LifeCycle
    <- ..\EngineSDK\inc\FX
02. GameObject\02. FX\06. Ribbon
    <- Public\GameObject\FX
02. GameObject\02. FX\07. FxSystem
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\08. Legacy\00. AssetDumper
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\08. Legacy\01. Manifest
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\08. Legacy\02. Adapter
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\02. FX\09. WFX
    <- Private\GameObject\FX
    <- Public\GameObject\FX
02. GameObject\03. Projectile
    <- Private\GameObject\Projectile
    <- Public\GameObject\Projectile
02. GameObject\04. Skill
    <- Private\GameObject
    <- Public\GameObject
03. GamePlay
    <- Private\GamePlay
    <- Private\GamePlay\System
    <- Public\GamePlay
    <- Public\GamePlay\Systems
03. GamePlay\00. System\00. Damage
    <- Private\GamePlay\Systems
    <- Public\GamePlay\Systems
03. GamePlay\00. System\01. Input
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\01. Skill\00. Dispatch
    <- Private\GamePlay\System
    <- Public\GamePlay\Systems
03. GamePlay\01. Skill\01. HookContext
    <- Public\GamePlay
03. GamePlay\01. Skill\02. HookRegistry
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\01. Skill\03. Registry
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\01. Skill\04. VisualHookRegistry
    <- Private\GamePlay
03. GamePlay\02. Champion\00. Catalog
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\02. Champion\01. ModuleBootstrap
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\02. Champion\02. Registry
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\02. Champion\03. Champion\00. Yone
    <- Private\ECS\Systems
    <- Public\ECS\Systems
03. GamePlay\03. CommandQueue
    <- Private\GamePlay
    <- Public\GamePlay
03. GamePlay\04. VisualHookRegistry
    <- Public\GamePlay
03. GamePlay\05. Smoke
    <- Private\GamePlay
04. Manager
    <- Private\Manager
    <- Public\Manager
04. Manager\00. Structure
    <- Private\Manager
    <- Public\Manager
04. Manager\01. Jungle
    <- Private\Manager
    <- Public\Manager
04. Manager\02. Minion
    <- Private\Manager
    <- Public\Manager
04. Manager\03. Bush
    <- Private\Manager
    <- Public\Manager
05. UI\00. CombatDebug
    <- Private\UI
    <- Public\UI
05. UI\01. MapTuner
    <- Private\UI
    <- Public\UI
05. UI\02. RenderDebug
    <- Private\UI
    <- Public\UI
05. UI\03. DebugDraw
    <- Private\UI
    <- Public\UI
05. UI\05. SkillTiming
    <- Private\UI
    <- Public\UI
05. UI\06. ChampionTuner
    <- Private\UI
    <- Public\UI
05. UI\07. EffectTuner
    <- Private\UI
    <- Public\UI
05. UI\08. Minimap
    <- Private\UI
    <- Public\UI
05. UI\09. AIDebug
    <- Private\UI
    <- Public\UI
05. UI\10. ImageScenePresenter
    <- Private\UI
    <- Public\UI
05. UI\11. WfxEffectTool
    <- Private\UI
    <- Public\UI
05. UI\11. WfxEffectTool\00. AssetCatalog
    <- Private\UI
    <- Public\UI
05. UI\12. ModelAnim
    <- Private\UI
    <- Public\UI
06. Network\Backend
    <- Public\Network\Backend
06. Network\Backend\00. Auth
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\01. Shop
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\02. Match
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\03. Payment
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\04. Profile
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\05. Http
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Backend\06. Replay
    <- Private\Network\Backend
    <- Public\Network\Backend
06. Network\Client\00. InputBuffer
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\01. CommandSerializer
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\02. EventApplier
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\03. SnapshotApplier
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\04. NetworkEventTrace
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\05. GameSessionClient
    <- Private\Network\Client
    <- Public\Network\Client
06. Network\Client\06. UDPClientNetwork
    <- ..\Shared\Network
    <- Private\Network\Client
06. Network\Client\07. TCPClientNetwork
    <- Private\Network\Client
    <- Public\Network\Client
07. Data
    <- Private\Data
07. Data\00. Generated
    <- Private\Data\Generated
08. Dev
    <- Private\Dev
    <- Public\Dev
09. GameModule
    <- Public\GameModule
09. GameModule\00. LOL
    <- Private\GameModule\LOL
    <- Public\GameModule\LOL
09. GameModule\01. LaunchConfig
    <- Public\GameModule
09. GameModule\02. ModuleRegistry
    <- Private\GameModule
    <- Public\GameModule
09. GameModule\03. GameProduct
    <- Public\GameModule
10. Shell
    <- Private\ClientShell
    <- Public\ClientShell
11. GameMode
    <- Public\GameMode
11. GameMode\00. LOL
    <- Private\GameMode\LOL
    <- Public\GameMode\LOL
11. GameMode\01. Catalog
    <- Private\GameMode
    <- Public\GameMode
11. GameMode\02. Def
    <- Public\GameMode
12. Replay
    <- Private\Replay
    <- Public\Replay
99. Defines
    <- Public
```

### 디스크에 있으나 vcxproj 미등록 (8)

```text
Client\Bin\Resource\Texture\UI\DELETE\CBlockBatchBuffer.cpp
Client\Bin\Resource\Texture\UI\DELETE\CBlockBatchBuffer.h
Client\Bin\Resource\Texture\UI\DELETE\CBlockMgr.cpp
Client\Bin\Resource\Texture\UI\DELETE\CBlockMgr.h
Client\Bin\Shader\PostProcess.fx
Client\Private\Network\Backend\SnapshotApplier.cpp
Client\Private\Scene\Scene_GameSelect.cpp
Client\Public\Network\Client\AIDebugEvidenceDecoder.h
```


---

## Server  (`Server\Include\Server.vcxproj`)

- disk scan root: `Server`
- per-tag: {"ClInclude": 30, "ClCompile": 40}
- filters file: 있음

### 필터 트리 (35개 정의)

```text
00. Server
01. Network
  00. IOCP
  01. Session
    Session
  02. PacketDispatcher
  03. FrameParser
  04. UDP
02. Game
  00. GameRoom
    00. Tick
    01. Replication
    02. Commands
    03. Lobby
    04. SmokeRoster
    05. Nav
    06. Internal
    07. Spawn
    08. UnitAI
    09. Projectiles
    10. WorldBootstrap
  05. SnapshotBuilder
  07. Replay
  08. Minion
    00. FlowField
    01. WaveRuntime
    02. Tuning
  09. ChampionAI
  10. ServerEntry
  11. Factory
03. Security
  01. LagCompensation
04. Data
  00. Generated
  01. ThirdParty
```

### 필터 → 실제 물리 dir 매핑

```text
00. Server
    <- Private
01. Network\00. IOCP
    <- Private\Network
    <- Public\Network
01. Network\01. Session
    <- Private\Network
    <- Public\Network
01. Network\01. Session\Session
    <- Private\Network
    <- Public\Network
01. Network\02. PacketDispatcher
    <- Private\Network
    <- Public\Network
01. Network\03. FrameParser
    <- Private\Network
    <- Public\Network
01. Network\04. UDP
    <- ..\Shared\Network
    <- Private\Network
    <- Public\Network
02. Game\00. GameRoom
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\00. Tick
    <- Private\Game
02. Game\00. GameRoom\01. Replication
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\02. Commands
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\03. Lobby
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\04. SmokeRoster
    <- Private\Game
02. Game\00. GameRoom\05. Nav
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\06. Internal
    <- Private\Game
02. Game\00. GameRoom\07. Spawn
    <- Private\Game
02. Game\00. GameRoom\08. UnitAI
    <- Private\Game
02. Game\00. GameRoom\09. Projectiles
    <- Private\Game
    <- Public\Game
02. Game\00. GameRoom\10. WorldBootstrap
    <- Private\Game
    <- Public\Game
02. Game\05. SnapshotBuilder
    <- Private\Game
    <- Public\Game
02. Game\07. Replay
    <- Private\Backend
    <- Private\Game
    <- Public\Backend
    <- Public\Game
02. Game\08. Minion\00. FlowField
    <- Private\Game
    <- Public\Game
02. Game\08. Minion\01. WaveRuntime
    <- Private\Game
    <- Public\Game
02. Game\09. ChampionAI
    <- Private\Game
    <- Public\Game
02. Game\10. ServerEntry
    <- Private\Game
    <- Public\Game
02. Game\11. Factory
    <- Private\Game\Factory
03. Security\01. LagCompensation
    <- Private\Security
    <- Public\Security
04. Data
    <- Private\Data
04. Data\00. Generated
    <- Private\Data\Generated
04. Data\01. ThirdParty
    <- Private\Data\ThirdParty
```


---

## GameSim  (`Shared\GameSim\Include\GameSim.vcxproj`)

- disk scan root: `Shared`
- per-tag: {"ClInclude": 181, "ClCompile": 60}
- filters file: 있음

### 필터 트리 (64개 정의)

```text
Champions
  Annie
  Ashe
  Ezreal
  Fiora
  Garen
  Irelia
  Jax
  Kalista
  Kindred
  LeeSin
  MasterYi
  Riven
  Sylas
  Viego
  Yasuo
  Yone
  Zed
Components
Core
  Checkpoint
  Debug
  Determinism
  Ecs
  World
Definitions
Feedback
Generated
Registries
  ChampionGameData
  ChampionStats
  Reward
Replication
Spawn
Systems
  AreaAura
  AttackChase
  Buff
  ChampionAI
  Combat
  CommandExecutor
  Damage
  Death
  DeterministicEntityIterator
  Experience
  GameplayHookRegistry
  GameplayStateQuery
  Gold
  Item
  JungleAI
  Move
  PendingHit
  Recall
  ReplicatedEventQueue
  ReplicatedEventSerializer
  Rune
  Shield
  SkillCooldown
  SkillRank
  SpellbookFormOverride
  Stat
  StatusEffect
  Turret
  WaypointPatrol
```

### 필터 → 실제 물리 dir 매핑

```text
<ROOT>
    <- GameSim\Components
Champions\Annie
    <- GameSim\Champions\Annie
Champions\Ashe
    <- GameSim\Champions\Ashe
Champions\Ezreal
    <- GameSim\Champions\Ezreal
Champions\Fiora
    <- GameSim\Champions\Fiora
Champions\Garen
    <- GameSim\Champions\Garen
Champions\Irelia
    <- GameSim\Champions\Irelia
Champions\Jax
    <- GameSim\Champions\Jax
Champions\Kalista
    <- GameSim\Champions\Kalista
Champions\Kindred
    <- GameSim\Champions\Kindred
Champions\LeeSin
    <- GameSim\Champions\LeeSin
Champions\MasterYi
    <- GameSim\Champions\MasterYi
Champions\Riven
    <- GameSim\Champions\Riven
Champions\Sylas
    <- GameSim\Champions\Sylas
Champions\Viego
    <- GameSim\Champions\Viego
Champions\Yasuo
    <- GameSim\Champions\Yasuo
Champions\Yone
    <- GameSim\Champions\Yone
Champions\Zed
    <- GameSim\Champions\Zed
Components
    <- GameSim\Components
Core\Checkpoint
    <- GameSim\Core\Checkpoint
Core\Debug
    <- GameSim\Core\Debug
Core\Determinism
    <- GameSim\Core\Determinism
Core\Ecs
    <- GameSim\Core\Ecs
Core\World
    <- GameSim\Core\World
Definitions
    <- GameSim\Definitions
Feedback
    <- GameSim\Feedback
Generated
    <- GameSim\Generated
Registries\Reward
    <- GameSim\Registries\Reward
Replication
    <- GameSim\Replication
Spawn
    <- GameSim\Spawn
Systems\AreaAura
    <- GameSim\Systems\AreaAura
Systems\AttackChase
    <- GameSim\Systems\AttackChase
Systems\Buff
    <- GameSim\Systems\Buff
Systems\ChampionAI
    <- GameSim\Systems\ChampionAI
Systems\Combat
    <- GameSim\Systems\Combat
Systems\CommandExecutor
    <- GameSim\Systems\CommandExecutor
Systems\Damage
    <- GameSim\Systems\Damage
Systems\Death
    <- GameSim\Systems\Death
Systems\DeterministicEntityIterator
    <- GameSim\Systems\DeterministicEntityIterator
Systems\Experience
    <- GameSim\Systems\Experience
Systems\GameplayHookRegistry
    <- GameSim\Systems\GameplayHookRegistry
Systems\GameplayStateQuery
    <- GameSim\Systems\GameplayStateQuery
Systems\Gold
    <- GameSim\Systems\Gold
Systems\Item
    <- GameSim\Systems\Item
Systems\JungleAI
    <- GameSim\Systems\JungleAI
Systems\Move
    <- GameSim\Systems\Move
Systems\PendingHit
    <- GameSim\Systems\PendingHit
Systems\Recall
    <- GameSim\Systems\Recall
Systems\ReplicatedEventQueue
    <- GameSim\Systems\ReplicatedEventQueue
Systems\ReplicatedEventSerializer
    <- GameSim\Systems\ReplicatedEventSerializer
Systems\Rune
    <- GameSim\Systems\Rune
Systems\Shield
    <- GameSim\Systems\Shield
Systems\SkillCooldown
    <- GameSim\Systems\SkillCooldown
Systems\SkillRank
    <- GameSim\Systems\SkillRank
Systems\SpellbookFormOverride
    <- GameSim\Systems\SpellbookFormOverride
Systems\Stat
    <- GameSim\Systems\Stat
Systems\StatusEffect
    <- GameSim\Systems\StatusEffect
Systems\Turret
    <- GameSim\Systems\Turret
Systems\WaypointPatrol
    <- GameSim\Systems\WaypointPatrol
```

### 디스크에 있으나 vcxproj 미등록 (31)

```text
Shared\GameSim\Definitions\RuneGameplayDef.h
Shared\GameSim\Generated\ChampionAIPolicyData.generated.inl
Shared\Network\PacketDef.h
Shared\Network\PacketEnvelope.h
Shared\Network\PacketSemantics.h
Shared\Network\PacketType.h
Shared\Network\SeqMath.h
Shared\Network\UdpFragmentCodec.h
Shared\Network\UdpFragmentHeader.h
Shared\Network\UdpHandshake.h
Shared\Network\UdpOrderedReceiveQueue.h
Shared\Network\UdpPacketCodec.h
Shared\Network\UdpPacketHeader.h
Shared\Network\UdpReassemblyBuffer.h
Shared\Network\UdpReliabilityChannel.cpp
Shared\Network\UdpReliabilityChannel.h
Shared\Replay\ReplayFormat.h
Shared\Schemas\Command.fbs
Shared\Schemas\Event.fbs
Shared\Schemas\Generated\cpp\Command_generated.h
Shared\Schemas\Generated\cpp\Event_generated.h
Shared\Schemas\Generated\cpp\Hello_generated.h
Shared\Schemas\Generated\cpp\LobbyCommand_generated.h
Shared\Schemas\Generated\cpp\LobbyState_generated.h
Shared\Schemas\Generated\cpp\LobbyTypes_generated.h
Shared\Schemas\Generated\cpp\Snapshot_generated.h
Shared\Schemas\Hello.fbs
Shared\Schemas\LobbyCommand.fbs
Shared\Schemas\LobbyState.fbs
Shared\Schemas\LobbyTypes.fbs
Shared\Schemas\Snapshot.fbs
```


---

## WintersAssetConverter  (`Tools\WintersAssetConverter\WintersAssetConverter.vcxproj`)

- disk scan root: `Tools\WintersAssetConverter`
- per-tag: {"ClCompile": 14}
- filters file: 있음

### 필터 트리 (8개 정의)

```text
00. Engine Shared
  AssetFormat
    Anim
    Common
    Material
    Mesh
  Resource
01. Tools
```

### 필터 → 실제 물리 dir 매핑

```text
00. Engine Shared\AssetFormat\Anim
    <- ..\..\Engine\Private\AssetFormat\Anim
00. Engine Shared\AssetFormat\Common
    <- ..\..\Engine\Private\AssetFormat\Common
00. Engine Shared\AssetFormat\Material
    <- ..\..\Engine\Private\AssetFormat\Material
00. Engine Shared\AssetFormat\Mesh
    <- ..\..\Engine\Private\AssetFormat\Mesh
00. Engine Shared\Resource
    <- ..\..\Engine\Private\Resource
01. Tools
    <- ..\..\Engine\Private\Tools\AssetConverter
```


---

## SimLab  (`Tools\SimLab\SimLab.vcxproj`)

- disk scan root: `Tools\SimLab`
- per-tag: {"ClCompile": 2}
- filters file: 있음

### 필터 트리 (2개 정의)

```text
00. Main
01. Generated
```

### 필터 → 실제 물리 dir 매핑

```text
00. Main
    <- 
01. Generated
    <- ..\..\Server\Private\Data\Generated
```


---

## ReplayClientSmoke  (`Tools\Harness\ReplayClientSmoke.vcxproj`)

- disk scan root: `Tools\Harness`
- per-tag: {"ClCompile": 4}
- filters file: **없음**

### 필터 트리 (0개 정의)

```text
```

### 필터 → 실제 물리 dir 매핑

```text
<NO-FILTERS-FILE>
    <- 
    <- ..\..\Client\Private\Network\Backend
    <- ..\..\Client\Private\Replay
```

### 디스크에 있으나 vcxproj 미등록 (10)

```text
Tools\Harness\GameRoomBotMatchSoak.cpp
Tools\Harness\GameRoomProjectileIntegrationProbe.cpp
Tools\Harness\JobSystemStress.cpp
Tools\Harness\PresentationMutationContractProbe.cpp
Tools\Harness\ProjectileReplicationWireContractProbe.cpp
Tools\Harness\ReplayCommandContractProbe.cpp
Tools\Harness\ServerProjectileAuthorityContractProbe.cpp
Tools\Harness\TimelineRebaseContractProbe.cpp
Tools\Harness\UdpF5SessionSmoke.cpp
Tools\Harness\UdpLoopbackHarness.cpp
```


---

## EldenRingClient  (`EldenRingClient\Include\EldenRingClient.vcxproj`)

- disk scan root: `EldenRingClient`
- per-tag: {"ClInclude": 5, "ClCompile": 5, "None": 1}
- filters file: 있음

### 필터 트리 (8개 정의)

```text
00. Entry
01. App
02. Scene
  00. AssetProbe
  01. LimgraveShowcase
03. Render
  00. Settings
98. Build
```

### 필터 → 실제 물리 dir 매핑

```text
00. Entry
    <- Private
01. App
    <- Private
    <- Public
02. Scene\00. AssetProbe
    <- Private
    <- Public
02. Scene\01. LimgraveShowcase
    <- Private
    <- Public
03. Render
    <- Private
    <- Public
03. Render\00. Settings
    <- Public
98. Build
    <- 
```


---

# 물리 폴더 트리 (dir 단위, (n src)=폴더 직속 소스 수)

## Engine

```text
Engine  (0 src)
  Bin  (0 src)
    CodexPostFx  (0 src)
    CodexVerify  (0 src)
    Intermediate  (0 src)
      CodexPostFx  (0 src)
      CodexPostFxSelected  (0 src)
      CodexVerify  (0 src)
  External  (0 src)
    imgui  (11 src)
      .github  (0 src)
      backends  (42 src)
      docs  (0 src)
      examples  (0 src)
      misc  (0 src)
    lua-5.4.8  (0 src)
      doc  (0 src)
      src  (62 src)
    tracy  (1 src)
      client  (30 src)
      common  (21 src)
      libbacktrace  (13 src)
      tracy  (9 src)
  Include  (10 src)
  Private  (3 src)
    AI  (4 src)
    AssetFormat  (0 src)
      Anim  (5 src)
      Common  (2 src)
      Material  (2 src)
      Mesh  (2 src)
    Cinematic  (2 src)
    Core  (5 src)
      Profiler  (4 src)
    ECS  (5 src)
      Components  (1 src)
      Systems  (8 src)
    Editor  (1 src)
    FX  (3 src)
      Exec  (2 src)
      Graph  (2 src)
    Framework  (1 src)
    Manager  (0 src)
      Navigation  (4 src)
      Profiler  (1 src)
      UI  (6 src)
    Physics3D  (1 src)
    Platform  (2 src)
    RHI  (4 src)
      DX11  (13 src)
      DX12  (2 src)
    Renderer  (16 src)
    Resource  (8 src)
    Scene  (1 src)
    Scripting  (1 src)
    Sound  (1 src)
    Tools  (0 src)
      AssetConverter  (1 src)
    World  (2 src)
  Public  (8 src)
    AI  (5 src)
    AssetFormat  (0 src)
      Anim  (6 src)
      Common  (4 src)
      Material  (3 src)
      Mesh  (3 src)
    Cinematic  (4 src)
    Core  (6 src)
      Fiber  (3 src)
      JobSystem  (2 src)
      Profiler  (3 src)
    ECS  (9 src)
      Components  (11 src)
      Systems  (8 src)
    Editor  (1 src)
    FX  (7 src)
      Exec  (2 src)
      Graph  (2 src)
    Framework  (1 src)
    Manager  (0 src)
      Navigation  (4 src)
      Profiler  (1 src)
      UI  (9 src)
    Physics3D  (1 src)
    Platform  (4 src)
    RHI  (16 src)
      Geometry  (1 src)
    Renderer  (21 src)
    Resource  (8 src)
    Scene  (1 src)
    Scripting  (1 src)
    Sound  (2 src)
    World  (3 src)
  ThirdPartyLib  (0 src)
    Assimp  (0 src)
      Bin  (0 src)
      Inc  (0 src)
      Lib  (0 src)
    DirectXTK  (0 src)
      Bin  (0 src)
      Inc  (0 src)
      Lib  (0 src)
    FMOD  (0 src)
      Bin  (0 src)
      Inc  (8 src)
      Lib  (0 src)
    FlatBuffers  (0 src)
      Inc  (0 src)
```

## Client

```text
Client  (0 src)
  Bin  (0 src)
    CodexPostFx  (0 src)
    CodexVerify  (0 src)
    Intermediate  (0 src)
      CodexPostFxSelected  (0 src)
      CodexVerify  (0 src)
      Debug-DX12  (0 src)
      Release-DX12  (0 src)
    Resource  (0 src)
      Config  (0 src)
      EldenRing  (0 src)
      Font  (0 src)
      Sound  (0 src)
      Texture  (0 src)
      UI  (0 src)
    Shader  (1 src)
  Include  (0 src)
  Private  (3 src)
    ClientShell  (3 src)
    Data  (3 src)
      Generated  (1 src)
    Dev  (1 src)
    ECS  (0 src)
      Systems  (1 src)
    GameMode  (1 src)
      LOL  (1 src)
    GameModule  (1 src)
      LOL  (1 src)
    GameObject  (3 src)
      Champion  (0 src)
      FX  (9 src)
      Projectile  (1 src)
    GamePlay  (13 src)
      System  (3 src)
      Systems  (1 src)
    Manager  (5 src)
    Map  (1 src)
    Network  (0 src)
      Backend  (8 src)
      Client  (9 src)
    Replay  (3 src)
    Scene  (23 src)
    UI  (17 src)
  Public  (3 src)
    ClientShell  (4 src)
    Dev  (1 src)
    ECS  (0 src)
      Systems  (1 src)
    GameMode  (3 src)
      LOL  (1 src)
    GameModule  (4 src)
      LOL  (1 src)
    GameObject  (7 src)
      Champion  (0 src)
      FX  (15 src)
      Projectile  (2 src)
    GamePlay  (12 src)
      Systems  (4 src)
    Manager  (5 src)
    Map  (2 src)
    Network  (0 src)
      Backend  (10 src)
      Client  (9 src)
    Replay  (3 src)
    Scene  (17 src)
    UI  (17 src)
```

## Server

```text
Server  (0 src)
  Bin  (0 src)
    CodexVerify  (0 src)
    Intermediate  (0 src)
      CodexVerify  (0 src)
  Include  (0 src)
  Private  (1 src)
    Backend  (1 src)
    Data  (3 src)
      Generated  (1 src)
      ThirdParty  (1 src)
    Game  (27 src)
      Factory  (4 src)
    Network  (7 src)
    Security  (1 src)
  Public  (0 src)
    Backend  (1 src)
    Game  (14 src)
    Network  (7 src)
    Security  (1 src)
```

## Shared

```text
Shared  (0 src)
  GameSim  (0 src)
    Bin  (0 src)
      CodexVerify  (0 src)
      Intermediate  (0 src)
    Champions  (0 src)
      Annie  (2 src)
      Ashe  (2 src)
      Ezreal  (2 src)
      Fiora  (2 src)
      Garen  (2 src)
      Irelia  (2 src)
      Jax  (2 src)
      Kalista  (2 src)
      Kindred  (2 src)
      LeeSin  (2 src)
      MasterYi  (2 src)
      Riven  (2 src)
      Sylas  (2 src)
      Viego  (2 src)
      Yasuo  (2 src)
      Yone  (2 src)
      Zed  (2 src)
    Components  (62 src)
    Core  (0 src)
      Checkpoint  (3 src)
      Determinism  (2 src)
      Ecs  (10 src)
      World  (1 src)
    Definitions  (44 src)
    Feedback  (2 src)
    Generated  (3 src)
    Include  (0 src)
    Registries  (0 src)
      ChampionGameData  (0 src)
      ChampionStats  (0 src)
      Reward  (2 src)
      SkillScaling  (0 src)
    Replication  (1 src)
    Spawn  (2 src)
    Systems  (0 src)
      AreaAura  (2 src)
      AttackChase  (2 src)
      Buff  (2 src)
      ChampionAI  (13 src)
      Combat  (4 src)
      CommandExecutor  (2 src)
      Damage  (5 src)
      Death  (2 src)
      DeterministicEntityIterator  (1 src)
      Experience  (2 src)
      GameplayHookRegistry  (2 src)
      GameplayStateQuery  (2 src)
      Gold  (2 src)
      Item  (2 src)
      JungleAI  (2 src)
      Move  (4 src)
      PendingHit  (1 src)
      Recall  (2 src)
      ReplicatedEventQueue  (1 src)
      ReplicatedEventSerializer  (2 src)
      Rune  (2 src)
      Shield  (2 src)
      SkillCooldown  (2 src)
      SkillRank  (2 src)
      SpellbookFormOverride  (2 src)
      Stat  (2 src)
      StatusEffect  (3 src)
      Turret  (4 src)
      WaypointPatrol  (2 src)
  Network  (14 src)
  Replay  (1 src)
  Schemas  (7 src)
    Generated  (0 src)
      cpp  (7 src)
      go  (0 src)
```

## Tools

```text
Tools  (0 src)
  AIResearch  (0 src)
    Native  (1 src)
    artifacts  (0 src)
    fixtures  (0 src)
    tests  (2 src)
  Anim  (0 src)
  Bin  (0 src)
    CodexVerify  (0 src)
    Intermediate  (0 src)
  ChampionData  (0 src)
  EldenAssetPipeline  (0 src)
  External  (0 src)
    LeagueToolkitProbe  (0 src)
    vgmstream  (0 src)
  Harness  (11 src)
    Bin  (0 src)
  Intermediate  (0 src)
    SimLab  (0 src)
  Interview  (0 src)
    AIOff  (0 src)
  LoLData  (0 src)
  MushroomZero  (1 src)
  Profiler  (0 src)
  SimLab  (1 src)
  UIAtlas  (0 src)
  WintersAssetConverter  (0 src)
    Tools  (0 src)
```

## EldenRingClient

```text
EldenRingClient  (0 src)
  Bin  (0 src)
    Intermediate  (0 src)
  Include  (0 src)
  Private  (5 src)
  Public  (5 src)
```

## EldenRingEditor

```text
EldenRingEditor  (0 src)
  Bin  (0 src)
  Private  (3 src)
    World  (2 src)
  Public  (2 src)
    World  (2 src)
```

## LoLEditor

```text
LoLEditor  (0 src)
  Bin  (0 src)
  Private  (3 src)
    World  (1 src)
  Public  (2 src)
    World  (1 src)
```

## Shaders

```text
Shaders  (11 src)
  BRDF  (1 src)
  PostFx  (1 src)
  SSAO  (4 src)
```

## Data

```text
Data  (0 src)
  Account  (0 src)
  GameModes  (0 src)
  Gameplay  (0 src)
  LoL  (0 src)
```


---

# CMake 축 (2026-07-25 실측)

- CMake 타깃: `WintersEngine`(SHARED, `Engine/Private/*.cpp` glob + imgui/lua 명시 목록), `WintersElden`, `WintersLoLEditor`, `EldenRingEditor`, `WintersWorkspaceMap`(브라우징 전용 custom target). 레거시 8개 vcxproj(Client/Server/GameSim/Tools)는 CMake 빌드 대상이 아니다 — 컴파스의 "vcxproj가 레거시 빌드 정본" 규칙 그대로.
- `cmake/WintersEngine.cmake` 124~542줄: **수작업 regex 기반 `WintersEngineSourceGroup` 지도 약 90블록**. 147줄에 "Keep this domain map in sync with Engine/Include/Engine.vcxproj.filters." 주석이 있으나 이미 드리프트 실측:
  - CMake `01. Runtime\03. GameContext`·`04. Scene` vs filters `03. Scene` (GameContext 필터 없음)
  - CMake `02. RHI\02. Texture`·`03. Geometry` vs filters `03. Texture`·`04. Geometry`
  - CMake `03. Renderer\02. Cube`·`03. Model`·`05. FX`·`07. Material`·`08. FogOfWar` vs filters `01. Cube`·`02. Model`·`04. FX`·`05. Material`·`06. FogOfWar`
  - CMake `05. ECS\00. Core\10. JobSystem` vs filters `03. JobSystem`
  - CMake에는 Minion/Turret/StatusEffect 시스템 그룹 존재, filters에는 `01. UnitFlow`·`05. StatusEffect` 등 다른 세분 — 양쪽 다 서로에게 없는 그룹 보유
- `LoLEditor/CMakeLists.txt`·`EldenRingClient/CMakeLists.txt`: `source_group(TREE ...)` — 이미 물리 미러 방식.
- `cmake/WintersWorkspaceMap.cmake`: 전 레포 `source_group(TREE ... PREFIX "NN. 도메인")` 미러 + 예외 2파일 수동 제거(`Timer_Manager.cpp`, `JobCounter.h`).
- `EldenRingClient`는 vcxproj(sln)와 CMake 타깃 **이중 정의** (소스 목록 CMake에 수동 중복).

# Winters.sln 축

- 빌드 프로젝트 **7개**(Engine/Server/Client/GameSim/WintersAssetConverter/SimLab/EldenRingClient — ReplayClientSmoke.vcxproj는 sln 밖, backend-ci.yml과 Run 스크립트로 단독 빌드) + 솔루션 폴더 큐레이션: `00. Docs`/`01. Client`/`02. Engine`/`03. Server`/`04. Shared`/`05. Services`/`06. Data`/`07. Shaders`/`08. Tools`.
- `04. Shared` 아래 GameSim/Network/Schemas/Replay 하위 솔루션 폴더 트리(Champions 17종·Systems 30종 등)가 **GameSim.vcxproj.filters와 별개로 제3의 수작업 큐레이션**으로 존재.
- `05. Services`(Go 백엔드)·`06. Data`(LoL wfx 등)도 솔루션 아이템 트리로 수작업 큐레이션.

# 핵심 판정

1. 같은 소스 트리에 대해 **서로 다른 수작업 뷰가 4개** (vcxproj.filters 7개 / CMake regex 지도 / CMake WorkspaceMap / sln 솔루션 폴더) — 기계 강제 없음, 전부 상호 드리프트 실측.
2. 물리 레이아웃 자체는 전 프로젝트가 `Private/Public(/Include)` 관례로 이미 일관 — 미러의 기반은 준비돼 있음.
3. 등록 구멍 실질 4건: `Engine\Private\Core\Profiler\RenderFrameStats.h`(10+ 파일이 include), `Client\Public\Network\Client\AIDebugEvidenceDecoder.h`(등록된 SnapshotApplier.cpp가 include), `Shared\GameSim\Definitions\RuneGameplayDef.h`, `Shared\GameSim\Generated\ChampionAIPolicyData.generated.inl`.
4. 죽은 코드 후보 2건(헤더는 등록·cpp는 미등록·미컴파일): `Client\Private\Network\Backend\SnapshotApplier.cpp`(919B), `Client\Private\Scene\Scene_GameSelect.cpp`.
5. 의도적 비등록(정책 예외로 기록할 것): `Engine\Private\Tools\AssetConverter\main.cpp`(WintersAssetConverter 소유), Tools\Harness 단독 probe 10종(각자 Run*.ps1로 빌드), External/ThirdPartyLib 대량 미등록(써드파티), EngineSDK(UpdateLib.bat 산출물).
6. 물리 이상 징후: `Client\Private\GamePlay\System`과 `Systems` 공존, `Client\Bin\Resource\Texture\UI\DELETE\` 안의 소스 4파일, 빈 폴더(`Shared\GameSim\Registries\{ChampionGameData,ChampionStats,SkillScaling}`, `Tools\WintersAssetConverter\Tools`).
