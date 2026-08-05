#pragma once
#include "TabConstant.h"


// CAcqSubTabCtrl dialog

class CAcqSubTabCtrl : public CDialog
{
	DECLARE_DYNAMIC(CAcqSubTabCtrl)

public:
	CAcqSubTabCtrl(UINT nID, CWnd* pParent /*= NULL*/);    // standard constructor
	virtual ~CAcqSubTabCtrl();

// Dialog Data
	enum { IDD = IDD_ACQ_SUBTAB_CTRL };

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
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	COLORREF clrBg;
};
