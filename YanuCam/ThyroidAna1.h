#pragma once
/* Hung-22.02
This is new version of ThyroidAna
*/
#include "IntenGraphDetail.h"
#include "ImgAnaDetail.h"

// CThyroidAna1

class CThyroidAna1 : public CWnd
{
	DECLARE_DYNAMIC(CThyroidAna1)

public:
	CThyroidAna1();   // standard constructor
	virtual ~CThyroidAna1();
	//enum { IDD = IDD_THYROID_ANA_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX); 
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);

	CRect m_MainRect;
	CRect tempRect;
	void Draw_box(Graphics *G, CRect Rect);

	LPSTREAM m_img_TopLine;


	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	CDisSeriImgGrph DisGraph;

	CAnaROI ROIAna;
	CROIGrph ROIGrph;
	CHistGrph HistGrwnd;
	//CColorBar Barwnd;

	CIntenGraphDetail Inten_detail_grph;	
	CImgAnaDetail ImgAnaDetail_grph;



	void LoadDICOM(int index);

	CRect m_RectDicom;
	int AngRota;


	//button for controlling
	SH_Btn m_btn_start;
	SH_Btn m_btn_pause;
	SH_Btn m_btn_done;
	SH_Btn m_btn_rotate;
	SH_Btn m_zoom_in,m_zoom_out,m_zoom_ctrl;	
	SH_Btn m_btn_rect;
	SH_Btn m_btn_cir;
	SH_Btn m_btn_polystart,m_btn_polyend;
	SH_Btn m_btn_reset;
	SH_Btn m_btn_clr_map;
	SH_Btn m_btn_filters;
	SH_Btn m_btn_saveimg;
	SH_Btn m_btn_saveimg_jpg;


	LPSTREAM m_img_ZoomIcon;
	LPSTREAM m_img_GrayScale;
	LPSTREAM m_img_GrayIcon;

	CRect m_rect_percnt;
	int GrayIndx;
	double Contrst_ratio;

	//control by keyboard
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);


	BOOL START_FLG,STOP_FLG,RESET_FLG;
	static UINT PlayFrame(LPVOID pParam);
	int CurrFrame;
	CRect m_rect_plan;
	CString PerCap;
	int Percnt;
	BOOL ZoomContrl(CPoint point);
	void ZoomUpdate_MouseMove(CPoint point);
	int MaxZoo,MinZoo;
	BOOL Mou_Drag_Zoo_Ctrl;


	afx_msg void Gauss_Filter();
	afx_msg void Median_Filter();
	afx_msg void Mean_Filter();
	afx_msg void Max_Filter();
	afx_msg void Min_Filter();
	afx_msg void None_Filter();

	int Pre_Clrmap,Curr_Clrmap;
	int Pre_Filter,Curr_Filter;
	
	void Reset_Zoom_Bright_Contrast();


	CRect Rect_Original;
	BOOL first1;


	SH_Btn m_btn_graph_detail;
	SH_Btn m_btn_img_comparison;

	int Tab_stt;
	


	int R_low,G_low,B_low;
	int R_high,G_high,B_high;	

	CString Color_mode;

	CClrBk *m_pmodeless;



};


