#include "BasicAttackLab.h"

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

    suite.Run("blocked in-range segment starts chase", []
    {
        AttackContext context = MakeValidContext();
        context.segmentWalkable = false;
        const AttackDecision decision = ResolveBasicAttackDecision(context);
        Require(decision.kind == AttackDecisionKind::Chase,
            "blocked segment must chase instead of beginning attack");
        Require(decision.reason == AttackRejectReason::None,
            "blocked segment is not a rejection");
    });

    suite.Run("walkable in-range segment begins attack", []
    {
        AttackContext context = MakeValidContext();
        context.segmentWalkable = true;
        const AttackDecision decision = ResolveBasicAttackDecision(context);
        Require(decision.kind == AttackDecisionKind::BeginAttack,
            "walkable in-range segment must preserve BeginAttack");
    });

    suite.Run("rejection priority remains ahead of segment policy", []
    {
        AttackContext context = MakeValidContext();
        context.canAttack = false;
        context.segmentWalkable = false;
        const AttackDecision decision = ResolveBasicAttackDecision(context);
        Require(decision.kind == AttackDecisionKind::Reject,
            "state block must remain a rejection");
        Require(decision.reason == AttackRejectReason::StateBlocked,
            "segment policy must not hide the original rejection reason");
    });

    suite.Run("out-of-range remains chase even when segment is walkable", []
    {
        AttackContext context = MakeValidContext();
        context.distanceXZ = 7.0f;
        context.segmentWalkable = true;
        const AttackDecision decision = ResolveBasicAttackDecision(context);
        Require(decision.kind == AttackDecisionKind::Chase,
            "range policy must still chase before attack start");
    });

    std::printf("RESULT: %d/%d pressure tests passed\n", suite.passed, suite.total);
    return suite.passed == suite.total ? 0 : 1;
}
