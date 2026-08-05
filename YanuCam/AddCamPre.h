#pragma once
#include "afxwin.h"


// CAddCamPre dialog

class CAddCamPre : public CDialog
{
	DECLARE_DYNAMIC(CAddCamPre)

public:
	CAddCamPre(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAddCamPre();

// Dialog Data
	enum { IDD = IDD_ADD_CAM_PRESET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void  OK1();
	afx_msg void Exit1();
	CEdit m_edit1;
	CEdit m_edit4;	
	CEdit m_edit_peak1;
 
};
