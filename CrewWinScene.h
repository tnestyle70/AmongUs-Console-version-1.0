#pragma once

#include "IScene.h"
#include "Type.h"

class GameManager; 

class CrewWinScene : public IScene {
	GameManager* m_pGmr; 
public:
	CrewWinScene(GameManager* pGmr) : m_pGmr(pGmr) {};
public:
	void HandleInput(); 
	void Update(float DeltaTime);
	void Render(); 
};