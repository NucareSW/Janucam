#include "StdAfx.h"
#include "HistData.h"

CHistData::CHistData(void)
{
	TotalCount=0;
	m_Ch=Nochn;
	m_ChCnt.SetSize(Nochn);


	nYMin =0;
	nYMax =255;
	MaxValue=1;
	m_vScale=1;
}

CHistData::~CHistData(void)
{
}
void CHistData::Add(UINT Ch)
{
	m_Ch = Ch;
	TotalCount++;
	InstantCount++;
	m_ChCnt[m_Ch]++;

	nYMax = max(m_ChCnt[m_Ch],nYMax);
}

void CHistData::Clear()
{
	for(int i=0;i<m_ChCnt.GetSize();i++)
	{
		m_ChCnt[i]=0;
	}

	nYMin =0;
	nYMax =255;
	MaxValue=1;

	TotalCount=0;
	m_Ch=Nochn;
}