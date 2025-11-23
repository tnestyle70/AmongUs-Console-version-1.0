#pragma once
#include "Define.h"
#include "Type.h"
#include <vector>
using std::vector; 

class Skeld; 
class Player; 
class GameState; 

struct Mission {
	int iId;
	Pos m_tPos;
	RoomType roomType;
	MissionType eMissionType;
	bool bIsVisible;
	bool bIsCompleted;
	eMissionCategory eCategory; 
};

struct MissionResult
{
	MissionType eType; 
	int iPannel; 
};

class MissionSystem {
	Skeld* m_pSkeld; 
	GameState* m_pGameState;
	vector<Mission> m_vMission; 
	vector<Mission> m_vSabotageMission; 
public:
	MissionSystem(Skeld* pSkeld) : m_pSkeld(pSkeld){}
public:
	void Initialize();
public:
	bool GetNearMission(Pos& From, Pos& OutPos); 
	bool GetRandomMissionPos(Pos& OutPos);
	bool GetSabotageMissionPos(Pos& OutPos, eSabotageType eType);
	vector<Mission> GetMissionInfo() { return m_vMission;}
	Mission& GetMissionById(int iId) { return m_vMission[iId]; }
	Mission* GetMissionByPos(int iRow, int iCol);
	Mission* GetSabotageMissionByPos(int iRow, int iCol);
public:
	void Reset(); 
	MissionResult CompleteMission(Player* pPlayer);
	MissionResult CompleteAIMission(Player* pCrewAI);
	MissionResult CompleteSabotageMission(Player* pPlayer);
	Mission* FindMissionId(int iId);
	bool MiniGame(); 
public:
	void SetGameState(GameState* pGameState) { m_pGameState = pGameState; }
};