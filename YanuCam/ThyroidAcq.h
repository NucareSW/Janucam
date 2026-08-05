#pragma once
#include "AcqDisp.h"
#include "AcqSubTab.h"
/*#include "AcqSubTabCtrl.h"*/

// CThyroidAcq dialog

class CThyroidAcq : public CWnd
{
	DECLARE_DYNAMIC(CThyroidAcq)

public:
	CThyroidAcq();   // standard constructor
	virtual ~CThyroidAcq();

// Dialog Data
	//enum { IDD = IDD_THYROID_ACQ_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CRect m_MainRect;
	CRect tempRect;
	CRect m_img_Bar;

	LPSTREAM m_img_bg,m_img_top_line,tabbtn,distab;

	SH_Btn m_Tab_acq;
	SH_Btn m_Tab_dis;


	afx_msg void OnPaint();

public:
	CAcqSubTab *m_acqTab;
	CAcqDisp *m_disTab;
	/*CAcqSubTabCtrl *m_pTabDialog;*/


	afx_msg BOOL OnInitDialog();
	BOOL InitTabDialog();
	BOOL AddPagesToTabDialog();
	BOOL bOk;
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void Resize(int cx, int cy);
	BOOL first,First;

	//prevent resize smaller
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	CButtonNC *acqbtn1,*disbtn1;


	afx_msg void OnMove(int x, int y);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	
};
