#include "EntityHandleLab.h"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    void Require(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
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

    suite.Run("null handle and invalid packing", []
    {
        Require(!EntityHandle{}.IsValid(), "zero handle must be invalid");
        Require(!EntityHandle::Make(kNullEntity, 1).IsValid(),
            "index zero must be invalid");
        Require(!EntityHandle::Make(1, kNullGeneration).IsValid(),
            "generation zero must be invalid");
    });

    suite.Run("create and resolve", []
    {
        EntityManager manager;
        const EntityHandle handle = manager.Create();
        EntityId resolved = kNullEntity;

        Require(handle.IsValid(), "created handle must be valid");
        Require(handle.GetIndex() != kNullEntity, "created index must be non-zero");
        Require(handle.GetGeneration() != kNullGeneration,
            "created generation must be non-zero");
        Require(manager.TryResolve(handle, resolved), "created handle must resolve");
        Require(resolved == handle.GetIndex(), "resolved index must match the handle");
    });

    suite.Run("same-slot reuse rejects stale handle", []
    {
        EntityManager manager;
        const EntityHandle first = manager.Create();
        const EntityId firstIndex = first.GetIndex();

        Require(manager.Destroy(first), "first destroy must succeed");

        EntityId ignored = kNullEntity;
        Require(!manager.TryResolve(first, ignored), "destroyed handle must be stale");

        const EntityHandle reused = manager.Create();
        Require(reused.GetIndex() == firstIndex, "destroyed slot must be reused");
        Require(reused.GetGeneration() != first.GetGeneration(),
            "reused slot must have a different generation");
        Require(reused.value != first.value, "reused handle must differ from stale handle");
        Require(!manager.TryResolve(first, ignored), "stale handle must remain rejected");
        Require(manager.TryResolve(reused, ignored), "new handle must resolve");
    });

    suite.Run("double destroy cannot damage another entity", []
    {
        EntityManager manager;
        const EntityHandle first = manager.Create();
        const EntityHandle survivor = manager.Create();

        Require(manager.Destroy(first), "first destroy must succeed");
        Require(!manager.Destroy(first), "double destroy must be rejected");

        EntityId resolved = kNullEntity;
        Require(manager.TryResolve(survivor, resolved),
            "double destroy must not damage a live entity");
        Require(resolved == survivor.GetIndex(), "survivor must resolve to itself");
    });

    suite.Run("out-of-range and null handles are rejected", []
    {
        EntityManager manager;
        const EntityHandle live = manager.Create();
        const EntityHandle forged = EntityHandle::Make(0x7fffffffu, 1u);
        EntityId resolved = kNullEntity;

        Require(!manager.TryResolve({}, resolved), "null handle must be rejected");
        Require(!manager.Destroy({}), "null destroy must be rejected");
        Require(forged.IsValid(), "forged handle must be structurally valid");
        Require(!manager.TryResolve(forged, resolved),
            "out-of-range handle must not resolve");
        Require(!manager.Destroy(forged), "out-of-range destroy must be rejected");
        Require(manager.TryResolve(live, resolved),
            "invalid operations must not damage a live entity");
    });

    suite.Run("every previous generation stays stale", []
    {
        EntityManager manager;
        std::vector<EntityHandle> staleHandles;

        EntityHandle current = manager.Create();
        const EntityId reusedIndex = current.GetIndex();
        for (int iteration = 0; iteration < 32; ++iteration)
        {
            staleHandles.push_back(current);
            Require(manager.Destroy(current), "destroy during reuse loop must succeed");
            current = manager.Create();
            Require(current.GetIndex() == reusedIndex,
                "reuse loop must keep using the released slot");
        }

        EntityId resolved = kNullEntity;
        for (const EntityHandle stale : staleHandles)
        {
            Require(!manager.TryResolve(stale, resolved),
                "all prior generations must remain stale");
        }
        Require(manager.TryResolve(current, resolved), "latest generation must resolve");
    });

    std::printf("RESULT: %d/%d tests passed\n", suite.passed, suite.total);
    return suite.passed == suite.total ? 0 : 1;
}
