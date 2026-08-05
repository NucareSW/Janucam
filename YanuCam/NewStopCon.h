#pragma once
#include "afxwin.h"

// CNewStopCon dialog

class CNewStopCon : public CWnd
{
	DECLARE_DYNAMIC(CNewStopCon)

public:
	CNewStopCon();   // standard constructor
	virtual ~CNewStopCon();

	// Dialog Data
	//enum { IDD = IDD_THYROID_STOP_NEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	LPSTREAM m_img_bg,m_img_bg_bottom;
	CRect m_MainRect;
	LPSTREAM m_img_bg_bottomL;
	LPSTREAM m_img_bg_bottomR;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	SH_Btn m_btn_update;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);


	
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);


	BOOL First;
	


	CButton m_ctrlck1;
	CButton m_ctrlck2;
	CButton m_ctrlck3;
	CEdit m_ctrl4;
	CComboBox m_ctrl5;
	CEdit m_ctrl6;
	CComboBox m_ctrl7;
	BOOL m_check1,m_check2/*,m_check3*/;
	afx_msg void OnBnCheck1();
	afx_msg void OnBnCheck2();
	//afx_msg void OnBnCheck3();
	afx_msg void OnBnDet1();
	afx_msg void OnBnDet2();
	afx_msg void OnBnViewCount();
	afx_msg void OnBnViewDet1();
	afx_msg void OnBnViewDet2();
	CRect tempRect;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMove(int x, int y);

	CButton m_box_det1,m_box_det2;
	CButton m_box_view;
	CEdit m_name_view;

	CButton m_view_det1,m_view_det2;
	SH_Btn m_btn_Add,m_btn_Delete;
	CListCtrl m_list_det1,m_list_det2;
	int cnt_view_det1,cnt_view_det2;
	void InsertViewDet1();
	void InsertViewDet2();
	void Draw_box(Graphics *G, CRect Rect);
	BOOL FileWritingStop(CString FileName);
	void KeepStatus(); 
	

	afx_msg void OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult);

	CButton m_static_mode, m_dynamic_mode;
	CEdit m_Frame_time_box;

	afx_msg void OnBnStaticMode();
	afx_msg void OnBnDynamicMode();
	afx_msg void OnTimeFrameChange();




// 	COLORREF g_MyClrFgHi;
// 	COLORREF g_MyClrBgHi;
// 	COLORREF Colorlist;
// 	void EnableHighlighting(HWND hWnd, int row, bool bHighlight);
// 	bool IsRowSelected(HWND hWnd, int row);
// 	bool IsRowHighlighted(HWND hWnd, int row);

};
