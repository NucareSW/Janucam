#pragma once


// CMinFilt dialog

class CMinFilt : public CDialog
{
	DECLARE_DYNAMIC(CMinFilt)

public:
	CMinFilt(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMinFilt();

// Dialog Data
	enum { IDD = IDD_MIN_FILTER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int m_windown;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
