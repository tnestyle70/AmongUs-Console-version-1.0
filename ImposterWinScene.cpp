#include "GameManager.h"
#include "ImposterWinScene.h"
#include "ConsoleBuffer.h"
#include "pch.h"
#include "Windows.h"
#include "conio.h"
#include <string>

void ImposterWinScene::HandleInput()
{
}

void ImposterWinScene::Update(float DeltaTime)
{
	if (_kbhit()) {
		char c = _getch();

		if (c == 'r')
		{
			m_pGmr->RequestSceneChange(SceneType::INGAME);
			return; 
		}
		else if (c == 'q')
		{
			exit(0);
		}
	}
}

void ImposterWinScene::Render()
{
	int iRow = 10;
	int iCol = 10;

	string sLine1 = "크루원 전원 사망!! 임포스터 승리!!";
	string sLine2 = "[R] 다시하기 [Q] 종료하기";

	SetBuffer(iRow, iCol, sLine1);
	SetBuffer(iRow + 1, iCol, sLine2);
}
