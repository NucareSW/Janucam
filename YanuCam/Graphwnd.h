#pragma once
#include"SpcData.h"
#include <list>
using namespace std;

class CGraphwnd : public CWnd
{
	DECLARE_DYNAMIC(CGraphwnd)

public:
	CGraphwnd();
	virtual ~CGraphwnd();

protected:
	DECLARE_MESSAGE_MAP()

public:

	BOOL zoom;


	double dblXIntvC;
	int m_DragStartChan[6];
	int m_DragEndChan[6];

	int m_DragStart1[6];

	int m_DragEnd1[6];
	int maina;
	BOOL IsCalibrated;
	afx_msg void OnPaint();
	CDC * pDC ;
	CRect rcWindow;
	void DrawSpc(HDC hDC);
	HDC hDC;
	HBITMAP m_hMemBitmap;
	HDC m_hMemDC;
	void CreateMemResouce(void);
	void DrawAxisX(HDC hDC);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void DrawLine(HDC hDC, int x, int y);
	void DataRect(void);
	CRect rcData;
	void DataAxis(void);
	int m_DragStart;
	int m_DragStartTemp;
	int m_DragEnd;
	HFONT hFont, hOldFont;
	int nXDataSize;
	int m_RangeStart;
	int m_RangeEnd;
	CString textCali;
	void DrawAxisY(HDC hDC);
	double dblXIntv, dblYIntv;
	double dblYDataSize, dblYCenter, dblYMin, dblYMax, dblYPixelSize, dblYDataPerP;
	COLORREF crBG,crGraph,crGuideLine,crDot2,crDot3;;
	void DrawBG(HDC hDC);
	int CPS[2100];
	CString szAxisXNM;
	CString szAxisYNM;

	CString szFormat;
	CSpcData m_SpcData;
	BOOL ROI;
	void DrawData(HDC hDC);
	BOOL FirstStart;
	void DrawLine(HDC hDC, double x, double x2,int y, int y2);

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);



	BOOL PRINTMODE;


	virtual BOOL DestroyWindow();
	afx_msg void OnClose();
	float FindFWHM(int maxx);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

	int EnWnd;
	int PeakEn;

	float coef_a,coef_b,coef_c;
	void ReadCoeffAB();

	void DrawPeak(HDC hDC);
	
	int delta_chn;
};





