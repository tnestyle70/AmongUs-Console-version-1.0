#include "Sabotage.h"
#include "ConsoleBuffer.h"
#include "Skeld.h"
#include "pch.h"

void Sabotage::Initialize()
{
	m_tState = {};
	m_tDoor = {};
	//크기 초기화 
	m_vecSabotage.reserve((int)eSabotageType::MAX);
	//문
	m_vecSabotage.push_back({ eSabotageType::DOOR, 3.0f, 3, false });
	//전기실
	m_vecSabotage.push_back({ eSabotageType::LIGHT, 999.0f, 3, false });
	//반응로
	m_vecSabotage.push_back({ eSabotageType::REACTOR, 10.0f, 3, false });
	//산소
	m_vecSabotage.push_back({ eSabotageType::O2, 10.0f, 3, false });
}

void Sabotage::Update(float fDeltaTime) //쿨타임만 감소 시킨다 
{
	for (vector<SabotageInfo>::iterator it = m_vecSabotage.begin(); it != m_vecSabotage.end(); ++it) 
	{
		SabotageInfo* pInfo = &(*it); 

		if (pInfo->fCoolTime > 0.0f)
		{
			pInfo->fCoolTime -= fDeltaTime;
			if (pInfo->fCoolTime < 0.0f)
			{
				pInfo->fCoolTime = 0.0f; 
			}
		}
	}
	//사보타지가 활성화되었을 경우, 해당 사보타지의 남은 시간 감소
	if (m_tState.bIsActive)
	{
		m_tState.fRemainTime -= fDeltaTime; 
	}
	if (m_tDoor.bIsActive)
	{
		m_tDoor.fRemainTime -= fDeltaTime;
		if (m_tDoor.fRemainTime <= 0)
		{
			m_tDoor.fRemainTime; 
			m_tDoor = {}; 
		}
	}
}

void Sabotage::ResetAllSabotages()
{
	Initialize(); 
}

void Sabotage::TryFixSabotage(MissionResult& tType)
{
	//전기
	if (tType.eType == MissionType::SABOTAGE_LIGHT && tType.iPannel == 0)
	{
		m_tState.iCurrentFixCount++;

		if (m_tState.iCurrentFixCount == m_tState.iFixCount)
		{
			//해결했을 경우 사보타지 해제 
			m_tState = {};
			return; 
		}
	}
	//원자로 UP
	else if (tType.eType == MissionType::SABOTAGE_REACTOR_UP && tType.iPannel == 2)
	{
		m_tState.iCurrentFixCount++;
 
		if (m_tState.iCurrentFixCount == m_tState.iFixCount)
		{
			m_tState = {};
			return;
		}
	}
	//원자로 DOWN
	else if (tType.eType == MissionType::SABOTAGE_REACTOR_DOWN && tType.iPannel == 1)
	{
		m_tState.iCurrentFixCount++;

		if (m_tState.iCurrentFixCount == m_tState.iFixCount)
		{
			m_tState = {};
			return;
		}
	}
	//산소
	else if (tType.eType == MissionType::SABOTAGE_O2 && tType.iPannel == 0)
	{
		m_tState.iCurrentFixCount++;

		if (m_tState.iCurrentFixCount == m_tState.iFixCount)
		{
			m_tState = {};
			return;
		}
	}
}

bool Sabotage::UseDoor()
{
	SabotageInfo* pDoor = GetInfo(eSabotageType::DOOR);

	m_tDoor.pInfo = pDoor; 
	m_tDoor.bIsActive = true;
	m_tDoor.fRemainTime = 3.0f;
	m_tDoor.iFixCount = 1;
	m_tDoor.iCurrentFixCount = 0;

	//사용 후 쿨타임 재설정 
	pDoor->fCoolTime = 3; 
	return true; 
}

bool Sabotage::StartLight()
{
	//전기실 실행시에 시야 축소, vector 연산을 사용해서 시야를 축소 시킨다. 
	SabotageInfo* pLight = GetInfo(eSabotageType::LIGHT);
	
	m_tState.pInfo = pLight; 
	m_tState.bIsActive = true;
	m_tState.fRemainTime = 999.0f; 
	m_tState.iFixCount = 1;
	m_tState.iCurrentFixCount = 0; 

	//사용 후 쿨타임 재설정 
	pLight->fCoolTime = 3;
	return true;
}

bool Sabotage::StartReactor()
{
	//전기실 실행시에 시야 축소, vector 연산을 사용해서 시야를 축소 시킨다. 
	SabotageInfo* pReactor = GetInfo(eSabotageType::REACTOR);

	m_tState.pInfo = pReactor;
	m_tState.bIsActive = true;
	m_tState.fRemainTime = 15.0f;
	m_tState.iFixCount = 2;
	m_tState.iCurrentFixCount = 0;

	//사용 후 쿨타임 재설정 
	pReactor->fCoolTime = 30;
	return true;
}

bool Sabotage::StartO2()
{
	//전기실 실행시에 시야 축소, vector 연산을 사용해서 시야를 축소 시킨다. 
	SabotageInfo* pO2 = GetInfo(eSabotageType::O2);

	m_tState.pInfo = pO2;
	m_tState.bIsActive = true;
	m_tState.fRemainTime = 15.0f;
	m_tState.iFixCount = 1;
	m_tState.iCurrentFixCount = 0;

	//사용 후 쿨타임 재설정 
	pO2->fCoolTime = 30;
	return true;
}

void Sabotage::Render()
{
	string sLine1 = "1.문 닫기 2. 전기실 차단 3.원자로 4.산소 [ESC] 나가기";

	SetBuffer(1, 0, sLine1);
}

SabotageInfo* Sabotage::GetInfo(eSabotageType eSabotageType)
{
	for (vector<SabotageInfo>::iterator it = m_vecSabotage.begin(); it != m_vecSabotage.end(); ++it)
	{
		SabotageInfo* pInfo = &(*it); 

		if (pInfo->eType == eSabotageType)
		{
			return pInfo;
		}
	}
	return nullptr;
}