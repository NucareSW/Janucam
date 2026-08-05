#pragma once
#include "QCCal.h"

// CQC dialog
class CQC : public CDialog
{
	DECLARE_DYNAMIC(CQC)

public:
	CQC(CWnd* pParent = NULL);   // standard constructor
	virtual ~CQC();

	// Dialog Data
	enum { IDD = IDD_QC_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();


	BOOL first;
	BOOL m_isFullScreen;
	LONG m_beforeStyle;
	CRect m_beforeRect;

	LPSTREAM m_img_menu_top;
	LPSTREAM m_img_menu_finish;
	LPSTREAM m_img_bg;

	afx_msg void OnSize(UINT nType, int cx, int cy);
	void Resize(int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	void OnBnClickedCancel();
	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);




	CButtonNC m_btn_Fullscreen;

	CRect m_MainRect;
	CRect tempRect;
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void FullScreen();
	BOOL First;

public:
	CQCCal *m_performain;

};
