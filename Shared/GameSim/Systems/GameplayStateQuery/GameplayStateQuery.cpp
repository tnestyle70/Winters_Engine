#include "Shared/GameSim/Systems/GameplayStateQuery/GameplayStateQuery.h"

#include "Shared/GameSim/Components/GameplayComponents.h"
#include "Shared/GameSim/Core/Ecs/TransformComponent.h"
#include "Shared/GameSim/Core/Ecs/SpatialAgentComponent.h"
#include "Shared/GameSim/Core/World/World.h"
#include "Shared/GameSim/Components/HealthComponent.h"
#include "Shared/GameSim/Components/StatComponent.h"
#include "Shared/GameSim/Components/ViegoSoulComponent.h"
#include "Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h"

#include <algorithm>
#include <cmath>

namespace
{
    bool_t IsAliveGameplayTarget(CWorld& world, EntityID entity)
    {
        if (entity == NULL_ENTITY || !world.IsAlive(entity))
            return false;

        if (!world.HasComponent<HealthComponent>(entity))
            return true;

        const auto& health = world.GetComponent<HealthComponent>(entity);
        return !health.bIsDead && health.fCurrent > 0.f;
    }

    bool_t TryResolveTeam(CWorld& world, EntityID entity, u8_t& outTeam)
    {
        const eTeam team = GameplayStateQuery::ResolveEntityTeam(world, entity);
        if (team == eTeam::TEAM_END)
            return false;

        outTeam = static_cast<u8_t>(team);
        return true;
    }

    bool_t IsEnemy(CWorld& world, EntityID observer, EntityID target)
    {
        u8_t observerTeam = 0;
        u8_t targetTeam = 0;
        if (!TryResolveTeam(world, observer, observerTeam) ||
            !TryResolveTeam(world, target, targetTeam))
        {
            return true;
        }
        return observerTeam != targetTeam;
    }
}

namespace GameplayStateQuery
{
    f32_t ResolveGameplayRadius(CWorld& world, EntityID entity)
    {
        if (entity != NULL_ENTITY && world.HasComponent<SpatialAgentComponent>(entity))
            return (std::max)(0.2f, world.GetComponent<SpatialAgentComponent>(entity).radius);
        if (entity != NULL_ENTITY && world.HasComponent<ChampionComponent>(entity))
            return 1.2f;
        if (entity != NULL_ENTITY &&
            (world.HasComponent<MinionComponent>(entity) ||
                world.HasComponent<MinionStateComponent>(entity)))
        {
            return 0.5f;
        }
        if (entity != NULL_ENTITY && world.HasComponent<StructureComponent>(entity))
            return 1.5f;
        if (entity != NULL_ENTITY && world.HasComponent<JungleComponent>(entity))
            return 1.25f;
        return 0.5f;
    }

    f32_t ResolveEffectiveBasicAttackRange(
        CWorld& world,
        EntityID source,
        EntityID target,
        f32_t attackRange)
    {
        return (std::max)(0.f, attackRange) +
            ResolveGameplayRadius(world, source) +
            ResolveGameplayRadius(world, target);
    }

    eTeam ResolveEntityTeam(CWorld& world, EntityID entity)
    {
        if (entity == NULL_ENTITY)
            return eTeam::TEAM_END;

        if (world.HasComponent<SpatialAgentComponent>(entity))
        {
            const u8_t team = world.GetComponent<SpatialAgentComponent>(entity).team;
            if (team <= static_cast<u8_t>(eTeam::Neutral))
                return static_cast<eTeam>(team);
        }
        if (world.HasComponent<ChampionComponent>(entity))
            return world.GetComponent<ChampionComponent>(entity).team;
        if (world.HasComponent<MinionComponent>(entity))
            return world.GetComponent<MinionComponent>(entity).team;
        if (world.HasComponent<MinionStateComponent>(entity))
            return world.GetComponent<MinionStateComponent>(entity).team;
        if (world.HasComponent<StructureComponent>(entity))
            return world.GetComponent<StructureComponent>(entity).team;
        if (world.HasComponent<TurretComponent>(entity))
            return world.GetComponent<TurretComponent>(entity).team;
        if (world.HasComponent<JungleComponent>(entity) ||
            world.HasComponent<JungleMonsterTag>(entity))
        {
            return eTeam::Neutral;
        }
        return eTeam::TEAM_END;
    }

    eGameplayTargetKind ResolveTargetKind(CWorld& world, EntityID entity)
    {
        if (entity == NULL_ENTITY || !world.IsAlive(entity))
            return eGameplayTargetKind::None;
        if (world.HasComponent<ChampionComponent>(entity))
            return eGameplayTargetKind::Champion;
        if (world.HasComponent<JungleComponent>(entity) ||
            world.HasComponent<JungleMonsterTag>(entity))
        {
            return eGameplayTargetKind::JungleMonster;
        }
        if (world.HasComponent<MinionComponent>(entity) ||
            world.HasComponent<MinionStateComponent>(entity))
        {
            return eGameplayTargetKind::MinionOrSummon;
        }
        if (world.HasComponent<StructureComponent>(entity) ||
            world.HasComponent<TurretComponent>(entity))
        {
            return eGameplayTargetKind::Structure;
        }
        return eGameplayTargetKind::None;
    }

    bool_t IsMobileCombatUnit(CWorld& world, EntityID entity)
    {
        const eGameplayTargetKind kind = ResolveTargetKind(world, entity);
        return kind == eGameplayTargetKind::Champion ||
            kind == eGameplayTargetKind::MinionOrSummon ||
            kind == eGameplayTargetKind::JungleMonster;
    }

    bool_t ShouldApplyBasicAttackSegmentGate(CWorld& world, EntityID source)
    {
        if (source == NULL_ENTITY || !world.HasComponent<StatComponent>(source))
            return true;

        constexpr f32_t kRangedAttackThreshold = 3.f;
        const f32_t attackRange = world.GetComponent<StatComponent>(source).attackRange;
        return !std::isfinite(attackRange) || attackRange < kRangedAttackThreshold;
    }

    bool_t IsAttackSegmentGateExemptTarget(CWorld& world, EntityID target)
    {
        return ResolveTargetKind(world, target) == eGameplayTargetKind::Structure;
    }

    bool_t HasState(CWorld& world, EntityID entity, u32_t stateFlag)
    {
        return entity != NULL_ENTITY &&
            world.HasComponent<GameplayStateComponent>(entity) &&
            (world.GetComponent<GameplayStateComponent>(entity).stateFlags & stateFlag) != 0u;
    }

    bool_t CanMove(CWorld& world, EntityID entity)
    {
        constexpr u32_t kBlocked =
            kGameplayStateCannotMoveFlag |
            kGameplayStateStunnedFlag;
        return !HasState(world, entity, kBlocked);
    }

    bool_t CanAttack(CWorld& world, EntityID entity)
    {
        constexpr u32_t kBlocked =
            kGameplayStateCannotAttackFlag |
            kGameplayStateStunnedFlag |
            kGameplayStateDisarmedFlag;
        return !HasState(world, entity, kBlocked);
    }

    bool_t CanCast(CWorld& world, EntityID entity)
    {
        constexpr u32_t kBlocked =
            kGameplayStateCannotCastFlag |
            kGameplayStateStunnedFlag;
        return !HasState(world, entity, kBlocked);
    }

    bool_t CanBeSeenBy(CWorld& world, EntityID observer, EntityID target)
    {
        if (target == NULL_ENTITY || !world.IsAlive(target))
            return false;
        if (observer == target)
            return true;
        if (observer != NULL_ENTITY && !IsEnemy(world, observer, target))
            return true;
        return !HasState(world, target, kGameplayStateInvisibleFlag);
    }

    bool_t CanBeTargetedBy(CWorld& world, EntityID observer, EntityID target)
    {
        if (!IsAliveGameplayTarget(world, target))
            return false;
        if (world.HasComponent<ViegoSoulComponent>(target))
            return false;
        if (!world.HasComponent<TargetableTag>(target))
            return false;
        if (HasState(world, target, kGameplayStateUntargetableFlag))
            return false;
        return CanBeSeenBy(world, observer, target);
    }

    bool_t CanReceiveDamage(CWorld& world, EntityID source, EntityID target)
    {
        (void)source;
        constexpr u32_t kDamageBlocked =
            kGameplayStateUntargetableFlag |
            kGameplayStateInvulnerableFlag;
        return IsAliveGameplayTarget(world, target) &&
            !HasState(world, target, kDamageBlocked);
    }

    bool_t CanReceiveProjectileHit(CWorld& world, EntityID source, EntityID target)
    {
        return CanReceiveDamage(world, source, target);
    }

    bool_t CanReceiveEnemyAbilityHit(CWorld& world, EntityID source, EntityID target)
    {
        if (target == source ||
            !IsMobileCombatUnit(world, target) ||
            !CanReceiveDamage(world, source, target) ||
            world.HasComponent<ViegoSoulComponent>(target) ||
            !world.HasComponent<TargetableTag>(target))
        {
            return false;
        }
        return source == NULL_ENTITY || IsEnemy(world, source, target);
    }

    bool_t CanReceiveCrowdControl(CWorld& world, EntityID source, EntityID target)
    {
        if (target == source ||
            !IsAliveGameplayTarget(world, target) ||
            !IsMobileCombatUnit(world, target))
        {
            return false;
        }
        if (world.HasComponent<ViegoSoulComponent>(target) ||
            !world.HasComponent<TargetableTag>(target) ||
            HasState(world, target, kGameplayStateUntargetableFlag))
        {
            return false;
        }
        return source == NULL_ENTITY || IsEnemy(world, source, target);
    }

    std::vector<EntityID> CollectEnemyMobileUnitsInCircle(
        CWorld& world,
        EntityID source,
        const Vec3& center,
        f32_t radius)
    {
        std::vector<EntityID> result;
        const f32_t clampedRadius = (std::max)(0.f, radius);
        const f32_t radiusSq = clampedRadius * clampedRadius;
        const auto entities =
            DeterministicEntityIterator<TransformComponent>::CollectSorted(world);
        result.reserve(entities.size());

        for (EntityID entity : entities)
        {
            if (!CanReceiveEnemyAbilityHit(world, source, entity))
                continue;
            const Vec3 position = world.GetComponent<TransformComponent>(entity).GetPosition();
            if (WintersMath::DistanceSqXZ(center, position) <= radiusSq)
                result.push_back(entity);
        }
        return result;
    }

    std::vector<EntityID> CollectEnemyMobileUnitsInSegment(
        CWorld& world,
        EntityID source,
        const Vec3& start,
        const Vec3& end,
        f32_t halfWidth)
    {
        std::vector<EntityID> result;
        const f32_t clampedHalfWidth = (std::max)(0.f, halfWidth);
        const f32_t halfWidthSq = clampedHalfWidth * clampedHalfWidth;
        const auto entities =
            DeterministicEntityIterator<TransformComponent>::CollectSorted(world);
        result.reserve(entities.size());

        for (EntityID entity : entities)
        {
            if (!CanReceiveEnemyAbilityHit(world, source, entity))
                continue;
            const Vec3 position = world.GetComponent<TransformComponent>(entity).GetPosition();
            if (WintersMath::DistanceSqPointToSegmentXZ(position, start, end) <= halfWidthSq)
                result.push_back(entity);
        }
        return result;
    }

    std::vector<EntityID> CollectEnemyMobileUnitsInCone(
        CWorld& world,
        EntityID source,
        const Vec3& origin,
        const Vec3& direction,
        f32_t range,
        f32_t halfAngleRad)
    {
        std::vector<EntityID> result;
        const f32_t directionLengthSq =
            direction.x * direction.x + direction.z * direction.z;
        if (directionLengthSq <= 0.000001f || range < 0.f)
            return result;

        const f32_t inverseDirectionLength = 1.f / std::sqrt(directionLengthSq);
        const Vec3 forward{
            direction.x * inverseDirectionLength,
            0.f,
            direction.z * inverseDirectionLength
        };
        const f32_t rangeSq = range * range;
        const f32_t clampedHalfAngle =
            (std::clamp)(halfAngleRad, 0.f, WintersMath::kPi);
        const f32_t minimumDot = std::cos(clampedHalfAngle);
        const auto entities =
            DeterministicEntityIterator<TransformComponent>::CollectSorted(world);
        result.reserve(entities.size());

        for (EntityID entity : entities)
        {
            if (!CanReceiveEnemyAbilityHit(world, source, entity))
                continue;

            const Vec3 position = world.GetComponent<TransformComponent>(entity).GetPosition();
            const f32_t offsetX = position.x - origin.x;
            const f32_t offsetZ = position.z - origin.z;
            const f32_t distanceSq = offsetX * offsetX + offsetZ * offsetZ;
            if (distanceSq <= 0.000001f || distanceSq > rangeSq)
                continue;

            const f32_t inverseDistance = 1.f / std::sqrt(distanceSq);
            const f32_t dot =
                offsetX * inverseDistance * forward.x +
                offsetZ * inverseDistance * forward.z;
            if (dot >= minimumDot)
                result.push_back(entity);
        }
        return result;
    }

    f32_t GetMoveSpeedMultiplier(CWorld& world, EntityID entity)
    {
        if (entity == NULL_ENTITY || !world.HasComponent<GameplayStateComponent>(entity))
            return 1.f;

        const f32_t mul = world.GetComponent<GameplayStateComponent>(entity).fMoveSpeedMul;
        return mul > 0.f ? mul : 1.f;
    }
}
