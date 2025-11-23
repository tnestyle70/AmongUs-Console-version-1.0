#pragma once
#define SAFE_DELETE(p) if(p) {delete p; p = nullptr;}

struct Pos {
	int iRow; 
	int iCol; 
};