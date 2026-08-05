
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrintFrame.h : header file
//
#define	WM_MY_PRINT			(WM_USER+1003)
#define	WM_BEGIN_PRINTING		(WM_USER+1004)
#define	WM_END_PRINTING			(WM_USER+1005)
#define PRINTMARGIN 2
#include "PrintView.h"


// CPrintFrame frame

class CPrintFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CPrintFrame)
public:
	CPrintFrame();           // protected constructor used by dynamic creation
	virtual ~CPrintFrame();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CPrintView	*m_pView;
	CDialog		*m_pCallerDlg;
	CWnd		*m_pWnd;

	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	afx_msg void OnDestroy();

};
