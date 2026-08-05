#pragma once


// CMeanFlt dialog

class CMeanFlt : public CDialog
{
	DECLARE_DYNAMIC(CMeanFlt)

public:
	CMeanFlt(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMeanFlt();

// Dialog Data
	enum { IDD = IDD_MEAN_FILTER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int m_windown;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();

};
