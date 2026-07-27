#pragma once

#include <cstdint>
#include <vector>

enum class CommandKind
{
    Move,
    Skill,
    Attack
};

struct PendingCommand
{
    std::uint64_t acceptedTick{};
    std::uint64_t sessionId{};
    std::uint32_t sequenceNum{};
    CommandKind kind{};
    int payload{};
};

class CommandIngress
{
public:
    void Enqueue(PendingCommand command);
    [[nodiscard]] std::vector<PendingCommand> DrainSorted();

private:
    // AI-OFF: 필요한 최소 상태와 동기화 경계를 직접 설계하세요.
};
