#pragma once
#include <Windows.h>
#include <string>
using std::string;

//미션 게이지를 보여줄 HUD 부분 offset 
const int HUDRow = 1; 

// Skeld 크기와 동일하게 맞춘다.
const int SCREEN_ROW = 28 + HUDRow;
const int SCREEN_COL = 60;

// 전역 화면 버퍼
extern char g_Screen[SCREEN_ROW][SCREEN_COL];

// 초기화/렌더용 함수
void InitConsole();          // 시작 시 1번만 호출 (커서 숨기기 등)
void ClearScreenBuffer();    // 매 프레임 버퍼 비우기
void SetBuffer(int iRow, int iCol, char ch); 
void SetBuffer(int iRow, int iCol, string str);
void FlipScreenBuffer();