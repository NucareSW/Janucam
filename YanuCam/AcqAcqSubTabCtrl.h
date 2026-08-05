#pragma once
#include "afxwin.h"

// CAcqAcqSubTabCtrl dialog

class CAcqAcqSubTabCtrl : public CDialog
{
	DECLARE_DYNAMIC(CAcqAcqSubTabCtrl)

public:
	CAcqAcqSubTabCtrl(UINT nID, CWnd* pParent /*= NULL*/);    // standard constructor
	virtual ~CAcqAcqSubTabCtrl();

// Dialog Data
	enum { IDD = IDD_ACQ_ACQ_SUBTAB_CTRL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	CRect m_MainRect;

	LPSTREAM m_img_bg;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);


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

	BOOL first;
	virtual BOOL OnInitDialog();
	CDet1Grph m_CtrlData;
	CDrawROI drawROI1;

	CTextProgressCtrl m_progess1,m_progess2;
	COLORREF clrBarBg,clrBar;

	SH_Btn m_btn_start;
	SH_Btn m_btn_pause;
	SH_Btn m_btn_done;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);


};
