#include "Game/GameRoom.h"

#include "Server/Private/Game/GameRoom/Internal/GameRoomInternal.h"
#include "Server/Private/Game/GameRoom/SmokeRoster/GameRoomSmokeRoster.h"

#include "Game/GameRoom/Nav/WalkabilityAuthority.h"
#include "Server/Private/Data/RuntimeGameplayDefinitionOverlay.h"
#include "Shared/GameSim/Components/HealthComponent.h"
#include "Shared/GameSim/Components/RespawnComponent.h"

#include "Shared/GameSim/Components/WaypointPatrolComponent.h"
#include "Shared/GameSim/Definitions/MapSpawnPoints.h"
#include "Shared/GameSim/Definitions/StageData.h"
#include "Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h"

#include "ECS/Components/SpatialAgentComponent.h"
#include "Manager/Navigation/MapSurfaceSampler.h"
#include "Manager/Navigation/MapWalkableBaker.h"
#include "Manager/Navigation/NavGrid.h"
#include "Manager/Navigation/Pathfinder.h"

#include <Windows.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <limits>
#include <string>
#include <vector>

namespace
{
    bool_t FileExistsForServer(const std::wstring& path)
    {
        const DWORD attr = GetFileAttributesW(path.c_str());
        return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) == 0;
    }

    constexpr f32_t kServerNavGridStageBoundsPadding = 4.f;
    constexpr int32_t kServerNavGridSeedCoverageRadius = 24;

    void OutputServerNavGridSummary(const char* pLabel, const Engine::CNavGrid& navGrid)
    {
        char msg[256]{};
        sprintf_s(
            msg,
            "[ServerNav] %s origin=(%.2f,%.2f) walkable=%u hash=%08X\n",
            pLabel ? pLabel : "grid",
            navGrid.Get_OriginX(),
            navGrid.Get_OriginZ(),
            navGrid.CountWalkableCells(),
            navGrid.ComputeContentHash());
        OutputServerAITrace(msg);
    }

    void PushUniqueServerPath(std::vector<std::wstring>& paths, const std::wstring& path)
    {
        if (path.empty())
            return;

        for (const std::wstring& existing : paths)
        {
            if (_wcsicmp(existing.c_str(), path.c_str()) == 0)
                return;
        }

        paths.push_back(path);
    }

    void EnsureServerTrailingSlash(std::wstring& path)
    {
        if (!path.empty() && path.back() != L'\\' && path.back() != L'/')
            path.push_back(L'\\');
    }

    void PushWorkspaceDataPathCandidate(
        std::vector<std::wstring>& paths,
        const std::wstring& startDir,
        const wchar_t* pFileName)
    {
        if (!pFileName || pFileName[0] == L'\0')
            return;

        std::wstring base = startDir;
        EnsureServerTrailingSlash(base);

        for (u32_t depth = 0; depth < 8 && !base.empty(); ++depth)
        {
            if (FileExistsForServer(base + L"Winters.sln"))
            {
                PushUniqueServerPath(paths, base + L"Data\\" + pFileName);
                return;
            }

            std::wstring trimmed = base;
            while (!trimmed.empty() && (trimmed.back() == L'\\' || trimmed.back() == L'/'))
                trimmed.pop_back();

            const size_t slash = trimmed.find_last_of(L"\\/");
            if (slash == std::wstring::npos)
                break;

            base = trimmed.substr(0, slash + 1);
        }
    }

}

void CGameRoom::InitializeServerWalkableGrid(const Winters::Map::StageData* pStage, const wchar_t* pStagePath)
{
    m_pTerrainNavGrid.reset();
    m_pPathNavGrid.reset();
    m_pMinionLaneNavGrid.reset();
    m_serverStructureNavigationStateHash = 0ull;

    WalkabilityAuthoredNavGridLoadResult authoredLoad =
        CWalkabilityAuthority::TryLoadAuthoredNavGrid(pStagePath);
    if (authoredLoad.bPathResolved)
    {
        std::wstring msg = L"[ServerNav] authored navgrid path=" + authoredLoad.path + L"\n";
        OutputServerAITraceW(msg.c_str());
    }
    if (authoredLoad.bLoadFailed)
    {
        std::wstring msg = L"[ServerNav] authored navgrid load failed path=" + authoredLoad.path + L"\n";
        OutputServerAITraceW(msg.c_str());
    }
    if (authoredLoad.pGrid)
    {
        bool_t bUseAuthoredGrid = true;
        WalkabilityNavGridCoverageResult coverage{};
        if (pStage)
            coverage = CWalkabilityAuthority::CheckNavGridCoversStageBounds(
                *authoredLoad.pGrid,
                *pStage,
                kServerNavGridStageBoundsPadding);
        if (pStage && !coverage.bCovered)
        {
            char msg[320]{};
            sprintf_s(
                msg,
                "[ServerNav] authored navgrid rejected: stage bounds x=(%.2f,%.2f) z=(%.2f,%.2f) outside origin=(%.2f,%.2f) size=(%.2f,%.2f)\n",
                coverage.bounds.minX,
                coverage.bounds.maxX,
                coverage.bounds.minZ,
                coverage.bounds.maxZ,
                authoredLoad.pGrid->Get_OriginX(),
                authoredLoad.pGrid->Get_OriginZ(),
                Engine::CNavGrid::kCellCountX * Engine::CNavGrid::kCellSize,
                Engine::CNavGrid::kCellCountY * Engine::CNavGrid::kCellSize);
            OutputServerAITrace(msg);
            bUseAuthoredGrid = false;
        }

        if (bUseAuthoredGrid)
        {
            m_pNavGrid = std::move(authoredLoad.pGrid);
            OutputServerNavGridSummary("authored navgrid loaded", *m_pNavGrid);
            CaptureServerTerrainNavGrid();
            BuildServerPathNavGrid();
            return;
        }
    }

    OutputServerAITrace("[ServerNav] authored navgrid missing or rejected; fallback bake will not match yellow debug cells\n");

    std::vector<Vec3> seeds{};
    seeds.reserve(128);

    f32_t minX = (std::numeric_limits<f32_t>::max)();
    f32_t minZ = (std::numeric_limits<f32_t>::max)();
    f32_t maxX = -(std::numeric_limits<f32_t>::max)();
    f32_t maxZ = -(std::numeric_limits<f32_t>::max)();

    auto includeBounds = [&](const Vec3& p)
    {
        minX = (std::min)(minX, p.x);
        minZ = (std::min)(minZ, p.z);
        maxX = (std::max)(maxX, p.x);
        maxZ = (std::max)(maxZ, p.z);
    };

    auto addSeed = [&](const Vec3& p)
    {
        seeds.push_back(p);
        includeBounds(p);
    };

    if (pStage)
    {
        for (const auto& waypoint : pStage->minionWaypoints)
            addSeed(Vec3{ waypoint.px, waypoint.py, waypoint.pz });

        for (const auto& structure : pStage->structures)
            includeBounds(Vec3{ structure.px, structure.py, structure.pz });

        for (const auto& jungle : pStage->jungles)
            includeBounds(Vec3{ jungle.px, jungle.py, jungle.pz });

        const LobbySlotState* pLobbySlots = GetLobbySlots();
        const u32_t lobbySlotCount = GetLobbySlotCount();
        for (u32_t i = 0; pLobbySlots && i < lobbySlotCount; ++i)
        {
            const LobbySlotState& slot = pLobbySlots[i];
            if (!slot.bHuman && !slot.bBot)
                continue;

            Vec3 spawn{};
            if (TryResolveStageFountainSpawn(
                *pStage,
                slot.slotId,
                static_cast<eTeam>(slot.team),
                spawn))
            {
                addSeed(spawn);
            }
        }
    }

    const LobbySlotState* pLobbySlots = GetLobbySlots();
    const u32_t lobbySlotCount = GetLobbySlotCount();
    for (u32_t i = 0; pLobbySlots && i < lobbySlotCount; ++i)
    {
        const LobbySlotState& slot = pLobbySlots[i];
        if (!slot.bHuman && !slot.bBot)
            continue;

        if (IsRedSylasSmokeDummySlot(slot))
        {
            addSeed(GetRedSylasSmokeDummyPosition());
            for (u8_t i = 0; i < GetRedSylasSmokePatrolPointCount(); ++i)
                addSeed(GetRedSylasSmokePatrolPoint(i));
            continue;
        }

        addSeed(GetGameSimRosterSpawnPosition(slot.slotId, slot.team, slot.bBot));
    }

    if (seeds.empty())
        addSeed(Vec3{ 0.f, 1.f, 0.f });

    m_pMapSurfaceSampler = std::make_unique<Engine::CMapSurfaceSampler>();

    const WalkabilityPathResolveResult wmeshPath = CWalkabilityAuthority::ResolveWMeshPath();
    const Mat4 mapWorld =
        Mat4::Scale(Vec3{ -0.01f, 0.01f, 0.01f }) *
        Mat4::RotationY(DirectX::XMConvertToRadians(-135.f)) *
        Mat4::Translation(Vec3{ 0.f, 0.f, 0.f });

    const bool_t bSurfaceLoaded =
        wmeshPath.bResolved &&
        m_pMapSurfaceSampler->LoadFromWMesh(wmeshPath.path.c_str(), mapWorld);

    if (bSurfaceLoaded && !pStage)
    {
        includeBounds(Vec3{ m_pMapSurfaceSampler->GetMinX(), 0.f, m_pMapSurfaceSampler->GetMinZ() });
        includeBounds(Vec3{ m_pMapSurfaceSampler->GetMaxX(), 0.f, m_pMapSurfaceSampler->GetMaxZ() });
    }

    constexpr f32_t kNavPadding = 8.f;
    minX -= kNavPadding;
    minZ -= kNavPadding;
    maxX += kNavPadding;
    maxZ += kNavPadding;

    const f32_t gridWorldX = Engine::CNavGrid::kCellCountX * Engine::CNavGrid::kCellSize;
    const f32_t gridWorldZ = Engine::CNavGrid::kCellCountY * Engine::CNavGrid::kCellSize;
    const f32_t centerX = (minX + maxX) * 0.5f;
    const f32_t centerZ = (minZ + maxZ) * 0.5f;
    m_pNavGrid = Engine::CNavGrid::Create(
        centerX - gridWorldX * 0.5f,
        centerZ - gridWorldZ * 0.5f);

    if (!bSurfaceLoaded)
    {
        m_pNavGrid->SetAllWalkable(false);
        m_pMapSurfaceSampler.reset();
        OutputServerAITrace("[ServerNav] wmesh load failed; fail-closed grid disables movement/combat traversal\n");
        OutputServerNavGridSummary("fail-closed grid", *m_pNavGrid);
        CaptureServerTerrainNavGrid();
        BuildServerPathNavGrid();
        return;
    }

    Engine::MapWalkableBakeDesc desc{};
    const bool_t bBaked = Engine::CMapWalkableBaker::BakeIntoNavGrid(
        *m_pMapSurfaceSampler,
        *m_pNavGrid,
        seeds,
        desc);

    bool_t bSeedsCovered = bBaked;
    if (bSeedsCovered)
    {
        for (const Vec3& seed : seeds)
        {
            const Engine::CNavGrid::Cell cell = m_pNavGrid->WorldToCell(seed);
            Engine::CNavGrid::Cell nearest{};
            if (m_pNavGrid->IsWalkable(cell.x, cell.y) ||
                m_pNavGrid->TryFindNearestWalkableCell(
                    cell,
                    kServerNavGridSeedCoverageRadius,
                    nearest))
            {
                continue;
            }

            char seedMsg[192]{};
            sprintf_s(
                seedMsg,
                "[ServerNav] terrain bake seed uncovered pos=(%.2f,%.2f) cell=(%d,%d)\n",
                seed.x,
                seed.z,
                cell.x,
                cell.y);
            OutputServerAITrace(seedMsg);
            bSeedsCovered = false;
            break;
        }
    }

    if (!bBaked || !bSeedsCovered)
    {
        m_pNavGrid->SetAllWalkable(false);
        OutputServerAITrace("[ServerNav] terrain bake failed or missed gameplay seeds; fail-closed grid disables movement/combat traversal\n");
        OutputServerNavGridSummary("fail-closed grid", *m_pNavGrid);
        CaptureServerTerrainNavGrid();
        BuildServerPathNavGrid();
        return;
    }

    char msg[224]{};
    sprintf_s(msg,
        "[ServerNav] walkable grid baked cells=%u seeds=%zu hash=%08X\n",
        m_pNavGrid->CountWalkableCells(),
        seeds.size(),
        m_pNavGrid->ComputeContentHash());
    OutputServerAITrace(msg);
    CaptureServerTerrainNavGrid();
    BuildServerPathNavGrid();
}

bool_t CGameRoom::CaptureServerTerrainNavGrid()
{
    m_pTerrainNavGrid.reset();
    if (!m_pNavGrid)
    {
        OutputServerAITrace(
            "[ServerNav] terrain clone aborted: source nav grid is missing\n");
        return false;
    }

    auto terrain = Engine::CNavGrid::Create(
        m_pNavGrid->Get_OriginX(),
        m_pNavGrid->Get_OriginZ());
    if (!terrain)
    {
        OutputServerAITrace(
            "[ServerNav] terrain clone aborted: allocation failed\n");
        return false;
    }

    terrain->Load_Bits(
        m_pNavGrid->Get_Bits(),
        Engine::CNavGrid::kByteSize);
    m_pTerrainNavGrid = std::move(terrain);
    return true;
}

u64_t CGameRoom::ComputeServerStructureNavigationStateHash()
{
    u64_t hash = 1469598103934665603ull;
    const auto structures =
        DeterministicEntityIterator<StructureComponent>::CollectSorted(m_world);
    for (EntityID entity : structures)
    {
        const bool_t bBlocking =
            m_world.HasComponent<TransformComponent>(entity) &&
            m_world.HasComponent<HealthComponent>(entity) &&
            !m_world.GetComponent<HealthComponent>(entity).bIsDead &&
            m_world.GetComponent<HealthComponent>(entity).fCurrent > 0.f;
        hash ^= static_cast<u64_t>(entity);
        hash *= 1099511628211ull;
        hash ^= bBlocking ? 1ull : 0ull;
        hash *= 1099511628211ull;
    }
    return hash;
}

void CGameRoom::RefreshServerStructureNavigationIfNeeded()
{
    const u64_t currentHash = ComputeServerStructureNavigationStateHash();
    if (currentHash == m_serverStructureNavigationStateHash)
        return;

    if (CarveServerStructuresOnNavGrid(false))
        ++m_serverStructureNavigationRefreshCount;
}

bool_t CGameRoom::CarveServerStructuresOnNavGrid(bool_t bRebuildDerived)
{
    if (!m_pTerrainNavGrid)
    {
        OutputServerAITrace(
            "[ServerNav] structure carve aborted: terrain clone is missing\n");
        return false;
    }

    if (!m_pNavGrid ||
        m_pNavGrid->Get_OriginX() != m_pTerrainNavGrid->Get_OriginX() ||
        m_pNavGrid->Get_OriginZ() != m_pTerrainNavGrid->Get_OriginZ())
    {
        m_pNavGrid = Engine::CNavGrid::Create(
            m_pTerrainNavGrid->Get_OriginX(),
            m_pTerrainNavGrid->Get_OriginZ());
        if (!m_pNavGrid)
        {
            OutputServerAITrace(
                "[ServerNav] structure carve aborted: grid allocation failed\n");
            return false;
        }
    }
    m_pNavGrid->Load_Bits(
        m_pTerrainNavGrid->Get_Bits(),
        Engine::CNavGrid::kByteSize);

    u32_t carvedStructures = 0;
    m_world.ForEach<StructureComponent, TransformComponent, HealthComponent>(
        std::function<void(
            EntityID,
            StructureComponent&,
            TransformComponent&,
            HealthComponent&)>(
            [&](EntityID,
                StructureComponent& structure,
                TransformComponent& transform,
                HealthComponent& health)
            {
                if (health.bIsDead || health.fCurrent <= 0.f)
                    return;

                const f32_t radius = ResolveStageStructureRadius(structure.kind, structure.tier);

                const Vec3 pos = transform.GetPosition();
                const Engine::CNavGrid::Cell center = m_pNavGrid->WorldToCell(pos);
                const int32_t rCells = static_cast<int32_t>(std::ceil(radius / Engine::CNavGrid::kCellSize));
                for (int32_t dy = -rCells; dy <= rCells; ++dy)
                {
                    for (int32_t dx = -rCells; dx <= rCells; ++dx)
                    {
                        if (dx * dx + dy * dy <= rCells * rCells)
                            m_pNavGrid->SetWalkable(center.x + dx, center.y + dy, false);
                    }
                }

                ++carvedStructures;
            }));

    if (!bRebuildDerived && m_pPathNavGrid && m_pMinionLaneNavGrid)
    {
        const MinionBehaviorDef& minionBehavior =
            ServerData::GetActiveLoLSpawnObjectDefinitionPack().minionBehavior;
        const auto RefreshDerivedAroundStructures = [&]
            (Engine::CNavGrid& derivedGrid, f32_t clearanceRadius)
            {
                m_world.ForEach<StructureComponent, TransformComponent>(
                    std::function<void(
                        EntityID,
                        StructureComponent&,
                        TransformComponent&)>(
                        [&](EntityID,
                            StructureComponent& structure,
                            TransformComponent& transform)
                        {
                            const f32_t structureRadius =
                                ResolveStageStructureRadius(
                                    structure.kind,
                                    structure.tier);
                            const int32_t repairRadiusCells =
                                static_cast<int32_t>(std::ceil(
                                    (structureRadius + clearanceRadius) /
                                    Engine::CNavGrid::kCellSize)) + 1;
                            const Engine::CNavGrid::Cell center =
                                m_pNavGrid->WorldToCell(
                                    transform.GetPosition());

                            for (int32_t dy = -repairRadiusCells;
                                dy <= repairRadiusCells;
                                ++dy)
                            {
                                for (int32_t dx = -repairRadiusCells;
                                    dx <= repairRadiusCells;
                                    ++dx)
                                {
                                    const int32_t x = center.x + dx;
                                    const int32_t y = center.y + dy;
                                    if (!derivedGrid.IsInBounds(x, y))
                                        continue;

                                    const Vec3 cellCenter =
                                        derivedGrid.CellToWorld(x, y);
                                    derivedGrid.SetWalkable(
                                        x,
                                        y,
                                        m_pNavGrid->IsAreaWalkable(
                                            cellCenter,
                                            clearanceRadius));
                                }
                            }
                        }));
            };

        RefreshDerivedAroundStructures(
            *m_pPathNavGrid,
            minionBehavior.pathAgentRadius);
        RefreshDerivedAroundStructures(
            *m_pMinionLaneNavGrid,
            minionBehavior.laneClearanceRadius);
    }

    m_serverStructureNavigationStateHash =
        ComputeServerStructureNavigationStateHash();

    char msg[224]{};
    sprintf_s(msg,
        "[ServerNav] structures carved=%u derived=%u walkable=%u hash=%08X\n",
        carvedStructures,
        bRebuildDerived ? 1u : 0u,
        m_pNavGrid->CountWalkableCells(),
        m_pNavGrid->ComputeContentHash());
    OutputServerAITrace(msg);
    if (bRebuildDerived)
        BuildServerPathNavGrid();
    return true;
}

void CGameRoom::BuildServerPathNavGrid()
{
    ++m_serverPathNavGridBuildCount;
    if (!m_pNavGrid)
    {
        m_pPathNavGrid.reset();
        m_pMinionLaneNavGrid.reset();
        return;
    }
    m_pPathNavGrid = m_pNavGrid->BuildInflated(ServerData::GetActiveLoLSpawnObjectDefinitionPack().minionBehavior.pathAgentRadius);
    m_pMinionLaneNavGrid = m_pNavGrid->BuildInflated(ServerData::GetActiveLoLSpawnObjectDefinitionPack().minionBehavior.laneClearanceRadius);

    if (!m_pPathNavGrid || !m_pMinionLaneNavGrid)
    {
        OutputServerAITrace("[ServerNav] path grid or minion lane grid inflate failed\n");
        return;
    }

    Engine::CPathfinder::PrewarmReachabilityCache(m_pPathNavGrid.get());
    Engine::CPathfinder::PrewarmReachabilityCache(m_pMinionLaneNavGrid.get());
}

bool_t CGameRoom::LoadServerStageData(
    Winters::Map::StageData& outStage,
    std::wstring& outPath) const
{
    outStage.Clear();
    outPath.clear();

    std::vector<std::wstring> candidates;

    wchar_t exePath[MAX_PATH]{};
    const DWORD len = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    if (len > 0 && len < MAX_PATH)
    {
        std::wstring exeDir = exePath;
        const size_t slash = exeDir.find_last_of(L"\\/");
        if (slash != std::wstring::npos)
        {
            exeDir.resize(slash + 1);
            PushWorkspaceDataPathCandidate(candidates, exeDir, L"Stage1.dat");
        }
    }

    wchar_t cwd[MAX_PATH]{};
    const DWORD cwdLen = GetCurrentDirectoryW(MAX_PATH, cwd);
    if (cwdLen > 0 && cwdLen < MAX_PATH)
        PushWorkspaceDataPathCandidate(candidates, cwd, L"Stage1.dat");

    for (const std::wstring& candidate : candidates)
    {
        if (Winters::Map::LoadStageDataFromFile(candidate.c_str(), outStage))
        {
            outPath = candidate;
            return true;
        }
    }

    return false;
}

void CGameRoom::CacheServerMinionWaypoints(const Winters::Map::StageData& stage)
{
    m_serverMinionWaves.CacheWaypoints(stage);
}

void CGameRoom::RebuildServerMinionFlowFields()
{
    const Engine::CNavGrid* pGrid = m_pPathNavGrid ? m_pPathNavGrid.get() : m_pNavGrid.get();
    m_serverMinionWaves.RebuildFlowFields(pGrid);
}

bool_t CGameRoom::IsWalkableXZ(const Vec3& pos) const
{
    return CWalkabilityAuthority::IsWalkableXZ(
        m_pPathNavGrid.get(),
        m_pNavGrid.get(),
        pos);
}

bool_t CGameRoom::SegmentWalkableXZ(const Vec3& from, const Vec3& to, f32_t radiusWorld) const
{
    return CWalkabilityAuthority::SegmentWalkableXZ(
        m_pNavGrid.get(),
        from,
        to,
        radiusWorld);
}

bool_t CGameRoom::TryClampMoveSegmentXZ(
    const Vec3& vFrom,
    const Vec3& vDesired,
    f32_t fRadiusWorld,
    Vec3& vOutPosition) const
{
    return CWalkabilityAuthority::TryClampMoveSegmentXZ(
        m_pNavGrid.get(),
        m_pMapSurfaceSampler.get(),
        vFrom,
        vDesired,
        fRadiusWorld,
        vOutPosition);
}

bool_t CGameRoom::TryResolveMoveTarget(const Vec3& from, const Vec3& rawTarget, Vec3& outTarget) const
{
    const MoveTargetResolveResult result = CWalkabilityAuthority::ResolveMoveTarget(
        m_pPathNavGrid.get(),
        m_pNavGrid.get(),
        m_pMapSurfaceSampler.get(),
        from,
        rawTarget,
        kMoveTargetMaxSurfaceDeltaY);

    if (result.bStartBlocked)
    {
        static u32_t s_startBlockedLogCount = 0;
        if (s_startBlockedLogCount < 64u)
        {
            char msg[256]{};
            sprintf_s(msg,
                "[ServerNav] start blocked from=(%.2f,%.2f) cell=(%d,%d) nearest=(%d,%d)\n",
                from.x,
                from.z,
                result.startCell.x,
                result.startCell.y,
                result.nearestStartCell.x,
                result.nearestStartCell.y);
            OutputServerAITrace(msg);
            ++s_startBlockedLogCount;
        }
    }

    if (result.bOutOfBounds)
    {
        static u32_t s_outOfBoundsLogCount = 0;
        if (s_outOfBoundsLogCount < 32u)
        {
            char msg[256]{};
            sprintf_s(msg,
                "[ServerNav] move reject reason=out-of-nav-bounds from=(%.2f,%.2f) target=(%.2f,%.2f) cell=(%d,%d) origin=(%.2f,%.2f)\n",
                from.x,
                from.z,
                rawTarget.x,
                rawTarget.z,
                result.rawGoalCell.x,
                result.rawGoalCell.y,
                result.gridOriginX,
                result.gridOriginZ);
            OutputServerAITrace(msg);
            ++s_outOfBoundsLogCount;
        }
        return false;
    }

    if (!result.bSuccess)
        return false;

    outTarget = result.resolvedTarget;

    if (result.surface.bRejectedBySurfaceDelta)
    {
        static u32_t s_badSurfaceLogCount = 0;
        if (s_badSurfaceLogCount < 64u)
        {
            char msg[224]{};
            sprintf_s(
                msg,
                "[ServerNav] resolve reject-surface-y fromY=%.3f sampledY=%.3f delta=%.3f xz=(%.3f,%.3f)\n",
                from.y,
                result.surface.sampledY,
                result.surface.surfaceDeltaY,
                result.surface.position.x,
                result.surface.position.z);
            OutputServerAITrace(msg);
            ++s_badSurfaceLogCount;
        }
    }

    if (result.bCorrected)
    {
        static u32_t s_correctionLogCount = 0;
        if (s_correctionLogCount < 64u)
        {
            char msg[224]{};
            sprintf_s(msg,
                "[ServerNav] bfs-corrected move goal raw=(%d,%d) resolved=(%d,%d) path=%zu\n",
                result.rawGoalCell.x,
                result.rawGoalCell.y,
                result.resolvedGoalCell.x,
                result.resolvedGoalCell.y,
                static_cast<size_t>(result.pathSize));
            OutputServerAITrace(msg);
            ++s_correctionLogCount;
        }
    }

    return true;
}

bool_t CGameRoom::TryBuildMovePath(
    const Vec3& from,
    const Vec3& rawTarget,
    Vec3* pOutWaypoints,
    u16_t maxWaypoints,
    u16_t& outWaypointCount,
    Vec3& outTarget) const
{
    outWaypointCount = 0;
    outTarget = rawTarget;
    if (!pOutWaypoints || maxWaypoints == 0)
        return false;

    const MovePathBuildResult result = CWalkabilityAuthority::BuildMovePath(
        m_pPathNavGrid.get(),
        m_pNavGrid.get(),
        m_pMapSurfaceSampler.get(),
        from,
        rawTarget,
        maxWaypoints,
        kMoveTargetMaxSurfaceDeltaY);

    outTarget = result.resolvedTarget;
    const u16_t copyCount = static_cast<u16_t>(
        (std::min)(result.waypoints.size(), static_cast<size_t>(maxWaypoints)));
    for (u16_t i = 0; i < copyCount; ++i)
        pOutWaypoints[i] = result.waypoints[i];
    outWaypointCount = copyCount;

    auto LogRejectedSurfaces = [&]()
        {
            static u32_t s_badSurfaceLogCount = 0;
            for (const WalkabilitySurfaceAdjustResult& surface : result.rejectedSurfaces)
            {
                if (s_badSurfaceLogCount >= 64u)
                    break;

                char msg[224]{};
                sprintf_s(
                    msg,
                    "[ServerNav] reject-surface-y fromY=%.3f sampledY=%.3f delta=%.3f xz=(%.3f,%.3f)\n",
                    from.y,
                    surface.sampledY,
                    surface.surfaceDeltaY,
                    surface.position.x,
                    surface.position.z);
                OutputServerAITrace(msg);
                ++s_badSurfaceLogCount;
            }
        };
    LogRejectedSurfaces();

    if (!result.bSuccess)
        return false;

    if (result.mode == eMovePathBuildMode::NoGrid)
    {
        static u32_t s_yawTraceNoGridCount = 0;
        if (s_yawTraceNoGridCount < 64u)
        {
            char msg[384]{};
            sprintf_s(
                msg,
                "[YawTrace][ServerPath] mode=no-grid from=(%.3f,%.3f,%.3f) raw=(%.3f,%.3f,%.3f) resolved=(%.3f,%.3f,%.3f) pathCount=%u\n",
                from.x,
                from.y,
                from.z,
                rawTarget.x,
                rawTarget.y,
                rawTarget.z,
                outTarget.x,
                outTarget.y,
                outTarget.z,
                static_cast<u32_t>(copyCount));
            OutputServerAITrace(msg);
            ++s_yawTraceNoGridCount;
        }
        return true;
    }

    if (result.mode == eMovePathBuildMode::Direct)
    {
        static u32_t s_yawTraceDirectCount = 0;
        if (s_yawTraceDirectCount < 512u)
        {
            char msg[512]{};
            sprintf_s(
                msg,
                "[YawTrace][ServerPath] mode=direct from=(%.3f,%.3f,%.3f) raw=(%.3f,%.3f,%.3f) resolved=(%.3f,%.3f,%.3f) path0=(%.3f,%.3f,%.3f) start=(%d,%d) goal=(%d,%d) pathCount=%u\n",
                from.x,
                from.y,
                from.z,
                rawTarget.x,
                rawTarget.y,
                rawTarget.z,
                outTarget.x,
                outTarget.y,
                outTarget.z,
                pOutWaypoints[0].x,
                pOutWaypoints[0].y,
                pOutWaypoints[0].z,
                result.startCell.x,
                result.startCell.y,
                result.rawGoalCell.x,
                result.rawGoalCell.y,
                static_cast<u32_t>(copyCount));
            OutputServerAITrace(msg);
            ++s_yawTraceDirectCount;
        }
        return true;
    }

    if (result.mode == eMovePathBuildMode::PathSingle)
    {
        static u32_t s_yawTraceSinglePathCount = 0;
        if (s_yawTraceSinglePathCount < 512u)
        {
            const Vec3 firstWaypoint = copyCount > 0 ? pOutWaypoints[0] : Vec3{};
            char msg[640]{};
            sprintf_s(
                msg,
                "[YawTrace][ServerPath] mode=path-single from=(%.3f,%.3f,%.3f) raw=(%.3f,%.3f,%.3f) resolved=(%.3f,%.3f,%.3f) path0=(%.3f,%.3f,%.3f) start=(%d,%d) goal=(%d,%d) corrected=(%d,%d) rawPath=%zu smoothedPath=%zu pathCount=%u\n",
                from.x,
                from.y,
                from.z,
                rawTarget.x,
                rawTarget.y,
                rawTarget.z,
                outTarget.x,
                outTarget.y,
                outTarget.z,
                firstWaypoint.x,
                firstWaypoint.y,
                firstWaypoint.z,
                result.startCell.x,
                result.startCell.y,
                result.rawGoalCell.x,
                result.rawGoalCell.y,
                result.resolvedGoalCell.x,
                result.resolvedGoalCell.y,
                static_cast<size_t>(result.rawPathSize),
                static_cast<size_t>(result.smoothedPathSize),
                static_cast<u32_t>(copyCount));
            OutputServerAITrace(msg);
            ++s_yawTraceSinglePathCount;
        }
        return true;
    }

    static u32_t s_yawTracePathCount = 0;
    if (s_yawTracePathCount < 512u)
    {
        const Vec3 firstWaypoint = copyCount > 0 ? pOutWaypoints[0] : Vec3{};
        char msg[640]{};
        sprintf_s(
            msg,
            "[YawTrace][ServerPath] mode=path from=(%.3f,%.3f,%.3f) raw=(%.3f,%.3f,%.3f) resolved=(%.3f,%.3f,%.3f) path0=(%.3f,%.3f,%.3f) start=(%d,%d) goal=(%d,%d) corrected=(%d,%d) rawPath=%zu smoothedPath=%zu pathCount=%u\n",
            from.x,
            from.y,
            from.z,
            rawTarget.x,
            rawTarget.y,
            rawTarget.z,
            outTarget.x,
            outTarget.y,
            outTarget.z,
            firstWaypoint.x,
            firstWaypoint.y,
            firstWaypoint.z,
            result.startCell.x,
            result.startCell.y,
            result.rawGoalCell.x,
            result.rawGoalCell.y,
            result.resolvedGoalCell.x,
            result.resolvedGoalCell.y,
            static_cast<size_t>(result.rawPathSize),
            static_cast<size_t>(result.smoothedPathSize),
            static_cast<u32_t>(copyCount));
        OutputServerAITrace(msg);
        ++s_yawTracePathCount;
    }

    return true;
}

bool_t CGameRoom::TrySampleHeight(f32_t x, f32_t z, f32_t& outY) const
{
    return CWalkabilityAuthority::TrySampleHeight(
        m_pMapSurfaceSampler.get(),
        x,
        z,
        outY);
}

bool_t CGameRoom::TryResolveServerWalkablePosition(const Vec3& vRawPos,
    int32_t maxRadius, Vec3& vOutPos) const
{
    return CWalkabilityAuthority::TryResolveWalkablePosition(
        m_pPathNavGrid.get(),
        m_pNavGrid.get(),
        m_pMapSurfaceSampler.get(),
        vRawPos,
        maxRadius,
        vOutPos);
}

void CGameRoom::SanitizeServerMoversOnNavGrid()
{
    u32_t corrected = 0u;
    m_world.ForEach<SpatialAgentComponent, TransformComponent>(
        std::function<void(EntityID, SpatialAgentComponent&, TransformComponent&)>(
            [&](EntityID entity, SpatialAgentComponent& agent, TransformComponent& transform)
            {
                if (agent.kind != eSpatialKind::Character &&
                    agent.kind != eSpatialKind::Unit)
                {
                    return;
                }

                const Vec3 pos = transform.GetPosition();
                Vec3 resolved{};
                if (!TryResolveServerWalkablePosition(pos, 16, resolved))
                    return;
                if (WintersMath::DistanceSqXZ(pos, resolved) <= 0.0001f)
                    return;

                transform.SetPosition(resolved);
                if (m_world.HasComponent<RespawnComponent>(entity))
                    m_world.GetComponent<RespawnComponent>(entity).spawnPos = resolved;
                ++corrected;
            }));

    if (corrected > 0u)
    {
        char msg[160]{};
        sprintf_s(msg, "[ServerNav] sanitized movers corrected=%u\n", corrected);
        OutputServerAITrace(msg);
    }
}

void CGameRoom::SanitizeServerWaypointPatrolsOnNavGrid()
{
    m_world.ForEach<WaypointPatrolComponent, TransformComponent>(
        std::function<void(EntityID, WaypointPatrolComponent&, TransformComponent&)>(
            [&](EntityID entity, WaypointPatrolComponent& patrol, TransformComponent& transform)
            {
                Vec3 resolvedPos{};
                if (TryResolveServerWalkablePosition(transform.GetPosition(), 16, resolvedPos))
                {
                    transform.SetPosition(resolvedPos);
                    if (m_world.HasComponent<RespawnComponent>(entity))
                        m_world.GetComponent<RespawnComponent>(entity).spawnPos = resolvedPos;
                }

                const u8_t count = (std::min)(patrol.pointCount, kWaypointPatrolMaxPoints);
                for (u8_t i = 0; i < count; ++i)
                {
                    Vec3 resolvedPoint{};
                    if (TryResolveServerWalkablePosition(patrol.points[i], 16, resolvedPoint))
                        patrol.points[i] = resolvedPoint;
                }
            }));
}

void CGameRoom::SanitizeServerMinionWaypointsOnNavGrid()
{
    m_serverMinionWaves.SanitizeWaypoints(
        [this](const Vec3& rawPos, int32_t maxRadius, Vec3& outPos)
        {
            return TryResolveServerWalkablePosition(rawPos, maxRadius, outPos);
        },
        [](const char* pText)
        {
            OutputServerAITrace(pText);
        });
}
