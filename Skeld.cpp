#include "Skeld.h"
#include "pch.h"

void Skeld::Initialize() //Skeld 맵 전체 row 28 col 60 Wall, Floor / 방 타입 구분해서 초기화 
{
	for (int r = 0; r < m_iRow; ++r) {
		for (int c = 0; c < m_iCol; ++c) {
			if (r == 0 || r == m_iRow - 1 || c == 0 || c == m_iCol - 1) { //WALL, FLOOR
				SAFE_SET_SKELD(r, c, TileType::WALL); 
			}
			else SAFE_SET_SKELD(r, c, TileType::FLOOR); //m_vSkeld[r][c] = TileType::FLOOR;
		}
	}

	// Room 만들기 (각 칸에 RoomType도 같이 세팅)
	MakeRoom(1, 1, 8, 18, RoomType::UPPERENGINE);
	MakeRoom(1, 19, 8, 40, RoomType::CAFETERIA);
	MakeRoom(1, 41, 8, 59, RoomType::WEAPONS);

	MakeRoom(9, 1, 18, 18, RoomType::SECURITY);
	MakeRoom(9, 19, 18, 40, RoomType::ADMIN);
	MakeRoom(9, 41, 18, 59, RoomType::NAVIGATION);

	MakeRoom(19, 1, 26, 18, RoomType::LOWERENGINE);
	MakeRoom(19, 19, 26, 40, RoomType::STORAGE);
	MakeRoom(19, 41, 26, 59, RoomType::SHIELDS);
	
	// 가로 방향 문들
	MakeDoor(5, 18, RoomType::HALLWAY);
	MakeDoor(5, 19, RoomType::HALLWAY);
	MakeDoor(5, 40, RoomType::HALLWAY);
	MakeDoor(5, 41, RoomType::HALLWAY);

	MakeDoor(14, 18, RoomType::HALLWAY);
	MakeDoor(14, 19, RoomType::HALLWAY);
	MakeDoor(14, 40, RoomType::HALLWAY);
	MakeDoor(14, 41, RoomType::HALLWAY);

	MakeDoor(23, 18, RoomType::HALLWAY);
	MakeDoor(23, 19, RoomType::HALLWAY);
	MakeDoor(23, 40, RoomType::HALLWAY);
	MakeDoor(23, 41, RoomType::HALLWAY);

	// 세로 방향 문들
	MakeDoor(8, 9, RoomType::HALLWAY);
	MakeDoor(9, 9, RoomType::HALLWAY);
	MakeDoor(8, 29, RoomType::HALLWAY);
	MakeDoor(9, 29, RoomType::HALLWAY);
	MakeDoor(8, 50, RoomType::HALLWAY);
	MakeDoor(9, 50, RoomType::HALLWAY);

	MakeDoor(18, 9, RoomType::HALLWAY);
	MakeDoor(19, 9, RoomType::HALLWAY);
	MakeDoor(18, 29, RoomType::HALLWAY);
	MakeDoor(19, 29, RoomType::HALLWAY);
	MakeDoor(18, 50, RoomType::HALLWAY);
	MakeDoor(19, 50, RoomType::HALLWAY);

	//m_vMission 초기화 
	m_vMissionId.assign(m_iRow, vector<int>(m_iCol, -1));
}

void Skeld::OpenDoor()
{
	Pos posStart = { 5, 18 };
	Pos posEnd = { 5, 19 };

	SetTileType(posStart.iRow, posStart.iCol, TileType::FLOOR);
	SetTileType(posEnd.iRow, posEnd.iCol, TileType::FLOOR);
}

void Skeld::CloseDoor()
{
	Pos posStart = { 5, 18 };
	Pos posEnd = { 5, 19 };

	SetTileType(posStart.iRow, posStart.iCol, TileType::WALL);
	SetTileType(posEnd.iRow, posEnd.iCol, TileType::WALL);
}

void Skeld::ResetAllDoors()
{
	Pos posStart = { 5, 18 };
	Pos posEnd = { 5, 19 };

	SetTileType(posStart.iRow, posStart.iCol, TileType::FLOOR);
	SetTileType(posEnd.iRow, posEnd.iCol, TileType::FLOOR);
}

void Skeld::LightOff()
{
	cout << "불꺼짐" << endl; 
}

void Skeld::StartReactor()
{
	cout << "원자로 실행" << endl;
}

void Skeld::StartO2()
{
	cout << "산소 실행" << endl;
}

void Skeld::MakeRoom(int iStartRow, int iStartCol, int iEndRow, int iEndCol, RoomType type)
{
	for (int r = iStartRow; r <= iEndRow; ++r) {
		for (int c = iStartCol; c <= iEndCol; ++c) {

			// 방 테두리: WALL
			if (r == iStartRow || r == iEndRow || c == iStartCol || c == iEndCol) {
				SAFE_SET_SKELD(r, c, TileType::WALL);
				//m_vSkeld[r][c] = TileType::WALL;
			}
			// 방 내부: FLOOR
			else {
				SAFE_SET_SKELD(r, c, TileType::FLOOR);
				//m_vSkeld[r][c] = TileType::FLOOR;
			}
			// 이 칸은 어떤 Room에 속하는지 표시
			m_vRoom[r][c] = type;
		}
	}
}

void Skeld::MakeDoor(int iRow, int iCol, RoomType type)
{
	SAFE_SET_SKELD(iRow, iCol, TileType::FLOOR);
	//m_vSkeld[iRow][iCol] = TileType::FLOOR;
	m_vRoom[iRow][iCol] = type;
}

void Skeld::MakeVerticalHallway(int iStartRow, int iStartCol, int iEndRow, int iEndCol, TileType type)
{
	for (int r = iStartRow; r <= iEndRow; ++r) {
		for (int c = iStartCol; c <= iEndCol; ++c) {
			m_vSkeld[r][c] = type;              // 보통 TileType::FLOOR
			m_vRoom[r][c] = RoomType::HALLWAY; // 복도 영역
		}
	}
}

void Skeld::MakeHorizontalHallway(int iStartRow, int iStartCol, int iEndRow, int iEndCol, TileType type)
{
	for (int r = iStartRow; r <= iEndRow; ++r) {
		for (int c = iStartCol; c <= iEndCol; ++c) {
			m_vSkeld[r][c] = type;
			m_vRoom[r][c] = RoomType::HALLWAY;
		}
	}
}

void Skeld::DrawToBuffer()
{
	int iOffSet = 1; 
	for (int r = 0; r < m_iRow; ++r) {
		for (int c = 0; c < m_iCol; ++c) {

			TileType tile = m_vSkeld[r][c];
			char ch = ' ';

			switch (tile) {
			case TileType::WALL:
				ch = '#';   // 벽
				break;
			case TileType::FLOOR:
				ch = '.';   // 바닥
				break;
				// 필요하면 DOOR, VENT, TASK 추가
			case TileType::MISSION:
				ch = 'M'; 
				break; 
			case TileType::EMERGENCY:
				ch = 'E'; 
				break; 
			case TileType::CCTV:
					ch = 'C'; 
					break; 
			case TileType::ADMIN:
				ch = 'A';
				break;
			default:
				ch = ' ';
				break;
			}

			if (r >= 0 && r < SCREEN_ROW && c >= 0 && c < SCREEN_COL) {
				SetBuffer(r + iOffSet, c, ch);
			}
		}
	}
	// 나중에 RoomType별로 다른 문자/색 쓰고 싶으면
	// 여기서 m_vRoom[r][c]를 보고 덮어쓰기 하면 됨.
}

void Skeld::Reset()
{
	Initialize(); 
}

bool Skeld::bIsWalkable(int iRow, int iCol)
{
	if (m_vSkeld[iRow][iCol] == TileType::WALL) //벽인 경우 fasle
	{
		return false;
	}
	else
		return true;
}