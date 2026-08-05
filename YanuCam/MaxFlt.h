#pragma once


// CMaxFlt dialog

class CMaxFlt : public CDialog
{
	DECLARE_DYNAMIC(CMaxFlt)

public:
	CMaxFlt(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMaxFlt();

// Dialog Data
	enum { IDD = IDD_MAX_FILTER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int m_windown;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();


};
