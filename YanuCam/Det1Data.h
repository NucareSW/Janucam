#pragma once
#define  Dia 42.667
#define  resolut 1
//#define sizex 259//=originX/resolut
//#define sizey 159
#define NoChn 1024
class CDet1Data
{
public:
	CDet1Data(void);
	~CDet1Data(void);

public: 

	typedef struct
	{
		double x,y;
	} PT;


	void Add(float x_msb,float y_msb,float dx,float dy,int Ch);
	void Add1(float x_msb,float y_msb,int Ch);
	void AddPMTData(int en, int posx, int posy);
	int DefinePMT(int posx,int posy);
	void FindPeak(int m_ChCnt[NoChn]);
	void AddTimer();

	void AddPing(float x_msb,float y_msb,int Ch);
	void AddPong(float x_msb,float y_msb,int Ch);

	double CalTime;
	double scalex,scaley;
	int sizeX,sizeY;
		
	float PosIn[MAGSIZEY][MAGSIZEX];
	float PosInCnt[MAGSIZEY][MAGSIZEX];
	float PosSum[OrginY][OrginX];

	float PosInCnt_Ping[MAGSIZEY][MAGSIZEX];
	float PosInCnt_Pong[MAGSIZEY][MAGSIZEX];
	//ULONG PosInCnt[sizey+1][sizex+1];
	CDWordArray PMTChCnt[32];
	ULONG TotalCount;
	PT CoorPMT[32];
	int ***PosInChn;
	int PeakChn[sizey][sizex];
	
	BOOL CalStt;
	

	
	ULONG ymax;
	ULONG y2max;
	int xmax;
	int x2max;
	int m_Smooth;
	CDWordArray m_SmoCnt;

	SYSTEMTIME sSysTime;
	ULONG ulNow;
	ULONG ulStartTime;
	ULONG ulLast;
	ULONG ulElapsed;
	BOOL First;
	BOOL RelStt;

	void ClearAll();

};
