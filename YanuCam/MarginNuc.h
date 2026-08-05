#pragma once


// CMarginNuc dialog

class CMarginNuc : public CDialog
{
	DECLARE_DYNAMIC(CMarginNuc)

public:
	CMarginNuc(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMarginNuc();

	// Dialog Data
	enum { IDD = IDD_MARGIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int		iDown;
	int		iDx;
	int		iSx;
	int		iUp;
	void Update();
	COLORREF clrBg;

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	afx_msg void OnOk();
};
