#pragma once

#include "SeriesImgBG.h"
// CSelectimgDlg dialog

class CSelectimgDlg : public CDialog
{
	DECLARE_DYNAMIC(CSelectimgDlg)

public:
	CSelectimgDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CSelectimgDlg();

// Dialog Data
	enum { IDD = IDD_IMAGE_SELECT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	
	CRect m_MainRect;
	virtual BOOL OnInitDialog();

	
	afx_msg void OnClose();


	CSeriesImgBG m_series_bg;	
};
