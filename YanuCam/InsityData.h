#pragma once
#define Nochn 4096
class CInsityData
{
public:
	CInsityData(void);
	~CInsityData(void);

public:
	ULONG m_Ch;
	ULONG TotalCount;
	ULONG nYMin;	
	ULONG nYMax;
	ULONG nXMax;
	ULONG InstantCount;
	CDWordArray m_ChCnt;
	CDWordArray m_CPS;
	int CPS;
	int CPSMAX;
	double m_vScale;


	void Add(UINT ch);
	void Clear();

};
