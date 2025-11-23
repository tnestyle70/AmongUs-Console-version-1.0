#pragma once
#include "Type.h"
#include <vector>
using std::vector;

class Skeld; 
struct MissionResult;

struct SabotageInfo
{
	eSabotageType eType;
	//MissionType eMissionType;
	float fDurationTime;
	float fCoolTime; 
	bool bIsActive;
};

struct SabotageState
{
	SabotageInfo* pInfo = nullptr;
	bool bIsActive = false; 
	float fRemainTime = 0.0f; 
	int iFixCount = 0; 
	int iCurrentFixCount = 0;
};

class Sabotage
{
	Skeld* m_pSkeld;  
	vector<SabotageInfo> m_vecSabotage; 
	SabotageState m_tState; 
	SabotageState m_tDoor;
	eSabotageType m_eSabotageType; 
	bool m_bIsMenuOpen;
	bool m_bActivated;
	int m_iDuration; 
	float m_fCooltime[(int)eSabotageType::MAX];
public:
	Sabotage(Skeld* pSkeld) : m_pSkeld(pSkeld), m_bIsMenuOpen(false), m_iDuration(10), m_bActivated(false) {};
	~Sabotage() {};
public:
	void Initialize(); 
	void Update(float DeltaTime);
	void Render();
public:
	void TryFixSabotage(MissionResult& tType);
	void ResetAllSabotages();
public:
	bool IsActive() { return m_tState.bIsActive; }
	int GetFixCount() { return m_tState.iFixCount; }
	int GetCurrentFixCount() { return m_tState.iCurrentFixCount; }
	float GetRemainTime() { return m_tState.fRemainTime; }
	float GetDoorRemainTime() { return m_tDoor.fRemainTime; }
	eSabotageType GetCurrentSabotageType() {return m_tState.pInfo->eType;}
public:
	bool UseDoor();
	bool StartLight();
	bool StartReactor();
	bool StartO2();
	SabotageInfo* GetInfo(eSabotageType sType);
}; 