#pragma once


// CImgAnaDetailBG

class CImgAnaDetailBG : public CWnd
{
	DECLARE_DYNAMIC(CImgAnaDetailBG)

public:
	CImgAnaDetailBG();
	virtual ~CImgAnaDetailBG();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);

	CRect m_MainRect;
	CRect tempRect;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	CCompareROI m_Frame_graph1;

	CCompareROI1 m_Frame_graph2;

	//CCompareROI_graph ROIGrph;

	SH_Btn m_btn_save1,m_btn_cancel1;
	SH_Btn m_btn_reset1,m_btn_save_roi1;
	SH_Btn m_btn_reset2,m_btn_save_roi2;
	SH_Btn m_btn_load_roi1,m_btn_load_roi2;


	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	
	CRect m_RectFrame1,m_RectFrame2;
	void ClearAll();
	void ClearAll1();
	void ClearAll2();

	SH_Btn m_btn_rect1;
	SH_Btn m_btn_cir1;
	SH_Btn m_btn_polystart1;

	CRect Rect_Original;
	CRect m_RectDicom;

	SH_Btn m_btn_rect2;
	SH_Btn m_btn_cir2;
	SH_Btn m_btn_polystart2;


	SH_Btn m_btn_save2,m_btn_cancel2;
	SH_Btn m_btn_bg_cnt1,m_btn_bg_cnt2;


	//int Mode_Frm;
/*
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
*/

	void DrawInfor1(Graphics* _G );
	void DrawInfor2(Graphics* _G );

	double m_bg_cnt;
	double m_bg_cnt2;

	int Mode_Frm;
	SH_Btn m_btn_print;
	//SH_Btn m_btn_saveimg;

	//print function
	void Print(); 
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);	
	virtual void OnPrint_Onepage(CDC* pDC, CPrintInfo* pInfo);

	void DrawROI_Infor_Print_Onpage(HDC hDC,CRect rect,double ratio);
	void DrawROI_Infor_Print_Onpage1(HDC hDC,CRect rect,double ratio);

	BOOL m_bg_cnt_flg1;
	BOOL m_bg_cnt_flg2;


// 	SH_Btn m_gray_in, m_gray_out,m_gray_ctrl;
// 	LPSTREAM m_img_GrayIcon;

// 	SH_Btn m_gray_in2, m_gray_out2,m_gray_ctrl2;
// 	LPSTREAM m_img_GrayIcon2;
	
// 	void GrayUpdate_MouseMove(CPoint point);
// 
// 	void GrayUpdate_MouseMove2(CPoint point);

	//BOOL Mou_Drag_Gray_Ctrl,Mou_Drag_Gray_Ctrl2;

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

	int GrayIndx;

// 	void GrayContrl(CPoint point);
// 	
// 	void GrayContrl2(CPoint point);


	void LoadROI_Frame1(CString name1);
	
	void LoadROI_Frame2(CString name1);

	CString DBdir;


	//update information
	double TotalCnt_roi1,Totalpixel_roi1,Max_roi1,Min_roi1,Avg_roi1,Var_roi1,Std_roi1,Median_roi1,Size_roi1;

	double TotalCnt_roi2,Totalpixel_roi2,Max_roi2,Min_roi2,Avg_roi2,Var_roi2,Std_roi2,Median_roi2,Size_roi2;

	BOOL COPY_FLG;

	LPSTREAM m_img_ZoomIcon;
	SH_Btn m_zoom_in,m_zoom_out,m_zoom_ctrl;

	LPSTREAM m_img_ZoomIcon2;
	SH_Btn m_zoom_in2,m_zoom_out2,m_zoom_ctrl2;

	BOOL Mou_Drag_Zoo_Ctrl,Mou_Drag_Zoo_Ctrl2;

// 
// 	void ZoomContrl(CPoint point);
// 	void ZoomUpdate_MouseMove(CPoint point);

	int MaxZoo,MinZoo;

	CString PerCap;
	int Percnt;
		
	CButton m_btn_det1,m_btn_det2;

	void OnBnDet1();
	void OnBnDet2();

	BOOL m_dual_play;


	//add colormap and filter
	SH_Btn m_btn_clr_map;
	SH_Btn m_btn_filters;
	SH_Btn m_btn_save_jpeg1;	

	void ZoomUpdate_MouseMove(CPoint point);
	BOOL ZoomContrl(CPoint point);

	CClrBk_Frm1 *m_pmodeless;

	int Pre_Filter,Curr_Filter;

	afx_msg void Gauss_Filter();
	afx_msg void Median_Filter();
	afx_msg void Mean_Filter();
	afx_msg void Max_Filter();
	afx_msg void Min_Filter();
	afx_msg void None_Filter();

	//Lbuttonup
	void LoadImg1_LButtonup(CPoint point);
	void LoadROI1_LButtonup(CPoint point);
	void Reset1_LButtonup(CPoint point);
	void SaveROI1_LButtonup(CPoint point);
	void Delete1_LButtonup(CPoint point);
	void ROIRect1_LButtonup(CPoint point);
	void ROICir1_LButtonup(CPoint point);
	void ROIPoly1_LButtonup(CPoint point);
	void ClrMap1_LButtonup(CPoint point);
	void Flt1_LButtonup(CPoint point);
	void SaveJpeg1_LButtonup(CPoint point);

	void PrintBtn(CPoint point);
	//button 2
	SH_Btn m_btn_clr_map2;
	SH_Btn m_btn_filters2;
	SH_Btn m_btn_save_jpeg2;

	void ZoomUpdate_MouseMove2(CPoint point);
	BOOL ZoomContrl2(CPoint point);
	CRect m_RectDicom2;

	void LoadImg2_LButtonup(CPoint point);
	void LoadROI2_LButtonup(CPoint point);
	void Reset2_LButtonup(CPoint point);
	void SaveROI2_LButtonup(CPoint point);
	void Delete2_LButtonup(CPoint point);
	void ROIRect2_LButtonup(CPoint point);
	void ROICir2_LButtonup(CPoint point);
	void ROIPoly2_LButtonup(CPoint point);
	void ClrMap2_LButtonup(CPoint point);
	void Flt2_LButtonup(CPoint point);
	void SaveJpeg2_LButtonup(CPoint point);
	
	CString PerCap2;
	int Percnt2;

	CClrBk_Frm2 *m_pmodeless2;

	afx_msg void Gauss_Filter2();
	afx_msg void Median_Filter2();
	afx_msg void Mean_Filter2();
	afx_msg void Max_Filter2();
	afx_msg void Min_Filter2();
	afx_msg void None_Filter2();

	int Pre_Filter2,Curr_Filter2;

};


