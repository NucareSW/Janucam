#pragma once
#include "HistData.h"

// CHistGrph

class CHistGrph : public CWnd
{
	DECLARE_DYNAMIC(CHistGrph)

public:
	CHistGrph();
	virtual ~CHistGrph();

protected:
	DECLARE_MESSAGE_MAP()

public:
	void CreateMemResouce(void);
	CDC * pDC ;
	CRect rcWindow,rcData;
	HDC hDC;
	HBITMAP m_hMemBitmap;
	HDC m_hMemDC;
	HFONT hFont, hOldFont;
	void DrawBG(HDC hDC);
	COLORREF crBG;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void DrawGraph(HDC hDC);
	void DrawAxisX(HDC hDC);
	void DataRect(void);
	void DataAxis(void);
	void DrawAxisY(HDC hDC);
	void DrawData(HDC hDC);
	void DrawLine(HDC hDC, int x, int y);
	void DrawLine(HDC hDC, double x, double x2,int y, int y2);

	int nXDataSize;
	int m_RangeStart;
	double dblXIntv;
	double dblYDataSize, dblYCenter, dblYMin, dblYMax, dblYPixelSize;
	CString szFormat,szAxisYNM;

	int Totaltime;
	COLORREF crDot3;

	CHistData m_hist;
	
	
	float tan_anpha;

	CPoint min_pt,max_pt;

	

};


