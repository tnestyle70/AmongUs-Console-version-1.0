#pragma once

#include "IScene.h"

class GameManager; 

class ImposterWinScene : public IScene {
	GameManager* m_pGmr; 
public:
	ImposterWinScene(GameManager* pGmr) : m_pGmr(pGmr) {}
public:
	void HandleInput();
	void Update(float DeltaTime);
	void Render(); 
};