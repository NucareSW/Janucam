#pragma once
#define Nochn 4096
class CHistData
{
public:
	CHistData(void);
	~CHistData(void);

public:
	ULONG m_Ch;
	ULONG TotalCount;
	ULONG nYMin;	
	ULONG nYMax;
	ULONG nXMax;
	ULONG InstantCount;
	CDWordArray m_ChCnt;
	double m_vScale;
	int MaxValue;

	void Add(UINT ch);
	void Clear();

};
