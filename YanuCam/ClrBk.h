#pragma once


// CClrBk dialog

class CClrBk : public CDialog
{
	DECLARE_DYNAMIC(CClrBk)

public:
	CClrBk(CWnd* pParent /*= NULL*/);   // standard constructor
	virtual ~CClrBk();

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
	
	CColorCtrl clr_wnd;
	afx_msg void OnSize(UINT nType, int cx, int cy);

	CRect m_MainRect;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	double m_dis[255]; //distribution for draw


	//int TypeParent;
};
