#include "Emergency.h"
#include "Skeld.h"
#include "GameManager.h"
#include "ConsoleBuffer.h"
#include "Windows.h"
#include "Player.h"
#include "GameState.h"
#include "conio.h"
#include "pch.h"

void Emergency::HandleInput(char cCh, float DeltaTime)
{
	Update(cCh, DeltaTime); 
}

void Emergency::Initialize()
{
	m_pSkeld->SetTileType(m_tPos.iRow, m_tPos.iCol, TileType::EMERGENCY); 
}

void Emergency::Update(char c, float DeltaTime)
{
	if (c == '0') //스킵, 인게임 씬으로 전환
	{
		m_bIsFinished = true;
		return;
	}
	else if (c >= '1' && c <= '9') //c가 플레이어를 투표했을 경우
	{
		int iId = c - '0'; //char에서 0을 뺀 값을 대입 
		Vote(iId); 
	}
}

void Emergency::Render()
{
	ClearScreenBuffer();

	int iRow = 10;
	int iCol = 10;

	string sLine1 = "긴급회의모드";
	string sLine2 = "[1~9] 투표 [0] 스킵";

	SetBuffer(iRow, iCol, sLine1);
	SetBuffer(iRow + 1, iCol, sLine2);
}

void Emergency::Vote(int iId) //투표를 한 크루원, 임포스터를 방출하고, 스킵을 눌렀을 경우 해당 내용을 저장한 인게임 씬으로 돌아가게 된다.
{
	int iRow = 14;
	int iCol = 10;

	Player* pVotedPlayer = m_pGameState->GetPlayerById(iId); 

	string sImposterEjected = to_string(pVotedPlayer->GetId()) + "번 플레이어 방출되었습니다." + "플레이어는 임포스터였습니다.";
	string sCrewEjected = to_string(pVotedPlayer->GetId()) + "번 플레이어 방출되었습니다." + "플레이어는 크루원이었습니다.";
	string sWorngSelect = "이미 죽은 플레이어입니다."; 

	if (pVotedPlayer->IsAlive()) //살아있다면 방출
	{
		pVotedPlayer->SetDead();
		pVotedPlayer->SetPos(-1, -1); //위치 -1, -1로 변경 

		if (pVotedPlayer->GetRoleType() == RoleType::CREW) //크루원 방출
		{
			SetBuffer(iRow + 1, iCol, sCrewEjected);
			m_bIsFinished = true;
			return;
		}
		else if (pVotedPlayer->GetRoleType() == RoleType::IMPOSTER) //임포스터 방출
		{
			SetBuffer(iRow + 1, iCol, sImposterEjected);
			m_bIsFinished = true;
			return;
		}
	}
	else
	{
		SetBuffer(iRow + 1, iCol, sWorngSelect); //이미 죽었다면 문구 내보내기
		return;
	}
}
