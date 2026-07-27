#include "BasicAttackLab.h"

#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace
{
    void Require(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    AttackContext MakeValidContext()
    {
        AttackContext context{};
        context.distanceXZ = 3.0f;
        return context;
    }

    void RequireDecision(
        const AttackDecision& decision,
        AttackDecisionKind expectedKind,
        AttackRejectReason expectedReason,
        const char* message)
    {
        Require(decision.kind == expectedKind, message);
        Require(decision.reason == expectedReason, message);
    }

    bool SameDecision(const AttackDecision& lhs, const AttackDecision& rhs)
    {
        return lhs.kind == rhs.kind &&
            lhs.reason == rhs.reason &&
            lhs.effectiveRange == rhs.effectiveRange;
    }

    struct TestSuite
    {
        template <typename Fn>
        void Run(const char* name, Fn&& fn)
        {
            ++total;
            try
            {
                fn();
                ++passed;
                std::printf("[PASS] %s\n", name);
            }
            catch (const std::exception& error)
            {
                std::printf("[FAIL] %s: %s\n", name, error.what());
            }
            catch (...)
            {
                std::printf("[FAIL] %s: unknown exception\n", name);
            }
        }

        int passed{};
        int total{};
    };
}

int main()
{
    TestSuite suite;

    suite.Run("state blocked has first priority", []
    {
        AttackContext context = MakeValidContext();
        context.canAttack = false;
        context.targetExists = false;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::StateBlocked,
            "state block must win before target validation");
    });

    suite.Run("missing target precedes component checks", []
    {
        AttackContext context = MakeValidContext();
        context.targetExists = false;
        context.targetHasHealth = false;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::InvalidTarget,
            "missing target must be rejected before component checks");
    });

    suite.Run("missing health precedes combat death", []
    {
        AttackContext context = MakeValidContext();
        context.targetHasHealth = false;
        context.targetAlive = false;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::MissingHealth,
            "missing Health must be reported before combat death");
    });

    suite.Run("dead target precedes targetability", []
    {
        AttackContext context = MakeValidContext();
        context.targetAlive = false;
        context.targetable = false;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::DeadTarget,
            "dead target must be reported before targetability");
    });

    suite.Run("untargetable precedes team rule", []
    {
        AttackContext context = MakeValidContext();
        context.targetable = false;
        context.targetTeam = Team::Blue;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::Untargetable,
            "untargetable must be reported before friendly team");
    });

    suite.Run("friendly non-neutral rejects but neutral pair is allowed", []
    {
        AttackContext friendly = MakeValidContext();
        friendly.targetTeam = Team::Blue;
        friendly.cooldownActive = true;
        RequireDecision(
            ResolveBasicAttackDecision(friendly),
            AttackDecisionKind::Reject,
            AttackRejectReason::FriendlyTarget,
            "friendly team must reject before cooldown");

        AttackContext neutral = MakeValidContext();
        neutral.attackerTeam = Team::Neutral;
        neutral.targetTeam = Team::Neutral;
        RequireDecision(
            ResolveBasicAttackDecision(neutral),
            AttackDecisionKind::BeginAttack,
            AttackRejectReason::None,
            "neutral pair must follow the product exception");
    });

    suite.Run("cooldown precedes transform checks", []
    {
        AttackContext context = MakeValidContext();
        context.cooldownActive = true;
        context.attackerHasTransform = false;
        RequireDecision(
            ResolveBasicAttackDecision(context),
            AttackDecisionKind::Reject,
            AttackRejectReason::Cooldown,
            "cooldown must be reported before missing Transform");
    });

    suite.Run("either missing transform rejects", []
    {
        AttackContext missingAttacker = MakeValidContext();
        missingAttacker.attackerHasTransform = false;
        RequireDecision(
            ResolveBasicAttackDecision(missingAttacker),
            AttackDecisionKind::Reject,
            AttackRejectReason::MissingTransform,
            "missing attacker Transform must reject");

        AttackContext missingTarget = MakeValidContext();
        missingTarget.targetHasTransform = false;
        RequireDecision(
            ResolveBasicAttackDecision(missingTarget),
            AttackDecisionKind::Reject,
            AttackRejectReason::MissingTransform,
            "missing target Transform must reject");
    });

    suite.Run("collision radii extend the inclusive attack boundary", []
    {
        AttackContext context = MakeValidContext();
        context.attackRange = 5.0f;
        context.attackerRadius = 1.0f;
        context.targetRadius = 2.0f;
        context.distanceXZ = 8.0f;

        const AttackDecision decision = ResolveBasicAttackDecision(context);
        RequireDecision(
            decision,
            AttackDecisionKind::BeginAttack,
            AttackRejectReason::None,
            "distance exactly at effective range must begin attack");
        Require(std::fabs(decision.effectiveRange - 8.0f) < 0.0001f,
            "effective range must include both collision radii");
    });

    suite.Run("distance beyond effective range starts chase", []
    {
        AttackContext context = MakeValidContext();
        context.attackRange = 5.0f;
        context.attackerRadius = 1.0f;
        context.targetRadius = 2.0f;
        context.distanceXZ = 8.01f;

        const AttackDecision decision = ResolveBasicAttackDecision(context);
        RequireDecision(
            decision,
            AttackDecisionKind::Chase,
            AttackRejectReason::None,
            "distance beyond effective range must chase");
        Require(std::fabs(decision.effectiveRange - 8.0f) < 0.0001f,
            "chase decision must report the same effective range");
    });

    suite.Run("decision is deterministic and side-effect free", []
    {
        AttackContext context = MakeValidContext();
        context.distanceXZ = 6.6f;
        const AttackDecision first = ResolveBasicAttackDecision(context);
        const AttackDecision second = ResolveBasicAttackDecision(context);

        Require(first.kind == AttackDecisionKind::Chase,
            "valid out-of-range context must produce a meaningful decision");
        Require(SameDecision(first, second),
            "same immutable context must produce the same decision");
    });

    std::printf("RESULT: %d/%d tests passed\n", suite.passed, suite.total);
    return suite.passed == suite.total ? 0 : 1;
}
