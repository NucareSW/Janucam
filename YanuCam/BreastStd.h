#pragma once
/*#include "ThyroidAna1.h"*/

// CThyroidStd dialog

class CBreastStd : public CDialog
{
	DECLARE_DYNAMIC(CBreastStd)

public:
	CBreastStd(CWnd* pParent = NULL);   // standard constructor
	virtual ~CBreastStd();

	// Dialog Data
	enum { IDD = IDD_NEW_BREAST_ACQ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	BOOL InitTabDialog();
	BOOL AddPagesToTabDialog();
	BOOL first;
	BOOL m_isFullScreen;
	LONG m_beforeStyle;
	CRect m_beforeRect;

	LPSTREAM m_img_menu_top;
	LPSTREAM m_img_menu_finish;
	LPSTREAM m_img_bg;


	SH_Btn m_btn_Info;
	SH_Btn m_btn_Acq;
	SH_Btn m_btn_Anal;
	SH_Btn m_btn_Print;


	afx_msg void OnSize(UINT nType, int cx, int cy);
	void Resize(int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	void OnBnClickedCancel();
	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);

	CButtonNC *Inpbtn,*Acqbtn,*Analysisbtn,*Hardcpybtn;
	CButtonPNG *lasbtn,*sttbtn;

	CButtonNC m_btn_Fullscreen;

	CThyroidCtrlTab *m_pTabDialog;
	CThyroidAcq *m_tabAcq;
	CThyroidAna1 *m_tabAnalysis;
	CThyroidCpy *m_tabHardcpy;	
	CThyroidInfor *m_tabInp;
	//LPSTREAM m_img_bg;
	CRect m_MainRect;
	//afx_msg void OnPaint();



	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	void FullScreen();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	BOOL First;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnClose();
};
