#pragma once
#include "FontNuc.h"
#include "afxwin.h"

// CHeadFoot dialog

class CHeadFoot : public CDialog
{
	DECLARE_DYNAMIC(CHeadFoot)

public:
	CHeadFoot(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHeadFoot();

// Dialog Data
	enum { IDD = IDD_HEAD_FOOT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()



	virtual BOOL OnInitDialog();
public:
	void Update();
	CString csFtHead;
	CString csFtFoot;
	CString csFtPrint;
	int iFtHead;
	int iFtFoot;
	int iFtPrint;

	CComboBox	wndCbSzHead;
	CComboBox	wndCbSzFooter;
	CComboBox	wndCbSzCorpo;
	CFontNuc	wndCbHead;
	CFontNuc	wndCbFooter;
	CFontNuc	wndCbCorpo;
	CString	csFooter;
	CString	csHead;
	CString	csPage;
	COLORREF clrBg;

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CString Fhead;
	afx_msg void OnBnClickedOk();
	CString Shead;
	CString FCont;
	CString SCont;
	CString FFoot;
	CString SFoot;
	CEdit m_ctrl_editheader;
	CEdit m_ctrl_editcontent;
	CEdit m_ctrl_editfooter1;
};
