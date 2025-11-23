#include "CCTV.h"
#include "Skeld.h"
#include "GameState.h"
#include "Player.h"
#include "Type.h"
#include "conio.h"
#include "Windows.h"
#include "pch.h"

void CCTV::Initialize() //CCTVInfo 타입의 객체를 생성한 다음에 생성한 객체를 vector에 push_back을 해준다. 
{
	CCTVInfo cam1; 

	cam1.iID = 0; 
	cam1.iBottomRow = 20; 
	cam1.iTopRow = 10; 
	cam1.iLeftCol = 3; 
	cam1.iRIghtCol = 15; 

	m_vCCTV.push_back(cam1);  //CCTV Info 구조체로 생성한 객체를 초기화한 이후 m_vCCTV에 밀어넣어줌. 

	CCTVInfo cam2;

	cam2.iID = 0;
	cam2.iBottomRow = 21;
	cam2.iTopRow = 11;
	cam2.iLeftCol = 4;
	cam2.iRIghtCol = 16;

	m_vCCTV.push_back(cam2);

	CCTVInfo cam3;

	cam3.iID = 0;
	cam3.iBottomRow = 22;
	cam3.iTopRow = 12;
	cam3.iLeftCol = 5;
	cam3.iRIghtCol = 17;

	m_vCCTV.push_back(cam3);

	m_pSkeld->SetTileType(6, 30, TileType::CCTV);
}

void CCTV::Update()
{
}

void CCTV::Render(int iCurrentCam) //스테이지의 일부분을 가지고 와서 화면에 보여준다. 
{
	//1. 상단에 도움말
	SetBuffer(0, 2, "[CCTV] CAM" + to_string(iCurrentCam + 1)); 
	SetBuffer(1, 2, "[A, D] 카메라 전환 [Q] 나가기");

	//1-1 해당 캠 받아오기
	CCTVInfo cam = m_vCCTV[iCurrentCam];

	//2.CCTV의 높낮이 설정 
	int iViewH = cam.iBottomRow - cam.iTopRow; 
	int iViewW = cam.iRIghtCol - cam.iLeftCol;

	//CCTV 화면 시작 위치 설정
	int iBaseR = 10; 
	int iBaseC = 9; 

	//CCTV 화면 설정
	for (int r = 0; r < iViewH; ++r) {
		for (int c = 0; c < iViewW; ++c) {
			int iMapR = cam.iTopRow + r; 
			int iMapC = cam.iLeftCol + c;
			//타일 타입 가져와서 화면에 표시
			TileType eTile = m_pSkeld->GetTileType(iMapR, iMapC); 
			char cCh = ' '; 

			switch (eTile)
			{
			case TileType::FLOOR:
				cCh = '.';
				break;
			case TileType::WALL:
				cCh = '#';
				break;
			case TileType::MISSION:
				cCh = 'M';
				break;
			case TileType::EMERGENCY:
				cCh = 'E';
				break;
			}

			g_Screen[iBaseR + r][iBaseC + c] = cCh;
		}
	}
	//크루원 임포스터 플레이어 위치 표시 
	for (int r = 0; r < iViewH; ++r) {
		for (int c = 0; c < iViewW; ++c) {
			int iMapR = cam.iTopRow + r;
			int iMapC = cam.iLeftCol + c;
			//타일 타입 가져와서 화면에 표시
			vector<Player*> vecAllPlayers = m_pGameState->GetAllPlayers();
			for (vector<Player*>::iterator it = vecAllPlayers.begin(); it != vecAllPlayers.end(); ++it)
			{
				Player* pPlayer = *it; 

				ControlType eType = pPlayer->GetControlType(); 
				char cCh = ' ';
				switch (eType)
				{
				case ControlType::PLAYER:
					cCh = 'P';
					break;
				case ControlType::CREW_AI:
					cCh = 'R';
					break;
				case ControlType::IMPOSTER_AI:
					cCh = 'I';
					break;
				default:
					break;
				}
				g_Screen[iBaseR + r][iBaseC + c] = cCh;
			}
		}
	}
}
