#pragma once


// CGetWorkList dialog

class CGetWorkList : public CDialog
{
	DECLARE_DYNAMIC(CGetWorkList)

public:
	CGetWorkList(CWnd* pParent = NULL);   // standard constructor
	virtual ~CGetWorkList();

// Dialog Data
	enum { IDD = IDD_GET_SCHEDULE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	COleDateTime m_date;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	virtual BOOL OnInitDialog();
};
