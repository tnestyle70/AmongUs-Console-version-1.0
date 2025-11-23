#define NOMINMAX
#include "MissionSystem.h"
#include "Skeld.h"
#include "GameState.h"
#include "Player.h"
#include "pch.h"
#include <cmath>
#include <limits>

void MissionSystem::Initialize()
{
	//미션을 ID, 좌표, roomtype - 추후 AI들이 미션을 수행할 수 잇는 좌표 마련, MissionType, VIsible, Completed 값에 따라서 나눈다
	m_vMission.push_back({ 1, { 4, 38 }, RoomType::CAFETERIA, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });
	
	m_vMission.push_back({ 2, { 6, 39 }, RoomType::SHIELDS, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });
	
	m_vMission.push_back({ 3, { 3, 5 }, RoomType::UPPERENGINE, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });

	m_vMission.push_back({ 4, { 25, 5 }, RoomType::LOWERENGINE, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });

	m_vMission.push_back({ 5, { 6, 7 }, RoomType::UPPERENGINE, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });

	m_vMission.push_back({ 6, { 25, 50 }, RoomType::LOWERENGINE, MissionType::GENERIC, false, false, eMissionCategory::NORMAL });

	m_vSabotageMission.push_back({ 7, { 24, 45 }, RoomType::ELETRIC_ROOM, MissionType::SABOTAGE_LIGHT, false, false, eMissionCategory::SABOTAGE });

	m_vSabotageMission.push_back({ 8, { 5, 50 }, RoomType::UPPERENGINE, MissionType::SABOTAGE_REACTOR_UP, false, false, eMissionCategory::SABOTAGE });

	m_vSabotageMission.push_back({ 9, { 5, 5 }, RoomType::LOWERENGINE, MissionType::SABOTAGE_REACTOR_DOWN, false, false, eMissionCategory::SABOTAGE });

	m_vSabotageMission.push_back({ 10, { 5, 56 }, RoomType::ADMIN, MissionType::SABOTAGE_O2, false, false, eMissionCategory::SABOTAGE });
	
	for (auto& m : m_vMission) {
		m_pSkeld->SetTileType(m.m_tPos.iRow, m.m_tPos.iCol, TileType::MISSION);
	}
	for (auto& m : m_vSabotageMission) {
		m_pSkeld->SetTileType(m.m_tPos.iRow, m.m_tPos.iCol, TileType::MISSION);
	}
}

bool MissionSystem::GetNearMission(Pos& From, Pos& OutPos)
{
	int iBestDist = INT_MAX;
	bool bFound = false; 
	for (Mission& mission : m_vMission)
	{
		if (mission.bIsCompleted)
		{
			continue; 
		}
		int iDr = mission.m_tPos.iRow - From.iRow;
		int iDc = mission.m_tPos.iCol - From.iCol;
		int iDist = abs(iDr) + abs(iDc); //맨해튼 거리

		if (iDist < iBestDist)
		{
			iBestDist = iDist;
			OutPos.iRow = mission.m_tPos.iRow;
			OutPos.iCol = mission.m_tPos.iCol;
			bFound = true; 
		}
	}
	return bFound; 
}

bool MissionSystem::GetRandomMissionPos(Pos& OutPos)
{
	vector<Pos> vecNotCompletedMissionPos;

	vecNotCompletedMissionPos.reserve(m_vMission.size());

	for (const Mission& mission : m_vMission)
	{
		if (!mission.bIsCompleted && mission.eCategory != eMissionCategory::SABOTAGE)
		{
			//완료되지 않았고 Mission Category가 Sabotage인 미션 넣기 
			vecNotCompletedMissionPos.push_back(mission.m_tPos);
		}
	}
	if (vecNotCompletedMissionPos.empty()) //모든 미션이 다 완료되었을 경우 return false; 
	{
		return false; 
	}
	//완료되지 않은 미션들 중에서 랜덤한 인덱스를 뽑아서 할당 
	int iRand = rand() % vecNotCompletedMissionPos.size();

	OutPos = vecNotCompletedMissionPos[iRand];

	return true;
}

bool MissionSystem::GetSabotageMissionPos(Pos& OutPos, eSabotageType eType)
{
	vector<Mission*> vecSabotageMission;
	//순서대로 나온다고 하면 항상 upper engine이 먼저 나오게 되는 거 아닌가? 
	for (auto tMission : m_vSabotageMission) 
	{
		switch (eType)
		{
		case eSabotageType::LIGHT:
		{
			if (tMission.eMissionType == MissionType::SABOTAGE_LIGHT)
			{
				vecSabotageMission.push_back(&tMission);
				break;
			}
			else continue;
			break; 
		}
		case eSabotageType::REACTOR:
		{ 
			//항상 Upper engine이 먼저 할당되는 문제 해결
			if (tMission.eMissionType == MissionType::SABOTAGE_REACTOR_DOWN
				|| tMission.eMissionType == MissionType::SABOTAGE_REACTOR_UP)
			{
				vecSabotageMission.push_back(&tMission);
				if (vecSabotageMission.size() == 2)
				{
					break;
				}
				else continue; 
			}
			else continue;
			break;
		}
		case eSabotageType::O2:
		{
			if (tMission.eMissionType == MissionType::SABOTAGE_O2)
			{
				vecSabotageMission.push_back(&tMission);
				break;
			}
			else continue;
			break;
		}
		default:
			break;
		}
		break; 
	}
	//비어있을 경우 
	if (vecSabotageMission.empty()) return false; 

	Mission* pTarget = nullptr;
	//size() = 1 산소, 전기실
	if (vecSabotageMission.size() == 1)
	{
		pTarget = vecSabotageMission[0]; 
	}
	//size() = 2 원자로
	if (vecSabotageMission.size() == 2)
	{
		int iRand = rand() % 2;
		pTarget = vecSabotageMission[iRand];
	}
	OutPos = pTarget->m_tPos; 
	return true; 
}

void MissionSystem::Reset()
{
	for (auto& p : m_vMission) {
		p.bIsCompleted = false;
	}
}

MissionResult MissionSystem::CompleteMission(Player* pPlayer)
{
	//미니게임 추가 
	Mission* pMission = GetMissionByPos(pPlayer->GetPos().iRow, pPlayer->GetPos().iCol);

	MissionResult tResult = {MissionType::NONE, -1};

	if (pMission == nullptr) {
		return tResult;
	}
	//이미 완료되었으면 넘어가기
	if (pMission->bIsCompleted)
	{
		return tResult;
	}
	//해당 미션이 완료되지 않았을 경우
	MissionType eType = pMission->eMissionType; 

	//일반 미션 
	tResult.eType = MissionType::GENERIC; 
	tResult.iPannel = 3; 
	pMission->bIsCompleted = true; 
	return tResult;
}

MissionResult MissionSystem::CompleteAIMission(Player* pCrewAI)
{
	//크루원 미션 완료까지 Offset 추가
	Mission* pMission = GetMissionByPos(pCrewAI->GetPos().iRow, pCrewAI->GetPos().iCol);

	MissionResult tResult = { MissionType::NONE, -1 };

	if (pMission == nullptr) {
		return tResult;
	}
	//이미 완료되었으면 넘어가기
	if (pMission->bIsCompleted)
	{
		return tResult;
	}
	//해당 미션이 완료되지 않았을 경우
	MissionType eType = pMission->eMissionType;

	//일반 미션 
	tResult.eType = MissionType::GENERIC;
	tResult.iPannel = 3;
	pMission->bIsCompleted = true;
	return tResult;
}

MissionResult MissionSystem::CompleteSabotageMission(Player* pPlayer)
{
	Mission* pMission = GetSabotageMissionByPos(pPlayer->GetPos().iRow, pPlayer->GetPos().iCol);

	MissionResult tResult = { MissionType::NONE, -1 };

	if (pMission == nullptr) {
		return tResult;
	}
	//이미 완료되었으면 넘어가기
	if (pMission->bIsCompleted)
	{
		return tResult;
	}
	//해당 미션이 완료되지 않았을 경우
	MissionType eType = pMission->eMissionType;

	//전기
	if (eType == MissionType::SABOTAGE_LIGHT)
	{
		tResult.eType = MissionType::SABOTAGE_LIGHT;
		tResult.iPannel = 0;
		pMission->bIsCompleted = true;
		return tResult;
	}
	//원자로 UP
	else if (eType == MissionType::SABOTAGE_REACTOR_UP)
	{
		tResult.eType = MissionType::SABOTAGE_REACTOR_UP;
		tResult.iPannel = 2;
		pMission->bIsCompleted = true;
		return tResult;
	}
	//원자로 DOWN
	else if (eType == MissionType::SABOTAGE_REACTOR_DOWN)
	{
		tResult.eType = MissionType::SABOTAGE_REACTOR_DOWN;
		tResult.iPannel = 1;
		pMission->bIsCompleted = true;
		return tResult;
	}
	//산소 
	else if (eType == MissionType::SABOTAGE_O2)
	{
		tResult.eType = MissionType::SABOTAGE_O2;
		tResult.iPannel = 0;
		pMission->bIsCompleted = true;
		return tResult;
	}

	return MissionResult();
}

Mission* MissionSystem::GetMissionByPos(int iRow, int iCol)
{
	for (vector<Mission>::iterator it = m_vMission.begin(); it != m_vMission.end(); ++it)
	{
		Mission mission = *it;

		if (mission.m_tPos.iRow == iRow && mission.m_tPos.iCol == iCol)
		{
			return &mission;
		}
	}
}

Mission* MissionSystem::GetSabotageMissionByPos(int iRow, int iCol)
{
	for (vector<Mission>::iterator it = m_vSabotageMission.begin(); it != m_vSabotageMission.end(); ++it)
	{
		Mission mission = *it;

		if (mission.m_tPos.iRow == iRow && mission.m_tPos.iCol == iCol)
		{
			return &mission;
		}
	}
}

Mission* MissionSystem::FindMissionId(int iId)
{
	//입력 받은 iId와 Mission vector 안에 존재하는 Id와 비교해서 일치하는 Id를 참조로 return한다. 왜 포인터로 return을 할까? 
	for (auto& m : m_vMission) {
		if (m.iId == iId) {
			return &m;
		}
		else continue;
	}
	//해당 Id의 미션을 찾지 못했을 경우 nullptr 반환
	return nullptr; 
}

bool MissionSystem::MiniGame()
{
	int iInput(0); 
	cin >> iInput; 
	while (true)
	{
		if (iInput == 1) {
			return true;
		}
		else
		{
			return false; 
		}
	}
}
