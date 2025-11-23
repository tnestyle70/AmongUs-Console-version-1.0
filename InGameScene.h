#pragma once
#include "IScene.h"
#include "Type.h"
#include "Define.h"
#include <vector>
using std::vector;

class GameManager;
class Skeld; 
class Player; 
class MissionSystem; 
class Emergency; 
class GameState;
class CCTV; 
class Admin; 
class Player; 
class Sabotage;

enum class UIMode
{
	NORMAL, CCTV, ADMIN, MEETING, SABOTAGE
};

class InGameScene : public IScene {
	GameManager* m_pGmr; 
	Skeld* m_pSkeld; 
	Player* m_pPlayer;
	vector<Player*> m_pvecAllPlayers; 
	vector<Player*> m_pvecCrewAI; 
	vector<Player*> m_pvecImposterAI;
	vector<Pos> m_vecCrewPos; 
	vector<Pos> m_vecImposterPos; 
	MissionSystem* m_pMissionSystem; 
	Emergency* m_pEmergency; 
	GameState* m_pGameState; 
	CCTV* m_pCCTV;
	Admin* m_pAdmin; 
	UIMode m_eUIMode;
	Sabotage* m_pSabotage;
	Pos m_tPos;
	bool m_bCCTVMode; 
	bool m_bAdminMode; 
	bool m_bEmergencyMeeting; 
	bool m_bSabotageMode; 
	int m_iCurrentCam; 
	int m_iCrewCount; 
	int m_iImposterCount; 
public:
	InGameScene(GameManager* pGameManager, Skeld* pSkeld, MissionSystem* pMissionSystem, Emergency* pEmergency, GameState* pGameState, CCTV* pCCTV, Admin* pAdmin, Sabotage* pSabotage, int iCrewCount, int iImposterCount)
		: m_pGmr(pGameManager), m_pSkeld(pSkeld), m_pMissionSystem(pMissionSystem), m_pEmergency(pEmergency), m_pGameState(pGameState), m_pCCTV(pCCTV), m_bCCTVMode(false), 
		m_bAdminMode(false),m_bEmergencyMeeting(false), m_iCurrentCam(0), m_eUIMode(UIMode::NORMAL), m_pAdmin(pAdmin), m_pSabotage(pSabotage), m_bSabotageMode(false), m_iCrewCount(iCrewCount), m_iImposterCount(iImposterCount) {};
	~InGameScene() ;
public:
	void HandleInput(); 
	void Update(float DeltaTime); 
	void Render(); 
	void Initialize();
public:
	void RenderSabotageHUD();
public:
	void InitializeSpawnPos();
	void InitAllPlayers();
	void RoundReset();
	void UpdateAI(float DeltaTime);
public:
	void HandleNormaIInput(char c, float DeltaTime); 
	void HandleActionInput(PlayerAction action); 
	void HandleCrewAIInput(Player* pCrewAI, CrewAIAction action); 
	void HandleImposterAIInput(Player* pImposterAI, ImposterAIAction action);
	void HandleCCTVInput(char c); 
	void HandleAdminInput(char c); 
	void HandleSabotageInput(char c); 
	void CompleteMission(); 
	void CompleteAIMission(Player* pCrewAI); 
public:
	void DrawGagueToBuffer(); 
public:
	void PrevCCTV(); 
	void NextCCTV(); 
};