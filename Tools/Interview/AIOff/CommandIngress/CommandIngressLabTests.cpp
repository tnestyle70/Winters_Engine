#include "CommandIngressLab.h"

#include <array>
#include <cstdio>
#include <stdexcept>
#include <thread>
#include <tuple>
#include <vector>

namespace
{
    void Require(bool condition, const char* message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    bool SameCommand(const PendingCommand& lhs, const PendingCommand& rhs)
    {
        return lhs.acceptedTick == rhs.acceptedTick &&
            lhs.sessionId == rhs.sessionId &&
            lhs.sequenceNum == rhs.sequenceNum &&
            lhs.kind == rhs.kind &&
            lhs.payload == rhs.payload;
    }

    bool IsSortedByContract(const std::vector<PendingCommand>& commands)
    {
        for (std::size_t index = 1; index < commands.size(); ++index)
        {
            const PendingCommand& previous = commands[index - 1];
            const PendingCommand& current = commands[index];
            if (std::tie(previous.acceptedTick, previous.sessionId, previous.sequenceNum) >
                std::tie(current.acceptedTick, current.sessionId, current.sequenceNum))
            {
                return false;
            }
        }
        return true;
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

    suite.Run("drain transfers current ownership", []
    {
        CommandIngress ingress;
        const PendingCommand skill{ 10, 1, 1, CommandKind::Skill, 101 };
        ingress.Enqueue(skill);

        const auto firstDrain = ingress.DrainSorted();
        Require(firstDrain.size() == 1, "first drain must contain the queued command");
        Require(SameCommand(firstDrain.front(), skill), "drained command must match input");
        Require(ingress.DrainSorted().empty(), "second drain must be empty");

        const PendingCommand attack{ 11, 1, 2, CommandKind::Attack, 202 };
        ingress.Enqueue(attack);
        const auto secondDrain = ingress.DrainSorted();
        Require(secondDrain.size() == 1, "enqueue after drain must form a new batch");
        Require(SameCommand(secondDrain.front(), attack),
            "new batch must not retain the previous command");
    });

    suite.Run("move skill move becomes skill then latest move", []
    {
        CommandIngress ingress;
        ingress.Enqueue({ 20, 7, 1, CommandKind::Move, 11 });
        ingress.Enqueue({ 20, 7, 2, CommandKind::Skill, 22 });
        ingress.Enqueue({ 20, 7, 3, CommandKind::Move, 33 });

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 2, "old Move must be removed while Skill remains");
        Require(drained[0].kind == CommandKind::Skill && drained[0].sequenceNum == 2,
            "sequence sort must place Skill2 first");
        Require(drained[1].kind == CommandKind::Move && drained[1].sequenceNum == 3,
            "latest Move3 must remain after Skill2");
        Require(drained[1].payload == 33, "latest Move payload must replace the old payload");
    });

    suite.Run("move coalescing is isolated per session", []
    {
        CommandIngress ingress;
        ingress.Enqueue({ 30, 2, 1, CommandKind::Move, 201 });
        ingress.Enqueue({ 30, 1, 1, CommandKind::Move, 101 });
        ingress.Enqueue({ 30, 1, 4, CommandKind::Move, 104 });

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 2, "each session must retain one Move");
        Require(drained[0].sessionId == 1 && drained[0].sequenceNum == 4,
            "session 1 must keep its latest Move");
        Require(drained[1].sessionId == 2 && drained[1].sequenceNum == 1,
            "session 2 Move must remain independent");
    });

    suite.Run("skill and attack commands are never coalesced", []
    {
        CommandIngress ingress;
        ingress.Enqueue({ 40, 1, 1, CommandKind::Skill, 11 });
        ingress.Enqueue({ 40, 1, 2, CommandKind::Skill, 12 });
        ingress.Enqueue({ 40, 1, 3, CommandKind::Attack, 13 });
        ingress.Enqueue({ 40, 1, 4, CommandKind::Attack, 14 });

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 4, "every Skill and Attack must remain");
        for (std::size_t index = 0; index < drained.size(); ++index)
        {
            Require(drained[index].sequenceNum == index + 1,
                "non-Move commands must keep deterministic sequence order");
        }
    });

    suite.Run("drain sorts by tick session and sequence", []
    {
        CommandIngress ingress;
        ingress.Enqueue({ 51, 1, 2, CommandKind::Skill, 512 });
        ingress.Enqueue({ 50, 3, 1, CommandKind::Attack, 531 });
        ingress.Enqueue({ 50, 1, 3, CommandKind::Skill, 513 });
        ingress.Enqueue({ 50, 1, 1, CommandKind::Attack, 511 });
        ingress.Enqueue({ 50, 2, 1, CommandKind::Skill, 521 });

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 5, "all non-Move commands must drain");
        Require(IsSortedByContract(drained), "drain must follow the three-key order");
        const std::array<int, 5> expectedPayloads{ 511, 513, 521, 531, 512 };
        for (std::size_t index = 0; index < drained.size(); ++index)
        {
            Require(drained[index].payload == expectedPayloads[index],
                "three-key sort produced the wrong command order");
        }
    });

    suite.Run("equal sort keys preserve arrival order", []
    {
        CommandIngress ingress;
        ingress.Enqueue({ 60, 9, 5, CommandKind::Skill, 1001 });
        ingress.Enqueue({ 60, 9, 5, CommandKind::Attack, 1002 });
        ingress.Enqueue({ 60, 9, 5, CommandKind::Skill, 1003 });

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 3, "all equal-key events must remain");
        Require(drained[0].payload == 1001 &&
                drained[1].payload == 1002 &&
                drained[2].payload == 1003,
            "stable ordering must preserve arrival order for equal keys");
    });

    suite.Run("same input yields the same output", []
    {
        const std::array<PendingCommand, 6> input{
            PendingCommand{ 72, 2, 3, CommandKind::Move, 203 },
            PendingCommand{ 70, 1, 2, CommandKind::Skill, 102 },
            PendingCommand{ 71, 2, 1, CommandKind::Attack, 201 },
            PendingCommand{ 72, 2, 4, CommandKind::Move, 204 },
            PendingCommand{ 70, 1, 1, CommandKind::Attack, 101 },
            PendingCommand{ 71, 1, 3, CommandKind::Skill, 103 }
        };

        CommandIngress first;
        CommandIngress second;
        for (const PendingCommand& command : input)
        {
            first.Enqueue(command);
            second.Enqueue(command);
        }

        const auto firstOutput = first.DrainSorted();
        const auto secondOutput = second.DrainSorted();
        Require(firstOutput.size() == secondOutput.size(),
            "repeated runs must produce the same count");
        for (std::size_t index = 0; index < firstOutput.size(); ++index)
        {
            Require(SameCommand(firstOutput[index], secondOutput[index]),
                "repeated runs must produce identical command order");
        }
    });

    suite.Run("concurrent sessions do not lose accepted events", []
    {
        constexpr std::uint64_t kSessionCount = 4;
        constexpr std::uint32_t kLastSequence = 101;
        CommandIngress ingress;
        std::vector<std::thread> workers;

        for (std::uint64_t session = 1; session <= kSessionCount; ++session)
        {
            workers.emplace_back([session, &ingress]
            {
                for (std::uint32_t sequence = 1; sequence <= kLastSequence; ++sequence)
                {
                    const bool isSkill = sequence % 10 == 0;
                    ingress.Enqueue({
                        sequence,
                        session,
                        sequence,
                        isSkill ? CommandKind::Skill : CommandKind::Move,
                        static_cast<int>(session * 1000 + sequence)
                    });
                }
            });
        }
        for (std::thread& worker : workers)
            worker.join();

        const auto drained = ingress.DrainSorted();
        Require(drained.size() == 44,
            "four sessions must retain ten Skills and one latest Move each");
        Require(IsSortedByContract(drained), "concurrent drain must still be sorted");

        std::array<int, 5> moveCounts{};
        std::array<int, 5> skillCounts{};
        for (const PendingCommand& command : drained)
        {
            Require(command.sessionId >= 1 && command.sessionId <= kSessionCount,
                "unexpected session id in concurrent output");
            const auto index = static_cast<std::size_t>(command.sessionId);
            if (command.kind == CommandKind::Move)
            {
                ++moveCounts[index];
                Require(command.sequenceNum == kLastSequence,
                    "each session must keep only its latest Move");
            }
            else if (command.kind == CommandKind::Skill)
            {
                ++skillCounts[index];
            }
        }

        for (std::size_t session = 1; session <= kSessionCount; ++session)
        {
            Require(moveCounts[session] == 1, "each session must have one Move");
            Require(skillCounts[session] == 10, "each session must retain all Skills");
        }
    });

    std::printf("RESULT: %d/%d tests passed\n", suite.passed, suite.total);
    return suite.passed == suite.total ? 0 : 1;
}
