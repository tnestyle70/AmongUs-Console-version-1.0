/*
#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW

#endif
*/
#include "GameManager.h"
#include "Windows.h"
#include <crtdbg.h>
#include <cstdlib>
#include <ctime>
	

int main() {
/*
#ifdef _DEBUG
	// 프로그램 끝날 때 자동으로 메모리 누수 출력
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
*/
	srand(static_cast<unsigned int>(time(0)));
	
	GameManager game;

	game.Initialize();
	game.Update();
	game.Release(); 
	
	return 0;
}

