#include "EntityHandleLab.h"

bool EntityHandle::IsValid() const
{
    return false;
}

EntityId EntityHandle::GetIndex() const
{
    return kNullEntity;
}

EntityGeneration EntityHandle::GetGeneration() const
{
    return kNullGeneration;
}

EntityHandle EntityHandle::Make(EntityId, EntityGeneration)
{
    return {};
}

EntityHandle EntityManager::Create()
{
    return {};
}

bool EntityManager::Destroy(EntityHandle)
{
    return false;
}

bool EntityManager::TryResolve(EntityHandle, EntityId&) const
{
    return false;
}
