#pragma once

#include <cstdint>

using EntityId = std::uint32_t;
using EntityGeneration = std::uint32_t;

constexpr EntityId kNullEntity = 0;
constexpr EntityGeneration kNullGeneration = 0;

struct EntityHandle
{
    std::uint64_t value{};

    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] EntityId GetIndex() const;
    [[nodiscard]] EntityGeneration GetGeneration() const;

    static EntityHandle Make(EntityId id, EntityGeneration generation);
};

class EntityManager
{
public:
    [[nodiscard]] EntityHandle Create();
    bool Destroy(EntityHandle handle);
    [[nodiscard]] bool TryResolve(EntityHandle handle, EntityId& outEntity) const;

private:
    // AI-OFF: 필요한 최소 상태와 helper를 직접 설계하세요.
};
