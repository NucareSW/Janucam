#include "StdAfx.h"
#include "InsityData.h"

CInsityData::CInsityData(void)
{
	TotalCount=0;
	m_Ch=Nochn;
	m_ChCnt.SetSize(Nochn);
	
	for (int i=0;i<Nochn;i++)
	{
		m_ChCnt[i]=0;
	}



	nYMin =0;
	nYMax =255;

	m_vScale=1;


}


CInsityData::~CInsityData(void)
{
}


void CInsityData::Add(UINT Ch)
{
	m_Ch = Ch;
	TotalCount++;
	InstantCount++;
	m_ChCnt[m_Ch]++;

 	nYMax = max(m_ChCnt[m_Ch],nYMax);
 

}

void CInsityData::Clear()
{
	for(int i=0;i<m_ChCnt.GetSize();i++)
	{
		m_ChCnt[i]=0;
	}

	nYMin =0;
	nYMax =255;

	TotalCount=0;
	m_Ch=Nochn;
}