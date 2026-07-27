#include "UI/ImageScenePresenter/MatchLoadingPresenter.h"

#include "Defines.h"
#include "GameInstance.h"
#include "Scene/BanPick/LobbyRosterHelper/LobbyRosterHelpers.h"

#include <array>
#include <string>
#include <utility>

namespace
{
    constexpr f32_t kChampionCardW = 154.f;
    constexpr f32_t kChampionCardH = 280.f;
    constexpr f32_t kChampionCardGap = 20.f;
    constexpr f32_t kRedTeamTop = 38.f;
    constexpr f32_t kBlueTeamTop = 402.f;

    const Vec4 kRedFrameColor = Vec4(0.78f, 0.22f, 0.18f, 0.95f);
    const Vec4 kBlueFrameColor = Vec4(0.16f, 0.46f, 0.92f, 0.95f);
    const Vec4 kCardShadowColor = Vec4(0.f, 0.f, 0.f, 0.48f);

    bool_t HasRosterEntries(const MatchContext& context)
    {
        for (u32_t i = 0; i < kGameRosterSlotCount; ++i)
        {
            if (IsSlotOccupied(context.Roster[i]))
                return true;
        }
        return false;
    }
}

CMatchLoadingPresenter::~CMatchLoadingPresenter()
{
    Shutdown();
}

bool_t CMatchLoadingPresenter::Initialize(const MatchContext& context)
{
    Shutdown();

    if (!m_ImageUI.Initialize(
            L"Texture/UI/MatchLoadingBackground.png",
            g_iWinSizeX,
            g_iWinSizeY))
    {
        return false;
    }

    EnsureLobbyChampionCatalogReady();
    m_bRosterSnapshotCaptured = HasRosterEntries(context);
    if (!m_bRosterSnapshotCaptured)
        return true;

    IRHIDevice* pDevice = CGameInstance::Get()->Get_RHIDevice();
    if (!pDevice)
        return true;

    for (u32_t i = 0; i < kGameRosterSlotCount; ++i)
    {
        const GameRosterSlot& slot = context.Roster[i];
        if (!IsSlotOccupied(slot) ||
            !IsRosterChampionSupported(slot.champion))
        {
            continue;
        }

        const wchar_t* pPath =
            GetRosterChampionLoadscreenPath(slot.champion);
        if (!pPath)
            continue;

        ++m_iExpectedChampionCardCount;

        MatchLoadingCard card{};
        card.iSlotId = i;
        card.champion = slot.champion;
        card.pTexture = Engine::CTexture::Create(
            pDevice,
            std::wstring(pPath),
            Engine::eTexSamplerMode::Clamp,
            Engine::eTexColorSpace::IgnoreSRGB);

        if (card.pTexture)
            m_ChampionCards.emplace_back(std::move(card));
    }

    return true;
}

void CMatchLoadingPresenter::Shutdown()
{
    m_ChampionCards.clear();
    m_ImageUI.Shutdown();
    m_iExpectedChampionCardCount = 0u;
    m_bRosterSnapshotCaptured = false;
}

void CMatchLoadingPresenter::Render()
{
    if (!m_ImageUI.Begin())
        return;

    m_ImageUI.DrawBackground();
    RenderTeamCards(
        5u,
        kGameRosterSlotCount,
        kRedTeamTop,
        kRedFrameColor);
    RenderTeamCards(0u, 5u, kBlueTeamTop, kBlueFrameColor);
    m_ImageUI.End();
}

void CMatchLoadingPresenter::RenderTeamCards(
    u32_t iBeginSlot,
    u32_t iEndSlot,
    f32_t fTop,
    const Vec4& vFrameColor)
{
    std::array<const MatchLoadingCard*, 5> cards{};
    u32_t iCount = 0;

    for (const MatchLoadingCard& card : m_ChampionCards)
    {
        if (card.iSlotId >= iBeginSlot &&
            card.iSlotId < iEndSlot &&
            iCount < static_cast<u32_t>(cards.size()))
        {
            cards[iCount++] = &card;
        }
    }

    if (iCount == 0)
        return;

    const f32_t fTotalW =
        static_cast<f32_t>(iCount) * kChampionCardW +
        static_cast<f32_t>(iCount - 1u) * kChampionCardGap;
    const f32_t fLeft =
        (static_cast<f32_t>(g_iWinSizeX) - fTotalW) * 0.5f;

    for (u32_t i = 0; i < iCount; ++i)
    {
        const f32_t fX =
            fLeft +
            static_cast<f32_t>(i) *
                (kChampionCardW + kChampionCardGap);
        const ImageSourceRect shadowRect{
            fX + 6.f,
            fTop + 8.f,
            fX + kChampionCardW + 6.f,
            fTop + kChampionCardH + 8.f
        };
        const ImageSourceRect cardRect{
            fX,
            fTop,
            fX + kChampionCardW,
            fTop + kChampionCardH
        };

        m_ImageUI.DrawSourceRect(shadowRect, kCardShadowColor);
        m_ImageUI.DrawSourceImage(
            cards[i]->pTexture.get(),
            cardRect,
            Vec4(1.f, 1.f, 1.f, 1.f));
        m_ImageUI.DrawSourceRectOutline(
            cardRect,
            vFrameColor,
            2.f);
    }
}
