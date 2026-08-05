#pragma once
#include "AddCamPre.h"

// CAnalyzerSubTab dialog

class CAnalyzerSubTab : public CWnd
{
	DECLARE_DYNAMIC(CAnalyzerSubTab)

public:
	CAnalyzerSubTab();   // standard constructor
	virtual ~CAnalyzerSubTab();

// Dialog Data
	enum { IDD = IDD_THYROID_ACQ_ANALYZER_SUBTAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()


public:

	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void Draw_box(Graphics *G, CRect Rect);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	CRect m_MainRect;
	CRect tempRect;
	LPSTREAM m_img_bg,m_img_bg_bottom;
	LPSTREAM m_img_bg_bottomL;
	LPSTREAM m_img_bg_bottomR;

	CComboBox m_cam_preset;
	CButton m_btn_det1,m_btn_det2;
	CListCtrl m_det_ctrl;
	CListCtrl m_wndow_iso;
	SH_Btn m_btn_Add,m_btn_Delete;

	afx_msg void OnSelchange();
	void CamPreFrmDB();
	void OnBnDet1();
	void OnBnDet2();
	SH_Btn m_btn_update;
	void KeepStt();

	
};
