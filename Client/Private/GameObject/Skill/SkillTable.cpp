#include "GameObject/Skill/SkillDef.h"

#include "GamePlay/Skill/Registry/SkillRegistry.h"

const SkillDef* FindSkillDef(eChampion champ, uint8_t slot)
{
    return CSkillRegistry::Instance().Find(champ, slot);
}
