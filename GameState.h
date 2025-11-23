#pragma once
#include "Type.h"
#include "Define.h"
#include <vector>
using std::vector; 
//게임의 모든 상태들을 저장한다. 미션 게이지, 승리 조건, 임포스터의 수 
//현재 게임 단계 - MainMenu, Lobby, Skeld, Meeting, Ejection,  / 승리 조건 - 임포스터 >= 크루원, 미션 게이지 max 임포스터 all ejected
//사보타지 쿨타임과 조건의 설계 
//미션 게이지를 설정하고 InGameScene에서 보여질 미션의 Gauge를 세팅한다.
//deadbody 구조체를 설정하고 id, pos, breported 여부를 판단해서 보여줄지 말지를 결정한다.
struct DeadBody
{
	int iId;
	Pos Pos; 
	bool bReported; 
};

class Skeld;
class MissionSystem; 
class Player;
class Sabotage; 

class GameState { //게임의 승패, 킬, 리포트 가능 여부 판단 / player, crewai, imposterai 소유
	MissionSystem* m_pMissionSystem;; 
	Sabotage* m_pSabotage;
	Player* m_pPlayer; 
	vector<Player*> m_pvecCrewAI;
	vector<Player*> m_pvecImposterAI;
	vector<Player*> m_pvecAllPlayers; 
	Skeld* m_pSkeld; 
	vector<DeadBody> m_vDeadBody; 
	int m_iCrewAlive;
	int m_iImposterAlive;
	int m_iMissionCount; 
	int m_iTotalMission; 
public:
	GameState(MissionSystem* pMissionSystem, Skeld* pSkeld, Sabotage* pSabotage)
	: m_pMissionSystem(pMissionSystem),m_pSkeld(pSkeld), m_pSabotage(pSabotage), m_iCrewAlive(6), m_iImposterAlive(2), m_iMissionCount(0), m_iTotalMission(6) { };
public:
	void Initialize(); 
public:
	bool bCanKill();
	void Kill(Player* pImposter, vector<Player*> pvecCrewAI); 
	void AIKill(Player* pImposter, vector<Player*> pvecCrewAI);
	bool InRange(int iImposterRow, int iImposterCol, int iCrewRow, int iCrewCol);
	bool GetNearCrew(Player* pImposterAI, Pos& OutNextPath);
public:
	bool PlayerCanReport();
	bool AICanReport(Player* pCrewAI);
public:
	bool CheckSabotageResolve();
public:
	Player* GetPlayer() { return m_pPlayer; }
	vector<Player*> GetCrewAI() {return m_pvecCrewAI;}
	vector<Player*> GetImposterAI() { return m_pvecImposterAI; }
	vector<Player*> GetAllPlayers() { return m_pvecAllPlayers; }
	Player* GetPlayerById(int iId);
	vector<DeadBody> GetDeadBody() { return m_vDeadBody; }
public:
	void GameReset();
	void RoundReSet();
	GameResult CheckGameResult();
public:
	void IncreaseMissionCount() { m_iMissionCount++; }
	int GetGague() { return m_iMissionCount; };
	int GetMaxGague() { return m_iTotalMission; };
public:
	void SetPlayer(Player* pPlayer) { m_pPlayer = pPlayer; };
	void SetCrewAI(vector<Player*>& pvecCrewAI) { m_pvecCrewAI = pvecCrewAI; };
	void SetImposterAI(vector<Player*>& pvecImposterAI) {m_pvecImposterAI = pvecImposterAI;};
	void SetAllPlayers(vector<Player*>& pvecAllPlayers) { m_pvecAllPlayers = pvecAllPlayers; }
};