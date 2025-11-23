#include "Player.h"
#include "Skeld.h"
#include "PathFinding.h"
#include "pch.h"
#include "MissionSystem.h"
#include "GameState.h"
#include "Sabotage.h"

void Player::Initialize()
{
}

void Player::UpdatePlayer(DirectionType dir)
{
	//방향에 따른 delta 계산
	int idRow = 0; 
	int idCol = 0;

	switch (dir)
	{
	case DirectionType::UP:
		idRow = -1;
		break;
	case DirectionType::DOWN:
		idRow = 1;
		break;
	case DirectionType::LEFT:
		idCol = -1;
		break;
	case DirectionType::RIGHT:
		idCol = 1;
		break;
	case DirectionType::NONE:
		break;
	default:
		break;
	}

	//다음 위치 계산
	int iNextRow = m_tPos.iRow + idRow; 
	int iNextCol = m_tPos.iCol + idCol;

	TileType type = m_pSkeld->GetTileType(iNextRow, iNextCol);

	if (type == TileType::WALL)
	{
		return;
	}
	else if (type == TileType::FLOOR || type == TileType::MISSION || type == TileType::EMERGENCY || type == TileType::CCTV || type == TileType::ADMIN) {
		//플레이어 이동
		m_tPos.iRow += idRow;
		m_tPos.iCol += idCol;
		return;
	}
}

PlayerAction Player::UpdateCrewInput(char c, float Deltatime)
{
	int iRow = m_tPos.iRow;
	int iCol = m_tPos.iCol;
	//플레이어 이동
	if (c == 'w' || c == 's' || c == 'a' || c == 'd') {
		DirectionType dir = DirectionType::NONE;
		switch (c) {
		case 'w': dir = DirectionType::UP; break;
		case 's': dir = DirectionType::DOWN; break;
		case 'a': dir = DirectionType::LEFT; break;
		case 'd': dir = DirectionType::RIGHT; break;
		default:
			break;
		}
		if (dir != DirectionType::NONE) {
			UpdatePlayer(dir);
		}
	}
	//긴급회의, 미션 수행
	else if (c == 'f') {
		if (m_pSkeld->GetTileType(iRow, iCol) == TileType::EMERGENCY) {
			return PlayerAction::EMERGENCY;
		}
		else if (m_pSkeld->GetTileType(iRow, iCol) == TileType::MISSION) {
			return PlayerAction::MISSION;
		}
	}
	//CCTV, ADMIN 
	else if (c == 'e')
	{
		if (m_pSkeld->GetTileType(iRow, iCol) == TileType::CCTV)
		{
			return PlayerAction::OPENCCTV;
		}
		else if (m_pSkeld->GetTileType(iRow, iCol) == TileType::ADMIN)
		{
			return PlayerAction::OPENADMIN;
		}
	}
	//시체 리포트
	else if (c == 'r')
	{
		if (m_pGameState->PlayerCanReport())
		{
			return PlayerAction::REPORT; 
		}
	}
	return PlayerAction::NONE;
}

PlayerAction Player::UpdateImposterInput(char c, float Deltatime)
{
	int iRow = m_tPos.iRow;
	int iCol = m_tPos.iCol;
	//플레이어 이동
	if (c == 'w' || c == 's' || c == 'a' || c == 'd') {
		DirectionType dir = DirectionType::NONE;
		switch (c) {
		case 'w': dir = DirectionType::UP; break;
		case 's': dir = DirectionType::DOWN; break;
		case 'a': dir = DirectionType::LEFT; break;
		case 'd': dir = DirectionType::RIGHT; break;
		default:
			break;
		}
		if (dir != DirectionType::NONE) {
			UpdatePlayer(dir);
		}
	}
	//긴급회의, 미션 수행
	else if (c == 'f') {

		if (m_pSkeld->GetTileType(iRow, iCol) == TileType::EMERGENCY) {
			return PlayerAction::EMERGENCY;
		}
		else if (m_pSkeld->GetTileType(iRow, iCol) == TileType::MISSION) {
			return PlayerAction::MISSION;
		}
	}
	//CCTV, ADMIN 
	else if (c == 'e')
	{
		if (m_pSkeld->GetTileType(iRow, iCol) == TileType::CCTV)
		{
			return PlayerAction::OPENCCTV;
		}
		else if (m_pSkeld->GetTileType(iRow, iCol) == TileType::ADMIN)
		{
			return PlayerAction::OPENADMIN;
		}
	}
	//시체 리포트
	else if (c == 'r')
	{
		if (m_pGameState->PlayerCanReport())
		{
			return PlayerAction::REPORT;
		}
	}
	//킬
	else if (c == 't')
	{
		if (m_pGameState->bCanKill()) //bCanKill 크루원이 킬 사정거리 내부에 있고 죽지 않은 것을 확인했을 때
		{
			return PlayerAction::KILL; 
		}
	}
	//사보타지 
	else if (c == 'q')
	{
		return PlayerAction::SABOTAGE;
	}
	return PlayerAction::NONE;
}

bool Player::DecideCrewPos()
{
	//사보타지가 활성화되어있을 경우, 이미 사보타지 미션으로 가고 있을 경우 return true, 사보타지 미션으로 가고 있지 않을 경우 랜덤 미션 할당 
	if (m_pSabotage->IsActive())
	{
		if (m_eAIState == eAIState::MOVING_TO_SABOTAGE_MISSION)
		{
			return true; 
		}
		//사보타지 미션 할당이 되어있지 않은 경우 사보타지 미션 할당
		if (!m_pMissionSystem->GetSabotageMissionPos(m_tPosTarget, m_pSabotage->GetCurrentSabotageType()))
		{
			return false;
		}
		m_eAIState = eAIState::MOVING_TO_SABOTAGE_MISSION;
		return true;
	}
	
	//사보타지가 끝난 이후 사보타지 미션으로 가고 있다면 랜덤 미션 할당  
	if (!m_pSabotage->IsActive() && m_eAIState == eAIState::MOVING_TO_SABOTAGE_MISSION)
	{
		if (!m_pMissionSystem->GetRandomMissionPos(m_tPosTarget))
		{
			return false;
		}
	}
	//미션 이동 중이거나 미션 수행 중이면 새로운 미션 할당 X
	if (m_eAIState == eAIState::MOVING_TO_MISSION)
	{
		//기존 위치 그대로 사용, m_tPosTarget 변경 X
		return true; 
	}
	if (m_eAIState == eAIState::DEAD)
	{
		return false; 
	}
	//사보타지 활성화되어있지 않으면 랜덤 미션 할당 
	else
	{
		if (!m_pMissionSystem->GetRandomMissionPos(m_tPosTarget))
		{
			return false;
		}
	}
	m_eAIState = eAIState::MOVING_TO_MISSION;
	return true; 
}

CrewAIAction Player::UpdateCrewAI(Player* pCrewAI, float fDeltaTime)
{
	//미션을 찾지 못했을 경우  
	if (!DecideCrewPos())
	{
		m_eAIState = eAIState::IDLE; 
		return CrewAIAction::NONE;
	}
	//IDLE, MOVING TO MISSION인 경우
	//앞으로 이동
	MoveForward(pCrewAI); 

	pCrewAI->SetPos(m_tPos.iRow, m_tPos.iCol);

	//이동한 위치가 미션의 위치와 동일할 경우 
	if (m_tPos.iRow == m_tPosTarget.iRow && 
		m_tPos.iCol == m_tPosTarget.iCol)
	{
		m_eAIState = eAIState::DOING_MISSION;
		return CrewAIAction::DO_MISSION;
	}
	//-3, 3 주변에 시체가 있을 경우 
	if (m_pGameState->AICanReport(pCrewAI))
	{
		return CrewAIAction::REPORT; 
	}
}

ImposterAIAction Player::UpdateImposterAI(Player* pImposterAI, float fDeltaTime)
{
	if (!m_pGameState->GetNearCrew(pImposterAI, m_tPosTarget))
	{
		return ImposterAIAction::NONE;
	}
	//가장 가까운 크루원의 위치로 이동
	MoveForward(pImposterAI);

	pImposterAI->SetPos(m_tPos.iRow, m_tPos.iCol);
	
	//KillRange 안에 크루원이 존재할 경우 해당 크루원 Kill
	if (m_pGameState->bCanKill())
	{
		return ImposterAIAction::KILL;
	}
	return ImposterAIAction::NONE;
}

void Player::MoveForward(Player* pAI)
{
	//현재 위치
	Pos Start{ pAI->GetPos().iRow, pAI->GetPos().iCol };
 
	//2.BFS로 실제 경로 계산 
	vector<Pos> Path;

	if (!PathFindingBFS(m_pSkeld, Start, m_tPosTarget, Path))
	{
		return;
	}
	//3.목표로 이동
	if (Path.size() >= 2)
	{
		Pos Next = Path[1];
		m_tPos = Next;
		return;
	}
	else if (Path.size() == 1) //미션 위치에 도달했을 경우 
	{
		return;
	}
	else //길을 못 찾았을 경우 
	{
		return;
	}
}

bool Player::CanMove(float dt)
{
	m_fMoveAcc += dt;
	if (m_fMoveAcc < m_fMoveInterval)
	{
		return false; 
	}
	m_fMoveAcc = 0; 
	return true; 
}

void Player::DrawToBuffer() //AI crew - C, Imposter - I 로 위치 표기 업데이트
{
	int r = m_tPos.iRow;
	int c = m_tPos.iCol;

	if (m_eControlType == ControlType::GHOST) //control type이 ghost일 경우 그리지 않는다.
	{
		return; 
	}

	char ch = 'K'; 

	switch (m_eControlType)
	{
	case ControlType::PLAYER:
		ch = 'P'; 
		break;
	case ControlType::CREW_AI:
		if (m_bIsAlive)
		{
			ch = 'R';
			break;
		}
		else ch = 'X'; 
		break;
	case ControlType::IMPOSTER_AI:
		ch = 'I';
		break;
	default:
		break;
	}
	if (r >= 0 && r < SCREEN_ROW && c >= 0 && c < SCREEN_COL) {
		SAFE_PUT_CHAR(r + HUDRow, c, ch);
	}
}