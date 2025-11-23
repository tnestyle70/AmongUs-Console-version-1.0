#include "Admin.h"
#include"Skeld.h"
#include "GameState.h"
#include "Player.h"

void Admin::Initialize()
{
	m_Admin.iStartRow = 1; 
	m_Admin.iStartCol = 65; 
	m_Admin.iWidth = 16; 
	m_Admin.iHeight = 32; 
	
	m_pSkeld->SetTileType(5, 33, TileType::ADMIN); 
}

void Admin::Update()
{
}

void Admin::Render()
{
	DrawFrame(); 
	DrawMiniMap(); 
	DrawEntities();
}

void Admin::DrawFrame()
{
	//상단에 도움말 설정
	SetBuffer(0, 1, "ADMIN");
	SetBuffer(1, 1, "[Q] 나가기");

	int iStartRow = m_Admin.iStartRow; 
	int iStartCol = m_Admin.iStartCol;
	int iHeight = m_Admin.iHeight; 
	int iWidth = m_Admin.iWidth; 

	//화면에 ADMIN 표시
	for (int r = 0; r < iHeight; ++r)
	{
		for (int c = 0; c < iWidth; ++c)
		{
			int iScreenRow = iStartRow + iHeight;
			int iScreenCol = iStartCol + iWidth;

			char cCh = ' ';

			if (r == 0 || c == 0 || r == m_Admin.iHeight - 1 || c == m_Admin.iWidth - 1)
			{
				cCh = '#'; //어드민 화면 겅계 표시
			}
			else cCh = '.';


			g_Screen[m_Admin.iStartRow + r][m_Admin.iStartCol + c] = cCh;
		}
	}
}

void Admin::DrawMiniMap()
{
	//Admin 내부 영역
	int iMiniH = m_Admin.iHeight - 2;
	int iMiniW = m_Admin.iWidth - 2;

	float fScaleRow = (float)MAP_ROWS / iMiniH;
	float fScaleCol = (float)MAP_COLS / iMiniW;

	int iStartRow = m_Admin.iStartRow;
	int iStartCol = m_Admin.iStartCol;
	int iHeight = m_Admin.iHeight;
	int iWidth = m_Admin.iWidth;

	//화면에 ADMIN 표시
	for (int r = 0; r < iMiniH; ++r)
	{
		for (int c = 0; c < iMiniW; ++c)
		{
			int iMapRow = (int)(r * fScaleRow); 
			int iMapCol = (int)(c * fScaleCol); 

			TileType type = m_pSkeld->GetTileType(iMapRow, iMapCol); 

			char cCh = ' ';

			if (type == TileType::WALL)
			{
				cCh = '#';
			}
			else if (type == TileType::FLOOR)
			{
				cCh = '.';
			}
			else if (type == TileType::ADMIN)
			{
				cCh = 'A';
			}
			else if (type == TileType::MISSION)
			{
				cCh = 'M';
			}
			else if (type == TileType::CCTV)
			{
				cCh = 'C';
			}
			//벽에서 한 칸 떨어진 위치부터 시작 
			int iScreenRow = m_Admin.iStartRow + 1 + r; 
			int iScreenCol = m_Admin.iStartCol + 1 + c;

			g_Screen[iScreenRow][iScreenCol] = cCh;
		}
	}
}

void Admin::DrawEntities()
{
	//Admin 내부 영역
	int iMiniH = m_Admin.iHeight - 2;
	int iMiniW = m_Admin.iWidth - 2;

	float fScaleRow = (float)MAP_ROWS / iMiniH;
	float fScaleCol = (float)MAP_COLS / iMiniW;

	int iStartRow = m_Admin.iStartRow;
	int iStartCol = m_Admin.iStartCol;
	int iHeight = m_Admin.iHeight;
	int iWidth = m_Admin.iWidth;

	auto DrawMiniEntities = [&](Player* pPlayer, char symbol)
		{
			Pos Pos = m_pGameState->GetPlayer()->GetPos(); 

			int iMapRow = (int)((float)Pos.iRow * fScaleRow);
			int iMapCol = (int)((float)Pos.iCol * fScaleCol);

			//벽에서 한 칸 떨어진 위치부터 시작 
			int iScreenRow = Pos.iRow + 1 + iMapRow;
			int iScreenCol = Pos.iCol + 1 + iMapCol;

			g_Screen[iScreenRow][iScreenCol] = symbol;
		};
	DrawMiniEntities(m_pGameState->GetPlayer(), 'P');

	vector<Player*> vecCrewAI = m_pGameState->GetCrewAI();

	for (vector<Player*>::iterator it = vecCrewAI.begin(); it != vecCrewAI.end(); ++it)
	{
		Player* pCrewAI = *it; 
		DrawMiniEntities(pCrewAI, 'R');
	}

	vector<Player*> vecImposterAI = m_pGameState->GetImposterAI();

	for (vector<Player*>::iterator it = vecImposterAI.begin(); it != vecImposterAI.end(); ++it)
	{
		Player* pImposterAI = *it;
		DrawMiniEntities(pImposterAI, 'R');
	}
}