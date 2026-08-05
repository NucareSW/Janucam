#pragma once
#include "IntenGraphDetailBG.h"

// CIntenGraphDetail dialog

class CIntenGraphDetail : public CDialog
{
	DECLARE_DYNAMIC(CIntenGraphDetail)

public:
	CIntenGraphDetail(CWnd* pParent = NULL);   // standard constructor
	virtual ~CIntenGraphDetail();

// Dialog Data
	enum { IDD = IDD_INTENSITY_GRAPH_DETAIL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);


	CRect m_MainRect;
	virtual BOOL OnInitDialog();


	afx_msg void OnClose();

	CIntenGraphDetailBG m_bg;	

};
