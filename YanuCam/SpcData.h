#pragma once
#define Nochn 4096
class CSpcData
{

public:
	CSpcData(void);
public:
	~CSpcData(void);

public:
	//UINT m_Ch;
	//UINT TotalCount;
	//CUIntArray m_ChCnt;
	ULONG m_Ch;
	ULONG TotalCount;
	ULONG InstantCount;
	CDWordArray m_ChCnt;
	CDWordArray m_SmoCnt;
	CDWordArray m_CPS;
public:
	CTime m_Time1stStarted;
	CTime m_Time1stStarted_file;
	DWORD m_TimeStarted;
	DWORD m_ElapsedTime;
	DWORD m_ElapsedTimeForFile;

	//
	DWORD m_TotalTime;
	ULONG nYMin;	
	ULONG nYMax;
	ULONG nXMax;
	double A;
	double B;
	int ymin;
	int y2min;
	int xmin;
	int x2min;

	ULONG ymax;
	ULONG y2max;
	int xmax;
	int x2max;
	int CPS;
	int CPSMAX;
	

public:

	void Add(UINT ch);
	void AddH(UINT Ch,UINT Coun);
	void FindPeaks();
	void Clear();



public:
	int m_EC;
public:
	CUIntArray m_ECCnt;
public:
	double m_vScale;
public:
	int m_Smooth;
public:
	void ROIAnalysis(void);
	void ROIAnalysis2ROI(void);
	u_int Peaks[20];
	u_int m_ROIPeak;
	int m_ROIPeak2[6];
	ULONG m_ROICounts;
	ULONG m_ROICounts2[6];
	float m_ROIFWHM;
	u_int ROI1;
	u_int ROI2;
	int ROI3[6];
	int ROI4[6];
	CString DetectorID;
	CString DetectorType;
	CString Location;	

public:
	void PeakList(void);
	void AddTime(UINT m_pdata);
	ULONG m_Totalcount;
	SYSTEMTIME sSysTime;
	ULONG ulNow;
	ULONG ulStartTime;
	ULONG ulLast;
	ULONG ulElapsed;
	void ChCntSoomth(void);

	int Peak_Chanel,Value_Peak;
	
};
