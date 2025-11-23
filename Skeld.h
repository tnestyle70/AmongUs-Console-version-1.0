#pragma once
#include "Type.h"
#include "ConsoleBuffer.h"
#include "MissionSystem.h"
#include <vector>
using std::vector;

//Skeld 맵 표현, 벽 #, 바닥 . 화면의 출력만 관리 
class Skeld {
	int m_iRow;
	int m_iCol; 
	vector<vector<TileType>> m_vSkeld;
	vector<vector<RoomType>> m_vRoom; 
	vector<vector<int>> m_vMissionId; 
public:
	Skeld() 
		: m_iRow(28), m_iCol(60), m_vSkeld(m_iRow, vector<TileType>(m_iCol, TileType::WALL)), m_vRoom(m_iRow, vector<RoomType>(m_iCol, RoomType::CAFETERIA)), m_vMissionId(0, vector<int>(0, 1)) {}
	~Skeld() {};
public:
	void Initialize(); 
public:
	void OpenDoor(); 
	void CloseDoor(); 
	void ResetAllDoors(); 
	void LightOff(); 
	void StartReactor(); 
	void StartO2(); 
public:
	void MakeRoom(int iStartRow, int iStartCol,int iEndRow, int iEndCol, RoomType type); 
	void MakeDoor(int iRow, int iCol, RoomType type);
	void MakeVerticalHallway(int iStartRow, int iStartCol, int iEndRow, int iEndCol, TileType type);
	void MakeHorizontalHallway(int iStartRow, int iStartCol, int iEndRow, int iEndCol, TileType type);
public:
	int GetRow() { return m_iRow; }
	int GetCol() { return m_iCol; }
	RoomType GetRoomType(int iRow, int iCol) { return m_vRoom[iRow][iCol]; }
	TileType GetTileType(int iRow, int iCol) { return m_vSkeld[iRow][iCol]; }
	void SetTileType(int iRow, int iCol, TileType eType) { m_vSkeld[iRow][iCol] = eType; }
public:
	bool bIsWalkable(int iRow, int iCol);
	void DrawToBuffer(); 
	void Reset(); 
};	