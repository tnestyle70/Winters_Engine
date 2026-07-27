#include "GameObject/Champion/Sylas/SylasSkills.h"

#include "GamePlay/Champion/Registry/ChampionRegistry.h"
#include "GamePlay/Skill/HookRegistry/SkillHookRegistry.h"
#include "GamePlay/Skill/Registry/SkillRegistry.h"
#include "GamePlay/VisualHookRegistry.h"
#include "GameObject/Champions/Def/ChampionDef.h"
#include "GameObject/Skill/SkillDef.h"

#include <Windows.h>

namespace
{
	constexpr u32_t kSylasBACast = MakeHookId(eChampion::SYLAS, HookVariant::BA_CastFrame);
	constexpr u32_t kSylasQCast = MakeHookId(eChampion::SYLAS, HookVariant::Q_CastFrame);
	constexpr u32_t kSylasWCast = MakeHookId(eChampion::SYLAS, HookVariant::W_CastFrame);
	constexpr u32_t kSylasECast = MakeHookId(eChampion::SYLAS, HookVariant::E_CastFrame);
	constexpr u32_t kSylasRCast = MakeHookId(eChampion::SYLAS, HookVariant::R_CastFrame);
	//?ш굅由?

void RegisterSkill(u8_t slot, const char* animKey, u32_t hookId)
	{
		SkillDef s{};
		s.champ = eChampion::SYLAS;
		s.slot = slot;
		s.animKey = animKey;
		s.bOneShot = true;
		s.castHookId = hookId;
		//?ъ씪?ъ뒪 E ?ъ뒳 ?ъ궗泥?
		if (slot == static_cast<u8_t>(eSkillSlot::BasicAttack))
		{
			s.stage2AnimKey = "skinned_mesh_sylas_attack_passive";
			}
		else if (slot == static_cast<u8_t>(eSkillSlot::E))
		{
			s.stage2AnimKey = "skinned_mesh_sylas_spell3_bhit_cast";
			}
		CSkillRegistry::Instance().Add(eChampion::SYLAS, slot, s);
	}

	struct SylasAutoRegister
	{
		SylasAutoRegister()
		{
			ChampionDef cd{};
			cd.id = eChampion::SYLAS;
			cd.animPrefix = "";
			cd.idleAnimKey = "skinned_mesh_sylas_idle";
			cd.runAnimKey = "skinned_mesh_sylas_run";
			cd.basicAttackKey = "skinned_mesh_sylas_attack_01";
			cd.basicAttackRange = 1.5f;
			cd.fbxPath = "Texture/Character/Sylas/sylas.wmesh";
			cd.shaderPath = L"Shaders/Mesh3D.hlsl";
			cd.defaultTexturePath = L"Texture/Character/Sylas/sylas_base_tx_cm.png";
			for (u32_t i = 0; i < kChampionTextureSlotMax; ++i)
				cd.texturePath[i] = cd.defaultTexturePath;
			cd.texturePath[2] = L"Texture/Character/Sylas/sylas_base_shackles_tx_cm.png";
			cd.texturePath[3] = L"Texture/Character/Sylas/sylas_base_shackles_tx_cm.png";
			cd.texturePath[4] = L"Texture/Character/Sylas/sylas_base_shackles_tx_cm.png";
			cd.texturePath[5] = L"Texture/Character/Sylas/sylas_base_shackles_tx_cm.png";
			cd.spawnPosition = { -27.f, 1.f, 6.f };
			cd.spawnScale = 0.01f;
			cd.displayName = "Sylas";
			CChampionRegistry::Instance().Add(eChampion::SYLAS, cd);

			RegisterSkill(0, "skinned_mesh_sylas_attack_01", kSylasBACast);
			RegisterSkill(1, "skinned_mesh_sylas_spell1_cast", kSylasQCast);
			RegisterSkill(2, "skinned_mesh_sylas_spell2", kSylasWCast);
			RegisterSkill(3, "skinned_mesh_sylas_spell3_dash", kSylasECast);
			RegisterSkill(4, "skinned_mesh_sylas_spell4_cast", kSylasRCast);

			CVisualHookRegistry::Instance().Register(kSylasBACast, &Sylas::Visual::OnBACastFrame);
			CVisualHookRegistry::Instance().Register(kSylasQCast, &Sylas::Visual::OnQCastFrame);
			CVisualHookRegistry::Instance().Register(kSylasWCast, &Sylas::Visual::OnWCastFrame);
			CVisualHookRegistry::Instance().Register(kSylasECast, &Sylas::Visual::OnECastFrame);
			CVisualHookRegistry::Instance().Register(kSylasRCast, &Sylas::Visual::OnRCastFrame);

		}
	};

	static SylasAutoRegister s_register;
}

void SylasKeepAlive()
{
	(void)&s_register;
}
