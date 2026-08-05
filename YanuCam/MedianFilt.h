#pragma once


// CMedianFilt dialog

class CMedianFilt : public CDialog
{
	DECLARE_DYNAMIC(CMedianFilt)

public:
	CMedianFilt(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMedianFilt();

// Dialog Data
	enum { IDD = IDD_MEDIAN_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int m_windown;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();

};
