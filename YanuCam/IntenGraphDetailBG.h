#pragma once


// CIntenGraphDetailBG

class CIntenGraphDetailBG : public CWnd
{
	DECLARE_DYNAMIC(CIntenGraphDetailBG)

public:
	CIntenGraphDetailBG();
	virtual ~CIntenGraphDetailBG();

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


	void ClearAll();

	/*
 	int **RectROI_Cnt;	
 	int **RectROI_Pixel;
 	int *RectROI_chck;		
 	int RectROI_Select;
 
 
 
 	int **CirROI_Cnt;	
 	int **CirROI_Pixel;
 	int *CirROI_chck;		
 	int CirROI_Select;
 
 	int **PolyROI_Cnt;	
 	int **PolyROI_Pixel;
 	int *PolyROI_chck;		
 	int PolyROI_Select;

	double *Rect_Color;
	double *Cir_Color;
	double *Poly_Color;

	*/
	COLORREF textclr;

	void DrawTitle(HDC hDC);

	void ReadData();

	void DrawROI_Infor(HDC hDC);


	//Cbutton

	SH_Btn m_btn_print;
	SH_Btn m_btn_saveimg;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

	BOOL m_MouseMove;

	//print function
	void Print(); 
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);

	double ratio;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	CComboBox m_ctrl_play;

	int Mod_Play;

	afx_msg void OnSelchange();

	CRect m_MainRect;

	CString Title_yaxis, Title_info;

	BOOL First_Ck;

	float *TotalCnt_roi,*Totalpixel_roi,*Max_roi,*Min_roi,*Avg_roi,*Var_roi,*Std_roi,*Median_roi,*Size_roi;
	float *m_data;

	float *ReadFile_Binary_1D(CString FileName,float *d,int Nocnt);

	double ReMaxYmax(float *d,int Nocnt);


	BOOL RectROI_Select;
	BOOL CirROI_Select;
	BOOL PolyROI_Select;

};


