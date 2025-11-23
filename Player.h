#pragma once
#include "Type.h"
#include "Define.h"
#include "ConsoleBuffer.h"
#include <vector>
using std::vector;

class Skeld;
class MissionSystem;
class GameState;
class Sabotage;

class Player {
	int m_iCurrentMissionIndex; 
	bool m_bIsAlive;
	int m_iId;
	eAIState m_eAIState; 
	Player* m_pPlayer; 
	Skeld* m_pSkeld;
	Pos m_tPos; 
	Pos m_tPosTarget;
	ControlType m_eControlType;
	RoleType m_eRoleType;
	MissionSystem* m_pMissionSystem; 
	GameState* m_pGameState; 
	Sabotage* m_pSabotage; 
	float m_fMoveInterval = 0.3f; 
	float m_fMoveAcc = 0.0f; 
public:
	Player(int iId, ControlType eControlType, RoleType eRoleType, Skeld* pSkeld, MissionSystem* pMissionSystem,Sabotage* pSabotage, Pos tPos)
		: m_iCurrentMissionIndex(-1), m_iId(iId), m_bIsAlive(true),m_eAIState(eAIState::IDLE), m_eControlType(eControlType), m_eRoleType(eRoleType),
		m_pSkeld(pSkeld), m_pMissionSystem(pMissionSystem), m_pGameState(nullptr),m_pSabotage(pSabotage), m_tPos(tPos) { }
	~Player() {}
public:
	void Initialize(); 
	void Update(DirectionType dir, float DeltaTime);
	void UpdatePlayer(DirectionType dir);
public:
	PlayerAction UpdateCrewInput(char c, float Deltatime); //크루, 임포스터 인풋 분리하기 
	PlayerAction UpdateImposterInput(char c, float Deltatime);
	bool DecideCrewPos();
	CrewAIAction UpdateCrewAI(Player* pCrewAI, float fDeltaTime);
	ImposterAIAction UpdateImposterAI(Player* pImposterAI, float fDeltaTime);
	void MoveForward(Player* pCrewAI);
public:
	bool CanMove(float dt); 
	bool IsAlive() { return m_bIsAlive; }
	void SetDead() { m_bIsAlive = false; }
public:
	Pos GetPos() { return m_tPos; }
	void SetPos(int iRow, int iCol) { m_tPos.iRow = iRow, m_tPos.iCol = iCol; }
	RoleType GetRoleType() { return m_eRoleType; }
	ControlType GetControlType() { return m_eControlType; }
	void ChangePlayerControlType(ControlType type) { m_eControlType = type; }
	int GetId() { return m_iId; }
	void SetCurrentMissionIndex(int iIndex) { m_iCurrentMissionIndex = iIndex; }
public:
	void SetPlayer(Player* pPlayer) { m_pPlayer = pPlayer; }
	void SetPlayerPos(Pos pos) { m_tPos = pos; }
	void SetGameState(GameState* pGameState) { m_pGameState = pGameState; }
	void SetAIStateIdle() { m_eAIState = eAIState::IDLE; }
	void DrawToBuffer();
};