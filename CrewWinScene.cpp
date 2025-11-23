#include "CrewWinScene.h"
#include "GameManager.h"
#include "ConsoleBuffer.h"
#include "Windows.h"
#include "conio.h"
#include "pch.h"
#include <string>

void CrewWinScene::HandleInput()
{
}

void CrewWinScene::Update(float DeltaTime)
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

void CrewWinScene::Render()
{
	ClearScreenBuffer();

	int iRow = 10; 
	int iCol = 10; 

	string sLine1 = "미션 달성 완료!! 크루원 승리!!"; 
	string sLine2 = "[R] 다시하기 [Q] 종료하기";

	SetBuffer(iRow, iCol, sLine1); 
	SetBuffer(iRow + 1, iCol, sLine2);
}
