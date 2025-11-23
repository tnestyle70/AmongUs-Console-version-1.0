#pragma once
#include "Type.h"
#include "IScene.h"
#include <vector>
using std::vector; 

class Skeld; 
class MissionSystem; 
class Emergency; 
class GameState; 
class CrewWinScene;
class ImposterWinScene;
class InGameScene; 
class CrewWinScene; 
class ImposterWinScene; 
class CCTV;
class Admin; 
class Sabotage; 

class GameManager {
	IScene* m_pCurrentScene; 
	Skeld* m_pSkeld; 
	MissionSystem* m_pMissionSystem; 
	Emergency* m_pEmergency; 
	GameState* m_pGameState; 
	InGameScene* m_pInGameScene; 
	CrewWinScene* m_pCrewWinScene;
	ImposterWinScene* m_pImposterWinScene; 
	SceneType m_eNextScene = SceneType::NONE; 
	CCTV* m_pCCTV; 
	Admin* m_pAdmin; 
	Sabotage* m_pSabotage; 
	int m_iCrewCount;
	int m_iImposterCount;
public:
	GameManager(); 
	~GameManager();
public:
	void Initialize();
	void Update();
	void Release();
public:
	void RequestSceneChange(SceneType next); 
	void ApplySceneChange(); 
	IScene* CreateScene(SceneType type);
};