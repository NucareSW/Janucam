#pragma once


// CThyroidSumTab dialog

class CThyroidSumTab : public CWnd
{
	DECLARE_DYNAMIC(CThyroidSumTab)

public:
	CThyroidSumTab();   // standard constructor
	virtual ~CThyroidSumTab();

// Dialog Data
	//enum { IDD = IDD_THYROID_SUM_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	LPSTREAM m_img_bg;
	LPSTREAM m_img_bg_bottom;
	LPSTREAM m_img_bg_bottomL;
	LPSTREAM m_img_bg_bottomR;
	CRect m_MainRect;

	CRect tempRect;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMove(int x, int y);

	CString m_inforpatient[7];
	void ReadFileInput();
	BOOL SgnStop,SgnInfor,SgnPara;
	BOOL FirstSign(CString FileName);
	CString m_stringInfor[5],m_StringCamPara[5],m_stringstop1[3];
	void OpenFileName(CString FileName);
	
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	SH_Btn m_btn_update;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};
