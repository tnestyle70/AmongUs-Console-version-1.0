#include "PathFinding.h"
#include <queue>
#include "pch.h"

bool PathFindingBFS(Skeld* pSkeld, Pos Start, Pos Target, vector<Pos>& OutPath) //참조로 매개 변수 설정해서 외부에 있는 OutPath에도 값 반영
{
	OutPath.clear(); 
	//이미 목적지 위에 존재할 경우 true 반환
	if (Start.iRow == Target.iRow && Start.iCol == Target.iCol)
	{
		OutPath.push_back(Start);
		return true;
	}

	bool bVisited[MAP_ROWS][MAP_COLS] = { false }; 
	Pos Parent[MAP_ROWS][MAP_COLS];  //오기 전 위치 세팅

	queue<Pos> q; 

	//시작점 세팅
	q.push({ Start.iRow, Start.iCol }); 
	bVisited[Start.iRow][Start.iCol] = true;
	Parent[Start.iRow][Start.iCol] = { -1, -1 }; 

	bool bFound = false; 

	while (!q.empty())
	{
		Pos pCur = q.front(); //q의 가장 앞에 있는 원소를 pCurrent에 대입, 즉 시작점이라는 의미
		q.pop(); //맨 앞에 있는 원소 제거 

		//네 방향 탐색 
		for (int i = 0; i < 4; ++i)
		{
			int iNr = pCur.iRow + iDRow[i]; 
			int iNc = pCur.iCol + iDCol[i]; 

			//맵 범위 체크 
			if (iNr < 0 || iNr >= MAP_ROWS || iNc < 0 || iNc >= MAP_COLS) //왜 경계는 =을 붙이나? 
			{
				continue;
			}
			//방문 여부
			if (bVisited[iNr][iNc] == true)
			{
				continue;
			}
			//벽/장애물 체크
			if (pSkeld->bIsWalkable(iNr, iNc) == false)
			{
				continue; 
			}
			//방문 처리, 부모 기록
			bVisited[iNr][iNc] = true;
			Parent[iNr][iNc] = { pCur.iRow, pCur.iCol };
			q.push({ iNr, iNc }); 
			//목적지 도달 체크 
			if (iNr == Target.iRow && iNc == Target.iCol)
			{
				bFound = true; 
				break;
			}
		}
		if (bFound)
		{
			break; 
		}
	}
	if (!bFound) //길이 존재하지 않을 경우 false
	{
		return false; 
	}
	//경로 재구성
	vector<Pos> vReversePath; 

	Pos pCur = Target; 

	while (!(pCur.iRow == Start.iRow && pCur.iCol == Start.iCol))
	{
		vReversePath.push_back(pCur); 
		pCur = Parent[pCur.iRow][pCur.iCol]; 
	}
	vReversePath.push_back(Start); 

	OutPath.assign(vReversePath.rbegin(), vReversePath.rend()); 

	return true;
}
