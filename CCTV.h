#pragma once
#include <vector>
using std::vector;

class Skeld;
class GameState; 

struct CCTVInfo {
	int iID;
	int iTopRow;
	int iBottomRow; 
	int iLeftCol; 
	int iRIghtCol; 
};

class CCTV {	
	Skeld* m_pSkeld; 
	GameState* m_pGameState;
	vector<CCTVInfo> m_vCCTV; 
public: 
	CCTV(Skeld* pSkeld, GameState* pGameState) : m_pSkeld(pSkeld), m_pGameState(pGameState){}
public:
	void Initialize(); 
	void Update(); 
	void Render(int iCurrentCam); 
public:
	int GetCamCount() { return m_vCCTV.size(); }
	CCTVInfo GetCCTVInfo(int iIndex) { return m_vCCTV[iIndex]; }
};