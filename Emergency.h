#pragma once
#include "Define.h"

class Skeld; 
class GameManager; 
class GameState; 

class Emergency {
	Skeld* m_pSkeld;
	Pos m_tPos;
	GameManager* m_pGmr;
	GameState* m_pGameState; 
	bool m_bUsed;
	int m_iRemainUsable; 
	bool m_bIsFinished; 
public:
	Emergency(Skeld* pSkeld, GameManager* pGmr) : m_pSkeld(pSkeld),m_pGmr(pGmr), 
		m_tPos({4, 30}), m_bUsed(false), m_iRemainUsable(3), m_bIsFinished(false) {}
public:
	void HandleInput(char cCh, float DeltaTime); 
	void Initialize(); 
	void Update(char c, float DeltaTime); 
	void Render(); 
public:
	void SetGameState(GameState* pGameState) { m_pGameState = pGameState; }
	bool IsFinished() { return m_bIsFinished; }
	void Reset() { m_bIsFinished = false; }
	void Vote(int iId);
};