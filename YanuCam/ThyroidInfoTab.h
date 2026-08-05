#pragma once
#include "afxwin.h"


// CThyroidInfoTab dialog

class CThyroidInfoTab : public CWnd
{
	DECLARE_DYNAMIC(CThyroidInfoTab)

public:
	CThyroidInfoTab();   // standard constructor
	virtual ~CThyroidInfoTab();

	// Dialog Data
	//enum { IDD = IDD_THYROID_INFO_TAB };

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



	CEdit m_ctrl1,m_ctrl2,m_ctrl3,m_ctrl4,m_ctrl5; //control for series,technologist,reading physician, refering physician, organ
	CComboBox m_iso,m_iso_unit,m_pharm;
	CEdit m_iso_dose;
	CEdit m_inter_drug,m_inject_hour,m_inject_min,m_inject_sec,m_inter_dose;

	SH_Btn m_btn_update;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	CRect tempRect;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMove(int x, int y);
	void Draw_box(Graphics *G, CRect Rect);

	BOOL First;

	afx_msg void OnSelchange();
	void KeepStt();

};
