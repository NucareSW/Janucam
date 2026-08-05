#pragma once

#include "ClientSocket.h"

//#include "ButtonNC1.h"

// CQCCalDaily dialog

class CQCCalDaily : public CWnd
{
	DECLARE_DYNAMIC(CQCCalDaily)

public:
	CQCCalDaily();   // standard constructor
	virtual ~CQCCalDaily();

	// Dialog Data
	//enum { IDD = IDD_ACQ_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:

	CRect m_MainRect;
	CRect tempRect;
	CRect m_bar;
	LPSTREAM m_img_bar;
	LPSTREAM m_img_finish;

	//CDet1Grph m_CtrlData;
	CDet1Grph m_CtrlData;
	CGraphwnd drawROI1;

	CTextProgressCtrl m_progess1;
	//	,m_progess2;
	COLORREF clrBarBg,clrBar;

	SH_Btn m_btn_start;
	SH_Btn m_btn_pause;
	SH_Btn m_btn_done;



	LPSTREAM m_img_bg;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	//CButtonNC  m_btn_sum, m_btn_infor;
	CButtonNC m_btn_para,m_btn_cond,m_btn_anal;

	//CAcqAcqSubTabCtrl *m_pTabDialog;

	CThyroidParaTab m_paraTab;
	CNewStopCon m_stopTab;
	CAnalyzerSubTab m_anaTab;
	//CButtonNC *sumbtn1,*infor1,*para1,*stop1,*ana1;
	//CButtonPNG  *sumbtn2;


	afx_msg BOOL OnInitDialog();
	BOOL InitTabDialog();
	BOOL AddPagesToTabDialog();
	BOOL bOk;
	void Resize(int cx, int cy);

	BOOL first;

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMove(int x, int y);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSizing(UINT fwSide, LPRECT pRect);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	// 	void ClickedSum();
	// 	void ClickedInfo();
	void ClickedPara();
	void ClickedCond();
	void ClickedAnal();
	void Draw_ImageControl_box(CRect Rect);
	void Draw_ImageControl_box(Graphics *G, CRect Rect);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void InitializeUSB(void);

	afx_msg void OnLButtonUp1(UINT nFlags, CPoint point);
	//Code: Get and Process image


	int timestop, countstop;
	BOOL STT_FINISH,STT_START,STT_RUNNING,STT_STOP;
	CCyUSBDevice *USBDevice;
	ULONG Ulstart,Ulstop;


	unsigned char SendDataBuffer[2];//alway default 2 byte
	//LONG LengSendBuffer;
	UINT m_TransferStt;
	unsigned char *RecvBuffer;
	LONG LengRecvBuffer;

	FILE *raw1,*raw2,*raw3,*raw4,*raw5;
	//FILE *raw6,*raw7;
	CWinThread *XferThread;
	BOOL USBSend(unsigned char out[2], LONG Length);
	static UINT USBRecv(LPVOID pParam);
	//LONG TotalCount;
	int CON_STOP;

	int MSB(unsigned char x1, unsigned char x2, unsigned char x3);
	int MSBY(unsigned char x1, unsigned char x2, unsigned char x3);

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	BOOL SetParaSTop();
	//static UINT USBRecv1(LPVOID pParam);

	//long int BmpBufferSize;
	//void WriteBMPBuffer(char *pData, int nFrameSize, short nCols, short nRows, int nBytesP, char *pszPhotometric, int nFrameNum);

	int CntImg;


	int TimeFrm,nFrame;


	int Cols,Rows,SamPerPix,BitAlocate;

	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

	int Round(float x);
	LONG SumCount;

	void Clear();
	BOOL FLgCk;
	int PreTime;

	//To process with optimize buffer, we will use Ping-Pong mechanism 
	//first time used Ping buffer to storing data
	//then writing data from Ping bufffer while Pong buffer is storing data
	float *Ping_X,*Pong_X;
	float *Ping_Y,*Pong_Y;
	//float *Ping_Z,*Pong_Z;
	unsigned int *Ping_Z,*Pong_Z;
	BOOL BuffFLg;

	ULONG CntPing,CntPong; //count for one loop



	void UseResource(unsigned char *Buffer,ULONG startpt);

	int NoIgnorePack;
	void AutoSaveData();

	ULONG CntPingX,CntPingY,CntPingZ;

	ULONG CntPongX,CntPongY,CntPongZ;
	//unsigned int Buffz[100000000];

	BOOL Ping_Flg,Pong_Flg,Start_Flg,Init_Flg,Change_Flg;


	static UINT WritingData(LPVOID pParam);

	double **LUTZ,**LUTX,**LUTY,**LUTU;
	double Refen;
	double lowThreshd,highThreshod;

	double **outimg;
	float **outimg1;
	float **outimg2;
	float **PosInTemp;
	float **PosInTemp1;


	//update for thyroid 
	//updated 20140324
	//about DICOM file: 
	//We default use 16bits(2bytes) to save data (maxima data value=65536) with type short ranged :-2^15 to 2^15
	//Storing pixel structure :low (1bit, first bit) 
	//high bit: finally bit of of bits stored
	// refer chapter 6: page90,Digital imaging communications on Medical (DICOM) written by O.S.Pianykh 

	//first we use short for storing data, then converting char (double size) to save dicom

	static UINT USBRecv1(LPVOID pParam);


	//float *pData;

	BOOL KeepTap;

	BOOL firsttime;
	void ReadLUTTable();

	int RevMethod;	

	void SetTimePart();

	int Frist_Packet;

	void ReadIPandPort();
	CString IP_adress;
	int IP_Port;

	static UINT ClientSocketReceiv(LPVOID pParam);

	SOCKET m_sock;

	BOOL m_UseNetwork;
	void InitializeSOCK();
	//void SOCKETReciev();

	ULONG Sumcont111;

	ULONG Sumcont112;

	afx_msg void OnClose();
	virtual BOOL DestroyWindow();
	int SocektClose();

	BOOL m_Quit;


	static UINT SaveDataFroDicom(LPVOID pParam);
	BOOL SaveData_Flag;
	BOOL FileOpen_Flg;

	int Stop_time;


	BOOL SetParaSTop1();
	void SetTimePart1();


	static UINT SaveDataFroDicombyCOUNTSTOP(LPVOID pParam);

	void CQCCalDaily::ReadCoeffAB();

	float coef_a,coef_b,coef_c;

	BOOL Static_Mode, Dynamic_Mode;

	BOOL Ping_Flg_Dicom,Pong_Flg_Dicom,Start_Flg_Dicom,Init_Flg_Dicom,Change_Flg_Dicom;

	void SaveStopDone(); //when click stop and then done

	//Now add some functions of 

	CResult_QC m_result_wnd;

	void ClearAll();

	SH_Btn m_btn_cal,m_btn_apply,m_btn_reset;

	void Processing_Uniformity();

	double InterUni(double **data,int ysize,int xsize);
	double **ReturnImage1(double **out1,double **in1,int magsizey,int magsizex,int start_y,int end_y,int start_x,int end_x);

	double DU(double **data,int ay0,int ay1,int ax0,int ax1,int ay2,int ay3,int ax2,int ax3);


	double **Initial_Array(double **d,int ysize,int xsize);
	void Release_Array(double **d,int ysize,int xsize);
	double MaxValue(double *a1,int xsize);

	double *SmooHist(double *histin,double* histout);
	void CalCulate_EnergyResolution();

	int ReIndexMax(double *a1,int xsize);
	void GenerateUC();
	//void Upadte_Peak();

	int delta_chn;
	

};