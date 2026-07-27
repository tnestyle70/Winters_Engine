#pragma once
#include "Defines.h"
#include "IScene.h"
#include "Scene/Loading/Loader.h"
#include "UI/ImageScenePresenter/MatchLoadingPresenter.h"
#include <functional>
#include <memory>

class CScene_MatchLoading final : public IScene
{
public:
    ~CScene_MatchLoading() = default;

    using LoadCallback = std::function<std::unique_ptr<IScene>()>;

    bool OnEnter() override;
    void OnExit()  override;
    void OnUpdate(f32_t dt) override;
    void OnLateUpdate(f32_t /*dt*/) override {}
    void OnRender() override;
    void OnImGui() override;

    static std::unique_ptr<CScene_MatchLoading> Create(LoadCallback onLoaded,
        f32_t fDuration = 3.f);

private:
    CScene_MatchLoading() = default;

    LoadCallback m_onLoaded{};
    std::unique_ptr<Client::CLoader> m_pLoader{};
    f32_t m_fElapsed = 0.f;
    f32_t m_fDuration = 3.f;
    bool_t m_bTransitioning = false;
    CMatchLoadingPresenter m_MatchLoadingUI{};
};
