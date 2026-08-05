#pragma once

#include "ImgAnaDetailBG.h"

// CImgAnaDetail dialog

class CImgAnaDetail : public CDialog
{
	DECLARE_DYNAMIC(CImgAnaDetail)

public:
	CImgAnaDetail(CWnd* pParent = NULL);   // standard constructor
	virtual ~CImgAnaDetail();

// Dialog Data
	enum { IDD = IDD_IMAGE_ANA_DETAIL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()


public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);


	CRect m_MainRect;
	virtual BOOL OnInitDialog();


	afx_msg void OnClose();

	CImgAnaDetailBG m_ImgAnaDetailBG;	


	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
