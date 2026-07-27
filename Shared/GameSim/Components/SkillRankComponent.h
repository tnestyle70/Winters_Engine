#pragma once

#include "WintersTypes.h"

#include <type_traits>

struct SkillRankComponent
{
    static constexpr u8_t kSlotCount = 5;

    u8_t ranks[kSlotCount] = {};
    u8_t pointsAvailable = 0;
};

static_assert(std::is_trivially_copyable_v<SkillRankComponent>);
static_assert(std::is_standard_layout_v<SkillRankComponent>);
