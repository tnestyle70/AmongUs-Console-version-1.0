#pragma once
#include "Define.h"
#include "Skeld.h"
#include <vector>
using std::vector; 

//pathfind의 논리 로직 설계
//이동하고자 하는 위치 크루->미션, 임포스터->크루원 가는 경로 중에서 이동하는 칸 중 가장 가까운 칸으로 이동하는 로직 

const int iDRow[4] = { -1,1,0,0 };
const int iDCol[4] = { 0,0,-1,1 };

bool PathFindingBFS(Skeld* pSkeld, Pos Start, Pos Target, vector<Pos>& outPath);
