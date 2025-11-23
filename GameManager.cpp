#include "GameManager.h"
#include "Skeld.h"
#include "InGameScene.h"
#include "MissionSystem.h"
#include "ConsoleBuffer.h"
#include "Emergency.h"
#include "GameState.h"
#include "Define.h"
#include "conio.h"
#include "CrewWinScene.h"
#include "ImposterWinScene.h"
#include "pch.h"
#include "Windows.h"
#include "CCTV.h"
#include "Admin.h"
#include "Sabotage.h"

GameManager::GameManager()
{
	m_pCurrentScene = nullptr; 
	m_pSkeld = nullptr; 
	m_pGameState = nullptr; 
	m_pMissionSystem = nullptr;
	m_pEmergency = nullptr; 
	m_pCCTV = nullptr; 
	m_pInGameScene = nullptr;
	m_pCrewWinScene = nullptr; 
	m_pImposterWinScene = nullptr; 
	m_pSabotage = nullptr; 
	m_iCrewCount = 6;
	m_iImposterCount = 2; 
}

GameManager::~GameManager()
{
	cout << "GameManager 소멸자 호출" << endl; 
	Release(); 
}

void GameManager::Initialize()
{
	InitConsole(); 

	if (!m_pSkeld) {
		m_pSkeld = nullptr; 
		m_pSkeld = new Skeld; 
		m_pSkeld->Initialize();
	}
	if (!m_pMissionSystem) {
		m_pMissionSystem = nullptr;
		m_pMissionSystem = new MissionSystem(m_pSkeld);
		m_pMissionSystem->Initialize();
	}
	if (!m_pSabotage)
	{
		m_pSabotage = nullptr;
		m_pSabotage = new Sabotage(m_pSkeld);
		m_pSabotage->Initialize();
	}
	if (!m_pEmergency) {
		m_pEmergency = nullptr;
		m_pEmergency = new Emergency(m_pSkeld, this);
		m_pEmergency->Initialize();
	}
	if (!m_pGameState) {
		m_pGameState = nullptr;
		m_pGameState = new GameState(m_pMissionSystem, m_pSkeld, m_pSabotage);
		m_pGameState->Initialize();
	}
	if (!m_pCCTV) {
		m_pCCTV = nullptr;
		m_pCCTV = new CCTV(m_pSkeld, m_pGameState);
		m_pCCTV->Initialize();
	}
	if (!m_pAdmin) {
		m_pAdmin = nullptr;
		m_pAdmin = new Admin(m_pSkeld, m_pGameState);
		m_pAdmin->Initialize();
	}
	if (!m_pCurrentScene) {
		m_pCurrentScene = nullptr;
		m_pCurrentScene = new InGameScene(this, m_pSkeld, m_pMissionSystem, m_pEmergency, m_pGameState, m_pCCTV, m_pAdmin, m_pSabotage, m_iCrewCount, m_iImposterCount);
		//dynamic_cast<InGameScene*>(m_pCurrentScene)->Initialize();
		m_pCurrentScene->Initialize(); 
		//혹은 IScene에 virtual Initialize()를 깡통 함수로 만들어두고 사용한다.
	}
	if (!m_pCrewWinScene) {
		m_pCrewWinScene = nullptr;
		m_pCrewWinScene = new CrewWinScene(this);
	}
	if (!m_pImposterWinScene) {
		m_pImposterWinScene = nullptr;
		m_pImposterWinScene = new ImposterWinScene(this);
	}
	m_pEmergency->SetGameState(m_pGameState); 
	m_pMissionSystem->SetGameState(m_pGameState);  
}

void GameManager::Update()
{
	DWORD prevTick = GetTickCount();

	bool running = true;

	while (running)
	{
		DWORD currentTick = GetTickCount();
		float deltaTime = (currentTick - prevTick) / 1000.0f; // ms → 초
		prevTick = currentTick;

		m_pCurrentScene->HandleInput(); 

		m_pCurrentScene->Update(deltaTime);

		ClearScreenBuffer();

		m_pCurrentScene->Render();  

		FlipScreenBuffer(); 

		ApplySceneChange();

		Sleep(100);
	}
}

void GameManager::Release()
{
	m_pCurrentScene = nullptr;

	SAFE_DELETE(m_pSkeld);
	SAFE_DELETE(m_pGameState);
	SAFE_DELETE(m_pMissionSystem);
	SAFE_DELETE(m_pEmergency);
	SAFE_DELETE(m_pCCTV);
	SAFE_DELETE(m_pInGameScene);
	SAFE_DELETE(m_pCrewWinScene);
	SAFE_DELETE(m_pImposterWinScene);
	SAFE_DELETE(m_pSabotage);
}

void GameManager::RequestSceneChange(SceneType next)
{
	m_eNextScene = next; 
}

void GameManager::ApplySceneChange()
{
	if (m_eNextScene == SceneType::NONE)
		return;  // 바꿀 씬 없으면 아무것도 안 함

	delete m_pCurrentScene;

	m_pCurrentScene = CreateScene(m_eNextScene);

	m_eNextScene = SceneType::NONE;
}

IScene* GameManager::CreateScene(SceneType type)
{
	switch (type)
	{
	case SceneType::INGAME:
		m_pInGameScene = new InGameScene(this, m_pSkeld, m_pMissionSystem, m_pEmergency, m_pGameState, m_pCCTV, m_pAdmin, m_pSabotage, m_iCrewCount, m_iImposterCount);
		m_pInGameScene->Initialize(); //플레이어들의 위치 초기화
		return m_pInGameScene;
		break;
	case SceneType::CREW_WIN:
		//이 부분에서 생성한 씬에 대한 release를 수행해줘야 하나?
		return new CrewWinScene(this);
		break;
	case SceneType::IMPOSTER_WIN:
		return new ImposterWinScene(this);
		break;
	case SceneType::MAIN_MENU:
		return nullptr; 
		break;
	case SceneType::LOBBY:
		return nullptr;
		break;
	case SceneType::EMERGENCY_MEETING:
		return nullptr;
		break;
	case SceneType::NONE:
		return nullptr;
		break;
	default:
		break;
	}
}