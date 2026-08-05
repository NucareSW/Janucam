// AcqSubTabCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "AcqSubTabCtrl.h"


// CAcqSubTabCtrl dialog

IMPLEMENT_DYNAMIC(CAcqSubTabCtrl, CDialog)

CAcqSubTabCtrl::CAcqSubTabCtrl(UINT nID, CWnd* pParent /*=NULL*/)
	: CDialog(nID, pParent)
{
	m_nTotalPage = 0;
	clrBg=RGB(154,156,160);

}

CAcqSubTabCtrl::~CAcqSubTabCtrl()
{
}

void CAcqSubTabCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAcqSubTabCtrl, CDialog)
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CAcqSubTabCtrl message handlers
BOOL CAcqSubTabCtrl::AddPage(CDialog* pDialog, CButton* pButton)
{
	ASSERT (pDialog != NULL);
	ASSERT (pButton != NULL);

	//Add dialog to dialog map
	m_DialogMap.SetAt(m_nTotalPage, pDialog);

	//add button according to button map
	m_ButtonMap.SetAt(m_nTotalPage, pButton);

	//increase the total page
	m_nTotalPage ++;

	return TRUE;
}

void CAcqSubTabCtrl::InitPagesShow()
{
	InitButtonsShow();
	InitDialogShow();
}


///////////////////////////////////////////////////////////////
//show all the buttons
void CAcqSubTabCtrl::InitButtonsShow()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CButton* pButton = NULL;

		if(m_ButtonMap.Lookup(i, pButton)==FALSE)
			return;

		if(pButton != NULL)
			pButton->SetWindowPos(NULL, TABSUB_BTNONE_LC.x+(TABSUB_WIDTH+TABSUB_DIS)*i, TABSUB_BTNONE_LC.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
	
	
		delete [] pButton;
	}
}

///////////////////////////////////////////////////////////
//display the first dialog and hide all other dialog
//this is the default display of dialog tab
void CAcqSubTabCtrl::InitDialogShow()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CDialog* pDialog;

		m_DialogMap.Lookup(i, pDialog);

		if(pDialog == NULL)
		{
			return;
		}

		if(i==0)
		{
			pDialog->SetWindowPos(NULL, PosDlg.x, PosDlg.y, WidthDlg, HeightDlg, NULL/*SWP_NOZORDER*/);
			pDialog->ShowWindow(SW_SHOW);
		}
		else
			pDialog->SetWindowPos(NULL,  PosDlg.x, PosDlg.y, WidthDlg, HeightDlg, NULL/*SWP_NOZORDER*/);

	}
}

//////////////////////////////////////////////////////////////////
//Hide all the pages
void CAcqSubTabCtrl::HideAllPages()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CDialog* pDialog;
		m_DialogMap.Lookup(i, pDialog);

		pDialog->ShowWindow(SW_HIDE);

		delete []pDialog;
	}
}

BOOL CAcqSubTabCtrl::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(HIWORD(wParam)==BN_CLICKED)
	{
		for(int i = 0; i < m_nTotalPage; i ++)
		{
			CButton* pButton = NULL;
			m_ButtonMap.Lookup(i, pButton);

			if(pButton->m_hWnd==(HWND) lParam)
			{
				CDialog* pDialog;

				//get the current dilaog and display it
				if(m_DialogMap.Lookup(i, pDialog))
				{
					HideAllPages();
					pDialog->ShowWindow(SW_SHOW);
					return TRUE;
				}
			}

			delete []pButton;
		}
		return FALSE;
	}

	return CDialog::OnCommand(wParam, lParam);
}
BOOL CAcqSubTabCtrl::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	//  	CRect rect;
	//  	GetClientRect(&rect);
	//  	CBrush myBrush(clrBg); // Solid RED for instance
	//  	CBrush *pOld = pDC->SelectObject(&myBrush);
	//  	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	//  	pDC->SelectObject(pOld); // Have to restore old brush
	//  	return bRes;

	
	return TRUE;
}
