#include "InGameScene.h"
#include "Skeld.h"
#include "Player.h"
#include "MissionSystem.h"
#include "Emergency.h"
#include "ConsoleBuffer.h"
#include "GameState.h"
#include "GameManager.h"
#include "conio.h"
#include "pch.h"
#include "CCTV.h"
#include "Admin.h"
#include "Player.h"
#include "Sabotage.h"
#include "string.h"

InGameScene::~InGameScene()
{
	cout << "IngameScene 소멸자 호출" << endl; 
	
	delete m_pPlayer; 

	for (Player* pCrewAI : m_pvecCrewAI)
	{
		delete pCrewAI;
	}
	m_pvecCrewAI.clear();

	for (Player* pImposterAI : m_pvecImposterAI)
	{
		delete pImposterAI;
	}
}

void InGameScene::HandleInput()
{
}

void InGameScene::Update(float DeltaTime)
{
	if (_kbhit()) {
		char c = _getch();

		switch (m_eUIMode)
		{
		case UIMode::NORMAL: //기본 게임 상태 
		{
			HandleNormaIInput(c, DeltaTime);
			break;
		}
		case UIMode::CCTV:
		{
			HandleCCTVInput(c);
			break;
		}
		case UIMode::ADMIN:
		{
			HandleAdminInput(c);
			break;
		}
		case UIMode::MEETING:
		{
			m_pEmergency->HandleInput(c, DeltaTime);
			break;
		}
		case UIMode::SABOTAGE:
		{
			HandleSabotageInput(c);
			break;
		}
		}
	}
	if (m_eUIMode == UIMode::MEETING) //회의도 입력과 무관하게 흘러가게 한다
	{
		if (m_pEmergency->IsFinished())
		{
			RoundReset();
			m_pEmergency->Reset();
			m_pGameState->RoundReSet();
			m_eUIMode = UIMode::NORMAL;
			m_bEmergencyMeeting = false;
		}
	}
	//사보타지 상태 업데이트
	m_pSabotage->Update(DeltaTime);

	if (m_pSabotage->GetDoorRemainTime() == 0)
	{
		m_pSkeld->OpenDoor(); 
	}
	
	//AICrew, AIImposter 업데이트 
	if (!m_bEmergencyMeeting) //긴급회의 때는 움직이지 않게 설정
	{
		UpdateAI(DeltaTime);
	}

	//사보타지 승패판단
	if (m_pSabotage->IsActive()) //사보타지가 활성화된 경우에 승패 판단 
	{
		if (!m_pGameState->CheckSabotageResolve())
		{
			m_pGmr->RequestSceneChange(SceneType::IMPOSTER_WIN);
		}
	}
	//승패판단
	GameResult eResult = m_pGameState->CheckGameResult();
	if (eResult != GameResult::NONE)
	{
		if (eResult == GameResult::CREW_WIN)
		{
			m_pSkeld->ResetAllDoors(); 
			m_pSabotage->ResetAllSabotages();
			m_pGameState->GameReset();
			m_pGmr->RequestSceneChange(SceneType::CREW_WIN);
		}
		else if (eResult == GameResult::IMPOSTER_WIN)
		{
			m_pSkeld->ResetAllDoors();
			m_pSabotage->ResetAllSabotages();
			m_pGameState->GameReset();
			m_pGmr->RequestSceneChange(SceneType::IMPOSTER_WIN);
		}
	}
}

void InGameScene::Render()
{
	// 1) 메모리 버퍼 초기화
	ClearScreenBuffer();

	DrawGagueToBuffer();
	
	// 2) 정적인 것(맵) 먼저 그림
	m_pSkeld->DrawToBuffer();
	
	// 3) 동적인 것(플레이어, 크루, 임포스터 등) 덮어씀
	m_pPlayer->DrawToBuffer(); 

	for (auto& crewAI : m_pvecCrewAI)
	{
		crewAI->DrawToBuffer();
	}
	for (auto& imposterAI : m_pvecImposterAI) 
	{
		imposterAI->DrawToBuffer();
	} 

	//4.모드 확인 후 업데이트 
	if (m_bCCTVMode)
	{
		m_pCCTV->Render(m_iCurrentCam);
	}
	if (m_bAdminMode)
	{
		m_pAdmin->Render();
	}
	if (m_bEmergencyMeeting)
	{
		RenderSabotageHUD();
		m_pEmergency->Render(); 
	}
	if (m_bSabotageMode)
	{
		RenderSabotageHUD();
		m_pSabotage->Render(); 
	}
	// 5. 실제 콘솔로 렌더링
	FlipScreenBuffer();
}

void InGameScene::RenderSabotageHUD()
{
	if (!m_pSabotage->IsActive()) return; 
	//현재 실행되고 있는 사보타지에 대한 정보를 얻어와서 띄워줌 
	if (m_pSabotage->GetCurrentSabotageType() == eSabotageType::LIGHT)
	{
		SetBuffer(0, 10, "LIGHT DOWN"); 
		float fTime = m_pSabotage->GetRemainTime(); 
		SetBuffer(1, 10, fTime); 
	}
	if (m_pSabotage->GetCurrentSabotageType() == eSabotageType::REACTOR)
	{
		SetBuffer(0, 10, "REACTOR MELTINGDOWN");
		float fTime = m_pSabotage->GetRemainTime();
		SetBuffer(1, 10, fTime);
	}
	if (m_pSabotage->GetCurrentSabotageType() == eSabotageType::O2)
	{
		SetBuffer(0, 10, "O2 DOWN");
		float fTime = m_pSabotage->GetRemainTime();
		SetBuffer(1, 10, fTime);
	}
}

void InGameScene::Initialize()
{
	//이전 정보들 삭제  
	for (Player* pPlayers : m_pvecAllPlayers) 
	{
		delete pPlayers;
	}
	m_pvecAllPlayers.clear(); 

	for (Player* pCrewAI : m_pvecCrewAI)
	{
		delete pCrewAI;
	}
	m_pvecCrewAI.clear();

	for (Player* pImposterAI : m_pvecImposterAI)
	{
		delete pImposterAI;
	}
	m_pvecImposterAI.clear();

	InitializeSpawnPos();
	InitAllPlayers();
	//GameState에 모든 Player 정보 넘겨주고 다른 클래스들은 GameState를 통해 호출
	m_pGameState->SetCrewAI(m_pvecCrewAI);
	m_pGameState->SetImposterAI(m_pvecImposterAI);
	m_pGameState->SetAllPlayers(m_pvecAllPlayers);
	m_pGameState->SetPlayer(m_pPlayer);
}

void InGameScene::InitializeSpawnPos()
{
	//플레이어 추가하가
	m_vecCrewPos.reserve(m_iCrewCount);
	m_vecImposterPos.reserve(m_iImposterCount);

	int perRow = 4;   // 한 줄에 몇 명?
	int rowStart = 5;
	int colStart = 5;
	int rowGap = 7;   // 줄 간 간격
	int colGap = 15;   // 캐릭터 간 간격

	for (size_t i = 0; i < m_iCrewCount; ++i)
	{
		int r = static_cast<int>(i / perRow); // 몇 번째 줄인지
		int c = static_cast<int>(i % perRow); // 그 줄에서 몇 번째인지

		m_tPos.iRow = rowStart + r * rowGap; 
		m_tPos.iCol = colStart + c * colGap; 
		m_vecCrewPos.push_back(m_tPos);
	}
	for (size_t i = 0; i < m_iImposterCount; ++i)
	{
		int r = static_cast<int>(i / perRow); // 몇 번째 줄인지
		int c = static_cast<int>(i % perRow); // 그 줄에서 몇 번째인지

		m_tPos.iRow = rowStart * 4 + r * rowGap;
		m_tPos.iCol = colStart * 4 + c * colGap;
		m_vecImposterPos.push_back(m_tPos);
	}
}

void InGameScene::InitAllPlayers()
{
	int iNextId = 0;

	m_pvecCrewAI.reserve(m_iCrewCount);
	m_pvecImposterAI.reserve(m_iImposterCount);

	m_pPlayer = new Player(iNextId++, ControlType::PLAYER, RoleType::IMPOSTER, m_pSkeld, m_pMissionSystem,m_pSabotage, { 5, 30 });
	m_pvecAllPlayers.push_back(m_pPlayer);
	m_pPlayer->SetPlayer(m_pPlayer);
	m_pPlayer->SetPlayerPos({ 5, 30 });
	m_pPlayer->SetGameState(m_pGameState); 

	for (int i = 0; i < m_iCrewCount; ++i)
	{
		Player* pCrewAI = new Player(iNextId++, ControlType::CREW_AI, RoleType::CREW, m_pSkeld, m_pMissionSystem, m_pSabotage, m_vecCrewPos[i]);
		pCrewAI->SetGameState(m_pGameState); 
		m_pvecAllPlayers.push_back(pCrewAI);
		m_pvecCrewAI.push_back(pCrewAI);
	}
	for (int i = 0; i < m_iImposterCount; ++i)
	{
		Player* pImposterAI = new Player(iNextId++, ControlType::IMPOSTER_AI, RoleType::IMPOSTER, m_pSkeld, m_pMissionSystem, m_pSabotage, m_vecImposterPos[i]);
		pImposterAI->SetGameState(m_pGameState);
		m_pvecAllPlayers.push_back(pImposterAI);
		m_pvecImposterAI.push_back(pImposterAI);
	}
}

void InGameScene::RoundReset()
{
	m_pPlayer->SetPlayerPos({ 5, 30 });
	int iIndex = 0; 
	for (auto pCrewAI : m_pvecCrewAI)
	{
		if (pCrewAI->IsAlive())
		{
			pCrewAI->SetPos(m_vecCrewPos[iIndex].iRow, m_vecCrewPos[iIndex].iCol);
			iIndex++;
		}
	}
	iIndex = 0; 
	for (auto pImposterAI : m_pvecImposterAI)
	{
		if (pImposterAI->IsAlive())
		{
			pImposterAI->SetPos(m_vecImposterPos[iIndex].iRow, m_vecImposterPos[iIndex].iCol);
			iIndex++;
		}
	}
}

void InGameScene::UpdateAI(float DeltaTime)
{
	for (vector<Player*>::iterator it = m_pvecCrewAI.begin(); it != m_pvecCrewAI.end(); ++it)
	{
		Player* pCrewAI = *it; 

		if (!pCrewAI->IsAlive()) continue; 

		if (pCrewAI->GetControlType() == ControlType::GHOST) continue;

		if (!pCrewAI->CanMove(DeltaTime)) continue;

		CrewAIAction Action = pCrewAI->UpdateCrewAI(pCrewAI, DeltaTime);

		HandleCrewAIInput(pCrewAI, Action);
	}
	for (vector<Player*>::iterator it = m_pvecImposterAI.begin(); it != m_pvecImposterAI.end(); ++it)
	{
		Player* pImposterAI = *it; 

		if (!pImposterAI->IsAlive()) continue;

		if (pImposterAI->GetControlType() == ControlType::GHOST) continue;

		if (!pImposterAI->CanMove(DeltaTime)) continue;

		ImposterAIAction Action = pImposterAI->UpdateImposterAI(pImposterAI, DeltaTime);

		HandleImposterAIInput(pImposterAI, Action);
	}
}

void InGameScene::HandleNormaIInput(char c, float DeltaTime)
{
	PlayerAction Action = PlayerAction::NONE;

	switch (m_pPlayer->GetRoleType())
	{
	case RoleType::CREW:
	{
		Action = m_pPlayer->UpdateCrewInput(c, DeltaTime);
		break;
	}
	case RoleType::IMPOSTER:
	{
		Action = m_pPlayer->UpdateImposterInput(c, DeltaTime);
		break;
	}
	default:
		break;
	}

	HandleActionInput(Action);
}

void InGameScene::HandleActionInput(PlayerAction action)
{
	switch (action)
	{
	case PlayerAction::MISSION:
		CompleteMission();
		break;
	case PlayerAction::EMERGENCY:
		m_eUIMode = UIMode::MEETING; 
		m_bEmergencyMeeting = true; 
		break;
	case PlayerAction::OPENCCTV:
		m_eUIMode = UIMode::CCTV;
		m_bCCTVMode = true;
		break;
	case PlayerAction::OPENADMIN:
		m_eUIMode = UIMode::ADMIN;
		m_bAdminMode = true;
		break;
	case PlayerAction::REPORT:
		m_eUIMode = UIMode::MEETING;
		m_bEmergencyMeeting = true; 
		break;
	case PlayerAction::KILL:
		m_pGameState->Kill(m_pPlayer, m_pvecCrewAI);
		break;
	case PlayerAction::SABOTAGE:
		m_eUIMode = UIMode::SABOTAGE; 
		m_bSabotageMode = true; 
		break;
	default:
		break;
	}
}

void InGameScene::HandleCrewAIInput(Player* pCrewAI, CrewAIAction action)
{
	switch (action)
	{
	case CrewAIAction::NONE:
		break;
	case CrewAIAction::MOVE_TO_MISSION:
		break;
	case CrewAIAction::DO_MISSION:
		CompleteAIMission(pCrewAI); 
		break;
	case CrewAIAction::REPORT:
		cout << "크루원 리포트 디버깅" << endl;  
		m_eUIMode = UIMode::MEETING;
		m_bEmergencyMeeting = true;
		break;
	case CrewAIAction::OPENCCTV:
		break;
	case CrewAIAction::OPENADMIN:
		break;
	default:
		break;
	}
}

void InGameScene::HandleImposterAIInput(Player* pImposterAI, ImposterAIAction action)
{
	switch (action)
	{
	case ImposterAIAction::NONE:
		break;
	case ImposterAIAction::KILL:
		m_pGameState->AIKill(pImposterAI, m_pvecCrewAI);
		break;
	case ImposterAIAction::VENT:
		break;
	case ImposterAIAction::OPENCCTV:
		break;
	case ImposterAIAction::OPENADMIN:
		break;
	case ImposterAIAction::SABOTAGE:
		break;
	case ImposterAIAction::MISSION:
		break;
	default:
		break;
	}
}


void InGameScene::HandleCCTVInput(char c)
{
	switch (c)
	{
	case 'a': PrevCCTV(); break; 
	case 'd': NextCCTV(); break;
	case 'q': 
	{
		m_bCCTVMode = false; m_eUIMode = UIMode::NORMAL; break;
	}
	default:
		break;
	}
}

void InGameScene::HandleAdminInput(char c)
{
	switch (c)
	{
	case 'q': {
		m_bAdminMode = false; 
		m_eUIMode = UIMode::NORMAL; 
		break; 
	}
	default:
		break;
	}
}

void InGameScene::HandleSabotageInput(char cCh)
{
	//사보타지 메뉴 나가기
	if (cCh == 27 || cCh == 'q')
	{
		m_eUIMode = UIMode::NORMAL; 
		m_bSabotageMode = false; 
		return; 
	}
	//1~4일 경우 해당 사보타지 사용 요청
	if (cCh == '1')
	{
		if (m_pSabotage->UseDoor()) 
			m_pSkeld->CloseDoor();
	}
	else if (cCh == '2')
	{
		if (m_pSabotage->StartLight())
			m_pSkeld->LightOff();
	}
	else if (cCh == '3')
	{
		if(m_pSabotage->StartReactor())
			m_pSkeld->StartReactor();
	}
	else if (cCh == '4')
	{
		if(m_pSabotage->StartO2())
			m_pSkeld->StartO2();
	}
}

void InGameScene::CompleteMission()
{
	//사보타지 상황일 경우 사보타지 미션 완료 시킴 
	MissionResult tType = { MissionType::NONE, -1 };

	if (m_pSabotage->IsActive())
	{
		tType = m_pMissionSystem->CompleteSabotageMission(m_pPlayer);
		m_pSabotage->TryFixSabotage(tType);
	}
	else //일반 미션 
	{
		tType = m_pMissionSystem->CompleteMission(m_pPlayer);
	}

	//유효하지 않은 값
	if (tType.eType == MissionType::NONE && tType.iPannel == -1)
	{
		return; 
	}
	//일반 미션 
	if (tType.eType == MissionType::GENERIC && tType.iPannel == 3)
	{
		m_pGameState->IncreaseMissionCount(); 
	}
}

void InGameScene::CompleteAIMission(Player* pCrewAI)
{
	//사보타지 상황일 경우 사보타지 미션 완료 시킴 
	MissionResult tType = { MissionType::NONE, -1 };

	if (m_pSabotage->IsActive())
	{
		tType = m_pMissionSystem->CompleteSabotageMission(pCrewAI);
		m_pSabotage->TryFixSabotage(tType);
	}
	else //일반 미션 
	{
		tType = m_pMissionSystem->CompleteAIMission(pCrewAI);
	}
	//유효하지 않은 값
	if (tType.eType == MissionType::NONE && tType.iPannel == -1)
	{
		return;
	}
	//일반 미션 
	if (tType.eType == MissionType::GENERIC && tType.iPannel == 3)
	{
		cout << "남은 미션 개수" << m_pGameState->GetMaxGague() - m_pGameState->GetGague() - 1 << endl;
		pCrewAI->SetAIStateIdle();
		m_pGameState->IncreaseMissionCount();
	}
}

void InGameScene::DrawGagueToBuffer()
{
	int iGagueMax = m_pGameState->GetMaxGague(); //전체 미션 수 4개 할당 
	int iGagueCurrent = m_pGameState->GetGague(); //현재 달성한 목표

	int iRow = 0; 
	int iStartCol = 0; 

	for (int i = 0; i < iGagueMax; ++i) {
		if (i < iGagueCurrent) { //달성한 미션수만큼 화면에 # 표시 
			SetBuffer(iRow, iStartCol + i, '#'); //미션 달성한 횟수만큼 버퍼에 # 
		}
		else {
			SetBuffer(iRow, iStartCol + i, '='); //달성하지 못한 미션은 '=' 
		}
	}
}

void InGameScene::PrevCCTV() //cam을 받아오고 해당 cam의 
{
	CCTVInfo cam = m_pCCTV->GetCCTVInfo(m_iCurrentCam);
	int iCamCount = m_pCCTV->GetCamCount();
	m_iCurrentCam--; 
	if (m_iCurrentCam < 0) //가장 마지막 캠으로 돌아가기
	{
		m_iCurrentCam = iCamCount - 1;
		return;
	}
}

void InGameScene::NextCCTV()
{
	CCTVInfo cam = m_pCCTV->GetCCTVInfo(m_iCurrentCam);
	int iCamCount = m_pCCTV->GetCamCount(); 
	m_iCurrentCam++;
	if (m_iCurrentCam > iCamCount - 1) //cam1으로 돌아가기 
	{
		m_iCurrentCam = 0; 
		return;
	}
}