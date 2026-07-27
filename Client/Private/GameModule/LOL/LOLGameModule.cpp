#include "GameModule/LOL/LOLGameModule.h"

#include "GameMode/Catalog/GameModeCatalog.h"
#include "GameMode/LOL/LOLGameModeRuntime.h"
#include "GameObject/Champions/Def/ChampionDef.h"
#include "GamePlay/Champion/Catalog/ChampionCatalog.h"
#include "GamePlay/Champion/ModuleBootstrap/ChampionModuleBootstrap.h"
#include "Manager/Bush/Bush_Manager.h"
#include "Manager/Jungle/Jungle_Manager.h"
#include "Manager/Minion/Minion_Manager.h"
#include "Manager/Structure/Structure_Manager.h"
#include "Scene/CustomMode/Scene_CustomMode.h"
#include "Scene/Loading/Scene_Loading.h"

std::unique_ptr<CLOLGameModule> CLOLGameModule::Create()
{
	return std::unique_ptr<CLOLGameModule>(new CLOLGameModule());
}

bool_t CLOLGameModule::InitializeClient(const GameLaunchConfig& config)
{
	if (m_bInitialized)
		return true;

	m_Config = config;

	CGameModeCatalog::Instance().LoadFromJson();
	const GameModeDef* pModeDef = CGameModeCatalog::Instance().Find(config.strGameModeID);
	if (!pModeDef)
		pModeDef = CGameModeCatalog::Instance().GetDefaultMode();

	if (pModeDef)
	{
		m_pGameMode = CLOLGameModeRuntime::Create(*pModeDef);
		m_pGameMode->OnLoadContent();
	}

	CStructure_Manager::Get()->Initialize(nullptr);
	CJungle_Manager::Get()->Initialize(nullptr);
	CMinion_Manager::Get()->Initialize(nullptr);
	CBush_Manager::Get()->Initialize(nullptr);

	BootstrapChampionModules();
	RegisterAllLegacy();
	CChampionCatalog::Instance().RebuildFromRegistry();

	m_bInitialized = true;
	return true;
}

void CLOLGameModule::ShutdownClient()
{
	if (!m_bInitialized)
		return;

	CJungle_Manager::Get()->Shutdown();
	CMinion_Manager::Get()->Shutdown();
	CBush_Manager::Get()->Shutdown();
	CStructure_Manager::Get()->Shutdown();

	m_pGameMode.reset();
	m_bInitialized = false;
}

std::unique_ptr<IScene> CLOLGameModule::CreateInitialScene()
{
	return CScene_Loading::Create(
		eSceneID::CustomMode,
		[]() -> std::unique_ptr<IScene>
		{
			return CScene_CustomMode::Create();
		});
}
