#pragma once
#include "Type.h"

class Skeld; 
class GameState; 

struct AdminInfo {
	int iStartRow; //Ω√¿€¡¬«•
	int iStartCol;
	int iWidth; //¡¬øÏ≈©±‚
	int iHeight;
};

class Admin {
	Skeld* m_pSkeld; 
	GameState* m_pGameState;
	AdminInfo m_Admin; 
public:
	Admin(Skeld* pSkeld, GameState* pGameState)
		: m_pSkeld(pSkeld), m_pGameState(pGameState){
	}
public:
	void Initialize(); 
	void Update(); 
	void Render(); 
public:
	void DrawFrame();
	void DrawMiniMap(); 
	void DrawEntities(); 
};