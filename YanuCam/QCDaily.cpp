// QCDaily.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "QCDaily.h"
#include "MainFrm.h"


IMPLEMENT_DYNAMIC(CQCDaily, CDialog)

CQCDaily::CQCDaily(CWnd* pParent /*=NULL*/)
: CDialog(CQCDaily::IDD, pParent)
{
	first=TRUE;
	First=TRUE; //initialize to 

	m_isFullScreen = false;

	m_img_bg = GetPngResource(IDB_BG_STUDY);
	// 
	m_img_menu_top = GetPngResource(IDB_WORK_THYROID_ST1);
	m_img_menu_finish = GetPngResource(IDB_BTN_THYROID_LAST);
	m_img_bg = GetPngResource(IDB_BG_STUDY);

	m_performain=NULL;

}

CQCDaily::~CQCDaily()
{
	if(m_performain != NULL)
	{
		delete m_performain;
		m_performain = NULL;
	}


}

void CQCDaily::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CQCDaily, CDialog)
	ON_BN_CLICKED(IDCANCEL, &CQCDaily::OnBnClickedCancel)
	ON_BN_CLICKED(321, FullScreen)
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()	
END_MESSAGE_MAP()


// CQCDaily message handlers

void CQCDaily::OnPaint()
{
	CBufferDC dc(this);

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 


	SBitDraw(&dc,IDB_BG_INFOR,m_MainRect);

	_G->DrawImage(&Image(m_img_bg),0,0,m_MainRect.Width(),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_menu_top),0,0,Image(m_img_menu_top).GetWidth(),Image(m_img_menu_top).GetHeight());

	if (First==TRUE)
	{
		if(m_performain == NULL)
		{
			m_performain = new CQCCalDaily;
			if(m_performain->Create(NULL,NULL,WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,1211) == FALSE)
				return ; 

			//m_calimain->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
			m_performain->MoveWindow(CRect(0,0,m_MainRect.right,m_MainRect.bottom));
			m_performain->OnInitDialog();
			m_performain->RedrawWindow();
			m_performain->ShowWindow(SW_SHOW);

		}
		First=FALSE;
	}


	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}




void CQCDaily::FullScreen()
{
	if(m_isFullScreen == false){

		m_beforeStyle = ::GetWindowLong(this->m_hWnd, GWL_STYLE);
		GetWindowRect(&m_beforeRect);

		LONG style = ::GetWindowLong(this->m_hWnd, GWL_STYLE);
		::ShowWindow(this->m_hWnd, SW_MAXIMIZE);
		style = ::GetWindowLong(this->m_hWnd, GWL_STYLE);
		style &= ~(WS_DLGFRAME | WS_THICKFRAME);
		::SetWindowLong(this->m_hWnd, GWL_STYLE, style);
		int cx = GetSystemMetrics(SM_CXSCREEN);
		int cy = GetSystemMetrics(SM_CYSCREEN);
		::SetWindowPos(this->m_hWnd, HWND_TOPMOST, -1, -1, cx+3, cy+3, SWP_FRAMECHANGED);
		GetClientRect(&m_MainRect);
		m_isFullScreen = true;
	}
	else {

		LONG style;
		::ShowWindow(this->m_hWnd, SW_NORMAL);

		style = ::GetWindowLong(this->m_hWnd, GWL_STYLE);
		//style &= ~(WS_DLGFRAME | WS_THICKFRAME);
		::SetWindowLong(this->m_hWnd, GWL_STYLE, m_beforeStyle);
		GetClientRect(&m_MainRect);
		::SetWindowPos(this->m_hWnd, HWND_NOTOPMOST, m_beforeRect.left+1,m_beforeRect.top+1,m_beforeRect.Width()-3,m_beforeRect.Height()-3, SWP_FRAMECHANGED);
		this->SendMessage(WM_SIZING,m_beforeRect.Width(),m_beforeRect.Height()+2);
		m_isFullScreen = false;
	}


}
BOOL CQCDaily::OnInitDialog()
{	
	m_btn_Fullscreen.Create(IDB_BITMAP3,20-5,m_MainRect.bottom-49,this,321);
	m_btn_Fullscreen.SetPNG(GetPngResource(IDB_BTN_FULL_SCREEN),GetPngResource(IDB_BTN_FULL_SCREEN_ON));
	m_btn_Fullscreen.PNGmode(true);
	m_btn_Fullscreen.SetParent_bg_res(IDB_BG_INFOR);
	m_btn_Fullscreen.RedrawWindow();


	if(m_performain == NULL)
	{
		m_performain = new CQCCalDaily;
		if(m_performain->Create(NULL,NULL,WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,1211) == FALSE)
			return false; 

		//m_calimain->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
		m_performain->MoveWindow(CRect(0,0,m_MainRect.right,m_MainRect.bottom));
		m_performain->OnInitDialog();
		m_performain->RedrawWindow();
		m_performain->ShowWindow(SW_SHOW);
	}

	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

	// TODO: Add extra initialization here
	//InitTabDialog();
	first=FALSE;

	CPoint asd;
	asd.x = 75;
	asd.y = 70;
	return TRUE;
}


void CQCDaily::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType,cx,cy);
	if (first==FALSE)Resize(cx,cy);
	GetClientRect(&m_MainRect);
	if(m_btn_Fullscreen)m_btn_Fullscreen.MoveWindow(CRect(20,m_MainRect.bottom-49,64,m_MainRect.bottom-20));

	if(m_performain)m_performain->MoveWindow(CRect(0,0,m_MainRect.right,m_MainRect.bottom));

	// 	CRect rect;
	// 	rect = CRect(m_MainRect.Width()*0.05,m_MainRect.Height()*0.05,(m_MainRect.Width()*0.45), m_MainRect.bottom-400);
	// 	if(m_CtrlData) m_CtrlData.MoveWindow(rect);


	RedrawWindow();


}

void CQCDaily::Resize(int cx, int cy)
{
	CRect rect;
	GetClientRect(&rect);


}


//How to prevent a resizable window to be smaller than
void CQCDaily::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{

	lpMMI->ptMinTrackSize.x = 600;//because rect=(0,0,1040,691)
	lpMMI->ptMinTrackSize.y = 600;

	CDialog::OnGetMinMaxInfo(lpMMI);
}

HBRUSH CQCDaily::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;

}

BOOL CQCDaily::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}
BOOL CQCDaily::SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient)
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

void CQCDaily::OnBnClickedCancel()
{
	OnCancel();
	CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->ShowWindow(SW_RESTORE);

}



void CQCDaily::OnLButtonUp(UINT nFlags, CPoint point)
{

	CDialog::OnLButtonUp(nFlags, point);
}
