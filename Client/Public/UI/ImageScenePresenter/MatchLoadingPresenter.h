#pragma once

#include "Shared/GameSim/Definitions/LoLMatchContext.h"
#include "Resource/Texture.h"
#include "UI/ImageScenePresenter/ImageScenePresenter.h"

#include <memory>
#include <vector>

class CMatchLoadingPresenter final
{
public:
    CMatchLoadingPresenter() = default;
    ~CMatchLoadingPresenter();

    CMatchLoadingPresenter(const CMatchLoadingPresenter&) = delete;
    CMatchLoadingPresenter& operator=(const CMatchLoadingPresenter&) = delete;

    bool_t Initialize(const MatchContext& context);
    void Shutdown();
    void Render();

    bool_t HasRosterSnapshot() const { return m_bRosterSnapshotCaptured; }
    bool_t HasCompleteRosterPresentation() const
    {
        return m_bRosterSnapshotCaptured &&
            m_iExpectedChampionCardCount > 0u &&
            m_ChampionCards.size() == m_iExpectedChampionCardCount;
    }
    u32_t GetExpectedChampionCardCount() const
    {
        return m_iExpectedChampionCardCount;
    }
    u32_t GetChampionCardCount() const
    {
        return static_cast<u32_t>(m_ChampionCards.size());
    }

private:
    struct MatchLoadingCard
    {
        u32_t iSlotId = 0;
        eChampion champion = eChampion::END;
        std::unique_ptr<Engine::CTexture> pTexture{};
    };

    void RenderTeamCards(
        u32_t iBeginSlot,
        u32_t iEndSlot,
        f32_t fTop,
        const Vec4& vFrameColor);

    CImageScenePresenter m_ImageUI{};
    std::vector<MatchLoadingCard> m_ChampionCards{};
    u32_t m_iExpectedChampionCardCount = 0u;
    bool_t m_bRosterSnapshotCaptured = false;
};
