#pragma once
#include "afxwin.h"


// CThyroidParaTab dialog

class CThyroidParaTab : public CWnd
{
	DECLARE_DYNAMIC(CThyroidParaTab)

public:
	CThyroidParaTab();   // standard constructor
	virtual ~CThyroidParaTab();

	// Dialog Data
	//enum { IDD = IDD_THYROID_PARA_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	LPSTREAM m_img_bg,m_img_bg_bottom;
	LPSTREAM m_img_bg_bottomL;
	LPSTREAM m_img_bg_bottomR;
	CRect m_MainRect;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	SH_Btn m_btn_update;
/*	SH_Btn m_btn_vericam;*/
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);


	CComboBox m_ctrl1,m_ctrl2,m_ctrl3,m_ctrl4,m_ctrl5;



	
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMove(int x, int y);
	CRect tempRect;
	void SetDropDownHeight(CComboBox* pMyComboBox, int itemsToShow);
	CButton m_uni_ck;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	void Draw_box(Graphics *G, CRect Rect);
	afx_msg void OnCheckUniform();
	void CamPreFrmDB();
	void KeepStt();


	CButton usb_method;
	CButton enthernet_method;

	afx_msg void ONBTN_USBCK();
	afx_msg void ONBTN_ETHERNETCK();
	BOOL m_check1,m_check2;


	CIPAddressCtrl m_ipaddress;
	CEdit m_port;

	void ReadIPandPort();
	CString IP_adress;
	CString IP_Port;
	int RevMethod;

	CString m_StringCamPara[5];
	

};
