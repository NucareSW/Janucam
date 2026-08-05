#pragma once


// CClrBk_Frm2_Frm2

class CClrBk_Frm2 : public CDialog
{
	DECLARE_DYNAMIC(CClrBk_Frm2)

public:
	CClrBk_Frm2(CWnd* pParent /*= NULL*/);   // standard constructor
	virtual ~CClrBk_Frm2();

	// Dialog Data
	enum { IDD = IDD_COLOR_THRESHOLD1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
protected:
	virtual void PostNcDestroy();

protected:
	virtual void OnCancel();

public:
	CWnd* m_pParent;
	virtual BOOL OnInitDialog();

	CColorCtrl_Frm2 clr_wnd;
	afx_msg void OnSize(UINT nType, int cx, int cy);

	CRect m_MainRect;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	double m_dis[255]; //distribution for draw


	//int TypeParent;
};
