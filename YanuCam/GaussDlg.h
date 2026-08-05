#pragma once


// CGaussDlg dialog

class CGaussDlg : public CDialog
{
	DECLARE_DYNAMIC(CGaussDlg)

public:
	CGaussDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CGaussDlg();

// Dialog Data
	enum { IDD = IDD_GAUSS_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int m_sigma;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
