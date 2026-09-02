#pragma once
#include "IScene.h"
#include "Defines.h"
#include "GameObject/Camera/DynamicCamera.h"
#include "Renderer/Model/Renderer/ModelRenderer.h"
#include "Core/CTransform.h"
#include "ECS/Systems/TransformSystem.h"
#include "Manager/Navigation/NavGrid.h"
#include "Manager/Bush/Bush_Manager.h"

#include <string>
#include <vector>

#include "Map/MapDataFormats.h"
#include "Manager/Jungle/Jungle_Manager.h"          // eJungleSub 타입 참조
#include "Manager/Minion/Minion_Manager.h"          // eMinionTeam/eMinionWay 참조

#pragma push_macro("new")
#undef new
#include <imgui.h>
#pragma pop_macro("new")

class CScene_Editor final : public IScene
{
public:
    CScene_Editor() = default;
    ~CScene_Editor() override = default;

    bool OnEnter()              override;
    void OnExit()               override;
    void OnUpdate(f32_t dt)     override;
    void OnLateUpdate(f32_t dt) override;
    void OnRender()             override;
    void OnImGui()              override;

private:
    //Transform System
    unique_ptr<CTransformSystem> m_pTransformSystem = { nullptr };

    CWorld m_World{};

    // 맵 메시
    ModelRenderer m_Map{};
    CTransform    m_MapTransform{};

    // 카메라
    unique_ptr<CDynamicCamera> m_pCamera{};

    // 편집 상태
    i32_t m_iCurrentStage = 1;
    bool  m_bDirty        = false;

    // 선택
    enum class eCategory { Structure, Jungle, MinionWP, Bush, LostArkAsset };
    eCategory m_eSelectedCategory = eCategory::Structure;
    i32_t     m_iSelectedIndex    = -1;

    // Palette (Add 모드 + 선택값)
    enum class eAddMode { Structure, Jungle, MinionWP, NavGrid, Bush, LostArkAsset };
    enum class eLostArkPlacementState { Idle, PlaceAsset };
    enum class eLostArkPlacementAnchor { Origin, BottomCenter };
    enum class eLostArkAddResult
    {
        Success,
        InvalidRequest,
        ModelLoadFailed,
        AnimationNotFound,
        AnimationStartFailed,
        TextureMissing,
        PlacementAnchorUnavailable
    };
    eAddMode m_eAddMode = eAddMode::Structure;
    eLostArkPlacementState m_eLostArkPlacementState = eLostArkPlacementState::Idle;

    Winters::Map::eObjectKind m_PendingStructKind = Winters::Map::eObjectKind::Structure_Turret;
    Winters::Map::eTeam       m_PendingStructTeam = Winters::Map::eTeam::Blue;
    Winters::Map::eTurretTier m_PendingStructTier = Winters::Map::eTurretTier::Outer;
    Winters::Map::eLane       m_PendingStructLane = Winters::Map::eLane::Top;
    CJungle_Manager::eJungleSub          m_PendingJungleSub  = CJungle_Manager::eJungleSub::Baron;
    u32_t                                 m_PendingJungleCamp = 0;

    // MinionWP 편집 상태
    eMinionTeam m_PendingMinionTeam = eMinionTeam::Blue;
    eMinionWay  m_PendingMinionLane = eMinionWay::Top;

    // Bush placement state
    u32_t m_PendingBushId = 1;
    f32_t m_PendingBushRadius = 4.6f;
    f32_t m_PendingBushWidth = 8.f;
    f32_t m_PendingBushHeight = 4.f;
    char  m_szPendingBushAsset[128] =
        "Texture/MAP/output/textures/assets/maps/kitpieces/srx/textures/sru_brush.png";

    struct LostArkAssetCatalogEntry
    {
        std::string strId{};
        std::string strLabel{};
        std::string strKind{};
        std::string strMeshPath{};
        std::string strDiffusePath{};
        std::string strDefaultAnimation{};
        eLostArkPlacementAnchor ePlacementAnchor = eLostArkPlacementAnchor::Origin;
        f32_t fDefaultScale = 1.f;
        bool_t bAnimated = false;
        bool_t bTextured = false;
        bool_t bAvailable = false;
    };

    struct LostArkPlacedAsset
    {
        u64_t uPlacementId = 0u;
        std::string strAssetId{};
        std::string strAnimationName{};
        unique_ptr<ModelRenderer> pRenderer{};
        CTransform Transform{};
        bool_t bVisible = true;
        bool_t bAnimated = false;
        bool_t bAnimationTimeAdvanced = false;
        f32_t fPreviousAnimationTime = 0.f;
    };

    std::vector<LostArkAssetCatalogEntry> m_LostArkAssetCatalog{};
    std::vector<LostArkPlacedAsset> m_LostArkPlacedAssets{};
    std::string m_strPendingLostArkAssetId{};
    std::string m_strLostArkAssetStatus{ "Catalog not loaded" };
    u64_t m_uSelectedLostArkPlacementId = 0u;
    u64_t m_uNextLostArkPlacementId = 1u;
    char m_szLostArkAssetFilter[128]{};
    bool_t m_bLostArkCatalogStale = false;
    bool_t m_bLostArkPlacementDocumentInvalid = false;
    bool_t m_bEditorStateLoaded = false;

    // 마우스 좌클릭 에지 감지 (GetAsyncKeyState 직접 사용)
    unique_ptr<Engine::CNavGrid> m_pEditorNavGrid;
    int32_t m_iNavBrushRadiusCells = 2;
    bool_t m_bShowNavGridOverlay = true;

    // ImGui 패널
    void Render_MenuBar();
    void Render_Palette();
    void Render_Hierarchy();
    void Render_Inspector();

    // 파일 I/O
    bool_t SaveAllEditorState();
    bool_t LoadAllEditorState(i32_t targetStage);
    bool_t Save_CurrentStage();
    bool_t Load_CurrentStage();
    bool_t SaveCurrentNavGrid();
    bool_t LoadCurrentNavGrid();
    bool_t SaveLostArkPlacements() const;
    bool_t LoadLostArkPlacements();
    bool_t ValidateLostArkPlacements(i32_t targetStage) const;
    bool_t GetLostArkPlacementPath(i32_t stageIndex, wchar_t* pOutBuf, u32_t capacity) const;

    // 배치
    void Handle_MousePlacement();
    void PaintNavGridAt(const Vec3& worldPos, bool_t bWalkable);
    bool_t TryPickGroundPlane(Vec3& outWorld) const;
    void RenderNavGridOverlay(const Mat4& matVP);
    bool_t LoadLostArkAssetCatalog();
    void ClearLostArkPlacedAssets();
    const LostArkAssetCatalogEntry* FindLostArkCatalogEntry(const std::string& strId) const;
    LostArkPlacedAsset* FindLostArkPlacedAsset(u64_t uPlacementId);
    const LostArkPlacedAsset* FindLostArkPlacedAsset(u64_t uPlacementId) const;
    eLostArkAddResult AddLostArkPlacedAsset(const LostArkAssetCatalogEntry& entry,
        u64_t uPlacementId,
        CTransform transform,
        bool_t bVisible,
        const Vec3* pGroundAnchor = nullptr);
    static const char* GetLostArkAddResultText(eLostArkAddResult result);
    void UpdateLostArkAssets(f32_t dt);
    void RenderLostArkAssets(const Mat4& matVP);
    void RenderLostArkAssetPalette();
    void RenderLostArkAssetHierarchy();
    bool_t RenderLostArkAssetInspector();
    void HandleLostArkAssetPlacement();

    // 씬 전환
    void Request_BackToInGame();
};
