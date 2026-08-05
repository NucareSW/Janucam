/* 
		this class includes print function
		This function used in CWnd class
		Note: Only CView class support to print
		CDialog and CWnd dont support print fucntion

		Hung- Nucare 02.08.2013
*/


#pragma once
#include "HeadFoot.h"
#include "MarginNuc.h"
// CThyroidCpy dialog

class CThyroidCpy : public CWnd
{
	DECLARE_DYNAMIC(CThyroidCpy)

public:
	CThyroidCpy();   // standard constructor
	virtual ~CThyroidCpy();

// Dialog Data
	//enum { IDD = IDD_THYROID_CPPY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();

	CRect m_MainRect;
	CRect tempRect;
	afx_msg void OnMove(int x, int y);
	void Draw_box(Graphics *G, CRect Rect);
	
	LPSTREAM m_img_top_line,m_img_print_bg1,m_img_person,m_img_status2;

	CButton sumck;
	CButton imgck;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	afx_msg void OnBnSumInfor();
	afx_msg void OnBnImg();
	BOOL m_check1,m_check2;
	int ReValPrint(BOOL long1,BOOL img1);

	SH_Btn m_btn_header;
	SH_Btn m_btn_margin;
	SH_Btn m_btn_printset;
	SH_Btn m_btn_print;
	


	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);


	//print function
	void Print(); 
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	CFont       m_PrinterFont;     
	CString *ReHeadFont();
	//CString *ReadFileInput();

	int *ReMargin();
	void DrawLine(CDC *pDC, double x, double y,double x2, double y2);
	

	int ImgSign[4];
	int cntImg;
	void ReadDICOM();
	
	int nCols;
	int nRows;
	int CurrFrame;
	int SamPerPix,BitAlocate;
	int nFrameSize;
	int nBytesP;
	long nLength;
	int nFrame;
	CString RatFrame;

	unsigned short *pData;
	//void PlayFrame(CDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect);

	void DrawFrame(CDC *pDC,int index,CRect rect1);

	CString Int2String(int index);
	//void PlayFrame(CDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect);

};
