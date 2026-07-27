#pragma once

enum class Team
{
    Blue,
    Red,
    Neutral
};

enum class AttackDecisionKind
{
    Reject,
    Chase,
    BeginAttack
};

enum class AttackRejectReason
{
    None,
    StateBlocked,
    InvalidTarget,
    MissingHealth,
    DeadTarget,
    Untargetable,
    FriendlyTarget,
    Cooldown,
    MissingTransform
};

struct AttackContext
{
    bool canAttack{true};
    bool targetExists{true};
    bool targetHasHealth{true};
    bool targetAlive{true};
    bool targetable{true};
    Team attackerTeam{Team::Blue};
    Team targetTeam{Team::Red};
    bool cooldownActive{};
    bool attackerHasTransform{true};
    bool targetHasTransform{true};
    float distanceXZ{};
    float attackRange{5.5f};
    float attackerRadius{0.5f};
    float targetRadius{0.5f};

    // AI-OFF pressure stage: 기본 11/11 통과 전에는 입력을 추가하지 마세요.
};

struct AttackDecision
{
    AttackDecisionKind kind{AttackDecisionKind::Reject};
    AttackRejectReason reason{AttackRejectReason::None};
    float effectiveRange{};
};

[[nodiscard]] AttackDecision ResolveBasicAttackDecision(const AttackContext& context);
