#pragma once
#include "InsityData.h"

// CROIGrph

class CROIGrph : public CWnd
{
	DECLARE_DYNAMIC(CROIGrph)

public:
	CROIGrph();
	virtual ~CROIGrph();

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

	
	int nXDataSize;
	int m_RangeStart;
	double dblXIntv;
	double dblYDataSize, dblYCenter, dblYMin, dblYMax, dblYPixelSize;
	CString szFormat,szAxisYNM;


	int Totaltime;
	int nFrame;
	int TimeFrame;

	CInsityData m_IntenData;
	COLORREF crDot3;
	COLORREF crDot4;
	void DrawLine(HDC hDC, int x, int y);
	void DrawLine(HDC hDC, double x, double x2,int y, int y2);
	
	int nMaxCnt;
	ULONG Count_ROI;

// 	int ROICount_Rect[16];
// 	int NoPixelROI_Rect[16];
// 	//int TypeROI[50];
// 	int NoROI_Rect;
	void ClearAll();

	/*
	int RectROI_Cnt[16][4096];	
	int RectROI_Pixel[16][4096];
	int RectROI_chck[16];		
	int RectROI_Select;



	int CirROI_Cnt[16][4096];	
	int CirROI_Pixel[16][4096];
	int CirROI_chck[16];		
	int CirROI_Select;

	int PolyROI_Cnt[16][4096];	
	int PolyROI_Pixel[16][4096];
	int PolyROI_chck[16];		
	int PolyROI_Select;

	double Rect_Color[16];

	double Cir_Color[16];

	double Poly_Color[16];

	
	*/

	BOOL RectROI_Select;
	BOOL CirROI_Select;
	BOOL PolyROI_Select;


	double *TotalCnt_roi,*Totalpixel_roi,*Max_roi,*Min_roi,*Avg_roi,*Var_roi,*Std_roi,*Median_roi,*Size_roi;


};



