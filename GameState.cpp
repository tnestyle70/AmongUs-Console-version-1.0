#define NOMINMAX
#include "GameState.h"
#include "MissionSystem.h"
#include "Player.h"
#include "pch.h"
#include "Skeld.h"
#include "Sabotage.h"
#include <cmath>
#include <limits>
#include "PathFinding.h"

void GameState::Initialize()
{
}

bool GameState::bCanKill()
{
	return true;
}

void GameState::Kill(Player* pImposter, vector<Player*> pvecCrewAI)
{
	Pos PlayerPos = m_pPlayer->GetPos();

	for (Player* pCrew : m_pvecCrewAI) //crewai의 isalive check
	{
		Pos PosCrewAI = pCrew->GetPos();

		if (pCrew->IsAlive())
		{
			if (InRange(PlayerPos.iRow, PlayerPos.iCol, PosCrewAI.iRow, PosCrewAI.iCol))
			{
				pCrew->SetDead();
				m_iCrewAlive--;
				m_vDeadBody.push_back({ pCrew->GetId(), pCrew->GetPos(), false });
				return;
			}
		}
	}
}

void GameState::AIKill(Player* pImposter, vector<Player*> pvecCrewAI)
{
	for (vector<Player*>::iterator it = m_pvecImposterAI.begin(); it != m_pvecImposterAI.end(); ++it)
	{
		Player* pImposterAI = *it;

		Pos PosImposterAI = pImposterAI->GetPos();

		for (Player* pCrew : m_pvecCrewAI) 
		{
			Pos CrewAIPos = pCrew->GetPos();

			if (pCrew->IsAlive())
			{
				if (InRange(PosImposterAI.iRow, PosImposterAI.iCol, CrewAIPos.iRow, CrewAIPos.iCol))
				{
					pCrew->SetDead();
					m_iCrewAlive--;
					m_vDeadBody.push_back({ pCrew->GetId(), pCrew->GetPos(), false });
					cout << "남은 크루원 수" << m_iCrewAlive << endl;
					return;
				}
			}
		}
	}
}

bool GameState::PlayerCanReport()
{
	Pos PlayerPos = m_pPlayer->GetPos();

	if (m_vDeadBody.empty()) //시체가 없을 경우
	{
		return false; 
	}

	for (DeadBody Dead : m_vDeadBody)
	{
		if (InRange(PlayerPos.iRow, PlayerPos.iCol, Dead.Pos.iRow, Dead.Pos.iCol))
		{
			return true;
		}
	}
	return false;
}

bool GameState::AICanReport(Player* pCrewAI)
{
	Pos CrewPos = pCrewAI->GetPos(); 

	if (m_vDeadBody.empty()) //시체가 없을 경우
	{
		return false; 
	}

	for (DeadBody Dead : m_vDeadBody)
	{
		if (InRange(CrewPos.iRow, CrewPos.iCol, Dead.Pos.iRow, Dead.Pos.iCol))
		{
			return true; 
		}
	}
	return false;
}

bool GameState::CheckSabotageResolve()
{
	if (!m_pSabotage->IsActive()) return true; //활성화되어 있지 않으면 true
	//현재 활성화되어있는 사보타지의 남은 시간이 0보다 작고 fixcount가 맞지 않으면 return false
	if (m_pSabotage->GetFixCount() != m_pSabotage->GetCurrentFixCount()
		&& m_pSabotage->GetRemainTime() <= 0)
	{
		return false;
	}
	return true; 
}

Player* GameState::GetPlayerById(int iId)
{
	for (vector<Player*>::iterator it = m_pvecAllPlayers.begin(); it != m_pvecAllPlayers.end(); ++it)
	{
		Player* pPlayer = *it;

		if (pPlayer->GetId() == iId)
		{
			return pPlayer;
		}
	}
	return nullptr;
}

bool GameState::InRange(int iImposterRow, int iImposterCol, int iCrewRow, int iCrewCol)
{
	if ((iImposterRow >= iCrewRow - 3 && iImposterRow <= iCrewRow + 3) && (iImposterCol >= iCrewCol - 3 && iImposterCol <= iCrewCol + 3))
	{
		return true; 
	}
	else
	{
		return false;
	}
	return false; 
}

void GameState::GameReset()
{
	m_pMissionSystem->Reset(); 
	m_iCrewAlive = 6; 
	m_iImposterAlive = 2; 
	m_iMissionCount = 0; 
	m_vDeadBody.clear();
}

void GameState::RoundReSet()
{
	m_vDeadBody.clear();
	//라운드 리셋 함수를 호출하면 이전 라운드에서 죽은 플레이어와 해당 라운드에서 방출된 플레이어를 다음 라운드에서 삭제 시킨다.
	for (vector<Player*>::iterator it = m_pvecAllPlayers.begin(); it != m_pvecAllPlayers.end(); ++it)
	{
		Player* pPlayer = *it; 

		if (!pPlayer->IsAlive())
		{
			//죽은 플레이어들이 roletype ghost로 변경 
			pPlayer->ChangePlayerControlType(ControlType::GHOST);
			//위치 -1, -1로 변경
			pPlayer->SetPos(-1, -1); 
		}
	}
}

GameResult GameState::CheckGameResult()
{
	if(m_iMissionCount == m_iTotalMission ||
		m_iImposterAlive == 0)
	return GameResult::CREW_WIN;

	if (m_iCrewAlive == m_iImposterAlive)
	{
		return GameResult::IMPOSTER_WIN;
	}
	return GameResult::NONE;
}

bool GameState::GetNearCrew(Player* pImposterAI, Pos& OutNextPath)
{
	//임포스터 시작 위치
	Pos Start = pImposterAI->GetPos();

	bool bFoundAny = false; //가까운 크루원을 찾지 못했을 경우 
	int iBestDist = INT_MAX; //가장 짧은 거리 
	Pos PosBestFound = Start; //가장 짧은 위치에 있는 크루원의 위치 

	for (vector<Player*>::iterator it = m_pvecCrewAI.begin(); it != m_pvecCrewAI.end(); ++it)
	{
		Player* pCrewAI = *it;

		if (!pCrewAI) continue; 
		
		if (!pCrewAI->IsAlive()) continue;

		if (pCrewAI->GetControlType() == ControlType::GHOST) continue;
		
		Pos Target = pCrewAI->GetPos(); 

		vector<Pos> vecPathToCrew;

		if (!PathFindingBFS(m_pSkeld, Start, Target, vecPathToCrew)) continue; //길이 막혀있는 경우 

		if (vecPathToCrew.size() < 2) continue; //사이즈가 1일 경우 해당 위치 도착 의미함 
		
		int iDist = static_cast<int>(vecPathToCrew.size()); //이동해야 하는 경로의 사이즈를 반환 

		if (iDist < iBestDist) //BFS를 통해 구한 이동 거리가 이전 bestdist보다 작을 경우 변경 
		{
			iBestDist = iDist; 
			PosBestFound = vecPathToCrew[1]; //0은 시작 위치이고 1은 다음에 갈 칸이므로 tBestFound 다음에 이동할 가장 좋은 위치로 대입 시킨다
			bFoundAny = true; 
		}
	}
	if (!bFoundAny) //가장 가까운 크루원을 찾지 못했을 경우 
	{
		return false; 
	}

	OutNextPath = PosBestFound;

	return true; 
}