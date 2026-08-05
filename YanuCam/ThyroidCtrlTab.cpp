// ThyroidCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidCtrlTab.h"


// CThyroidCtrl dialog

IMPLEMENT_DYNAMIC(CThyroidCtrlTab, CDialog)

CThyroidCtrlTab::CThyroidCtrlTab(UINT nID, CWnd* pParent /*=NULL*/)
	: CDialog(nID, pParent)
{
	m_nTotalPage = 0;
	clrBg=RGB(79,79,79);
	m_img_bg = GetPngResource(IDB_BG_STUDY);
}

CThyroidCtrlTab::~CThyroidCtrlTab()
{
}

void CThyroidCtrlTab::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CThyroidCtrlTab, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CThyroidCtrlTab::OnPaint()
{
	USES_CONVERSION;

	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here



	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가


	//-------------------------------------------------------------------------------------
	_G->DrawImage(&Image(m_img_bg),0,0,m_MainRect.Width(),m_MainRect.Height());


	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}

// CThyroidCtrl message handlers
BOOL CThyroidCtrlTab::AddPage(CDialog* pDialog, CButton* pButton)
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

void CThyroidCtrlTab::InitPagesShow()
{
	InitButtonsShow();
	InitDialogShow();
}


///////////////////////////////////////////////////////////////
//show all the buttons
void CThyroidCtrlTab::InitButtonsShow()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CButton* pButton = NULL;

		if(m_ButtonMap.Lookup(i, pButton)==FALSE)
			return;

		if(pButton != NULL)
			pButton->SetWindowPos(NULL, BTNONE_LOCATION.x, BTNONE_LOCATION.y+(BUTTON_HEIGHT+DIS_BTN)*i, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
	}
}

///////////////////////////////////////////////////////////
//display the first dialog and hide all other dialog
//this is the default display of dialog tab
void CThyroidCtrlTab::InitDialogShow()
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
void CThyroidCtrlTab::HideAllPages()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CDialog* pDialog;
		m_DialogMap.Lookup(i, pDialog);

		pDialog->ShowWindow(SW_HIDE);
	}
}

BOOL CThyroidCtrlTab::OnCommand(WPARAM wParam, LPARAM lParam) 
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
					lprmtmp=lParam;
					HideAllPages();
					pDialog->ShowWindow(SW_SHOW);
					return TRUE;
				}
			}
		}
		return FALSE;
	}

	return CDialog::OnCommand(wParam, lParam);
}

HBRUSH CThyroidCtrlTab::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);


	return hbr;
}

BOOL CThyroidCtrlTab::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnEraseBkgnd(pDC);

 	return TRUE;

}
BOOL CThyroidCtrlTab::SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient)
{
	CBitmap* m_bitmap;
	m_bitmap=new CBitmap();
	m_bitmap->LoadBitmap(nIDResource);
	if(!m_bitmap->m_hObject)
		return true;
	CRect rect;
	GetClientRect(&rect);
	CDC dc;
	dc.CreateCompatibleDC(pDC);    
	dc.SelectObject(m_bitmap);
	//int bmw, bmh ;
	BITMAP bmap;
	m_bitmap->GetBitmap(&bmap);
	int bmw, bmh ;
	bmw = bmap.bmWidth;
	bmh = bmap.bmHeight;

	pDC->SetStretchBltMode(COLORONCOLOR);
	//pDC->BitBlt(rectclient.left,rectclient.top,rectclient.right,rectclient.bottom,&dc,0,0,SRCCOPY);

	pDC->StretchBlt(rectclient.left,rectclient.top,rectclient.right,rectclient.bottom,&dc,0,0,bmw,bmh,SRCCOPY);


	return TRUE;
}
void CThyroidCtrlTab::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	RedrawWindow();
	

}
