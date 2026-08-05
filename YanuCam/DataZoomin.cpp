#include "StdAfx.h"
#include "DataZoomin.h"

CDataZoomin::CDataZoomin(void)

{	

	sizeX=sizex+1;
	sizeY=sizey+1;
	for (int i=0;i<sizey+1;i++)
	{
		for (int j=0;j<sizex+1;j++)
		{
			PosIn[i][j]=0;
			PosInCnt[i][j]=0;		
		}
	}

	TotalCount=0;






}
CDataZoomin::~CDataZoomin(void)
{

}






void CDataZoomin::ClearAll()
{


	

	sizeX=sizex+1;
	sizeY=sizey+1;
	for (int i=0;i<sizey+1;i++)
	{
		for (int j=0;j<sizex+1;j++)
		{
			PosIn[i][j]=0;
			PosInCnt[i][j]=0;
		}
	}
	
	TotalCount=0;

}




