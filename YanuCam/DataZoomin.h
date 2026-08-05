#pragma once
#include "DataZoomin.h"
#include "EnBitmap.h"
// CDataZoomin
#pragma once
// #define OrginX 260  //256-1=255
// #define OrginY 160

class CDataZoomin
{
public:
	CDataZoomin(void);
	~CDataZoomin(void);
public: 


	double scalex,scaley;
	int sizeX,sizeY;

	float PosIn[sizey+1][sizex+1];
	float PosInCnt[sizey+1][sizex+1];
	//ULONG PosInCnt[sizey+1][sizex+1];
	ULONG TotalCount;	

	void ClearAll();

};
