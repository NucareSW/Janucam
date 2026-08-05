#pragma once
#include "InsityData.h"

// CCompareROI_graph

class CCompareROI_graph : public CWnd
{
	DECLARE_DYNAMIC(CCompareROI_graph)

public:
	CCompareROI_graph();
	virtual ~CCompareROI_graph();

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
	void DrawData2(HDC hDC);

	int nXDataSize;
	int m_RangeStart;
	double dblXIntv;
	double dblYDataSize, dblYCenter, dblYMin, dblYMax, dblYPixelSize;
	CString szFormat,szAxisYNM;


	int Totaltime;
	int nFrame;
	int TimeFrame;

	CInsityData m_IntenData;
	COLORREF crDot3,textclr;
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

	int *RectROI_Cnt;	
	int *RectROI_Pixel;
	int *RectROI_chck;		
	int RectROI_Select;



	int *CirROI_Cnt;	
	int *CirROI_Pixel;
	int *CirROI_chck;		
	int CirROI_Select;


	int *PolyROI_Cnt;	
	int *PolyROI_Pixel;
	int *PolyROI_chck;		
	int PolyROI_Select;

	double *Rect_Color;
	double *Cir_Color;
	double *Poly_Color;


	//graph2
	int *RectROI_Cnt2;	
	int *RectROI_Pixel2;
	int *RectROI_chck2;		
	int RectROI_Select2;

	int *CirROI_Cnt2;	
	int *CirROI_Pixel2;
	int *CirROI_chck2;		
	int CirROI_Select2;


	int *PolyROI_Cnt2;	
	int *PolyROI_Pixel2;
	int *PolyROI_chck2;		
	int PolyROI_Select2;

	double *Rect_Color2;
	double *Cir_Color2;
	double *Poly_Color2;




	int ck1;

	int Mode_Frm;

};



