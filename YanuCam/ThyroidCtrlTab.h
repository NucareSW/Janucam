#pragma once
#include "TabConstant.h"

// CThyroidCtrl dialog

class CThyroidCtrlTab : public CDialog
{
	DECLARE_DYNAMIC(CThyroidCtrlTab)

public:
	CThyroidCtrlTab(UINT nID, CWnd* pParent /*= NULL*/);   // standard constructor
	virtual ~CThyroidCtrlTab();

// Dialog Data
	enum { IDD = IDD_THYROID_CTRL_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	BOOL AddPage(CDialog* pDialog, CButton* pButton);
	void InitPagesShow();
	void InitButtonsShow();
	void InitDialogShow();

	void HideAllPages();
	int m_nTotalPage;
	CMap<int, int&, CDialog*, CDialog*> m_DialogMap;
	CMap<int, int&, CButton*, CButton*> m_ButtonMap;

	CPoint PosDlg;
	int WidthDlg,HeightDlg;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	COLORREF clrBg;

	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	LPARAM lprmtmp;
	CRect m_MainRect;
	LPSTREAM m_img_bg;
	afx_msg void OnPaint();


};
