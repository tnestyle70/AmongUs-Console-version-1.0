#include "ConsoleBuffer.h"
#include "pch.h"
#include <cstdio>

char g_Screen[SCREEN_ROW][SCREEN_COL];

void InitConsole()
{
    // 커서 숨기기
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 1;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cci);
}

void ClearScreenBuffer()
{
    for (int r = 0; r < SCREEN_ROW; ++r) {
        for (int c = 0; c < SCREEN_COL; ++c) {
            g_Screen[r][c] = ' ';
        }
    }
}

void SetBuffer(int iRow, int iCol, char ch)
{
    if (iRow < 0 || iRow >= SCREEN_ROW) return;
    if (iCol < 0 || iCol >= SCREEN_COL) return;
    g_Screen[iRow][iCol] = ch;
}

void SetBuffer(int iRow, int iCol, string sString) 
{
    for (size_t i = 0; i < sString.size(); ++i) {
        char cCh = sString[i];

        if (iRow < 0 || iRow >= SCREEN_ROW || iCol < 0 || iCol >= SCREEN_COL) {
            // 범위 밖 접근 → 바로 잡아내기
            __debugbreak(); // 디버그 모드에서 여기서 멈춤
        }

        g_Screen[iRow][iCol + i] = cCh;
    }
}


void FlipScreenBuffer()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    // (0, 0)으로 커서 이동
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(hOut, pos);

    for (int r = 0; r < SCREEN_ROW; ++r) {
        // 한 줄 전체를 한 번에 출력 (널문자 필요 없음)
        std::fwrite(g_Screen[r], 1, SCREEN_COL, stdout);
        std::fputc('\n', stdout);
    }
    std::fflush(stdout);  // 출력 버퍼 비우기 (선택)
}
