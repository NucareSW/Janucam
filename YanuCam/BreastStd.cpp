// ThyroidStd.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "YanuCamDoc.h"
#include "BreastStd.h"
#include "MainFrm.h"

// CThyroidStd dialog

IMPLEMENT_DYNAMIC(CBreastStd, CDialog)

CBreastStd::CBreastStd(CWnd* pParent /*=NULL*/)
: CDialog(CBreastStd::IDD, pParent)
{	
	First=TRUE;
	first=TRUE;
	//	m_pTabDialog=NULL;
	m_isFullScreen = false;

	Inpbtn = NULL;
	Acqbtn = NULL;
	Analysisbtn = NULL;
	Hardcpybtn = NULL;
	lasbtn=NULL;
	sttbtn=NULL;

	m_tabInp=FALSE;
	m_tabAcq = NULL;
	m_tabAnalysis= NULL;
	m_tabHardcpy = NULL;
	//m_img_bg = GetPngResource(IDB_BG_STUDY);

	m_img_menu_top = GetPngResource(IDB_WORK_THYROID_ST1);
	m_img_menu_finish = GetPngResource(IDB_BTN_THYROID_LAST);
	m_img_bg = GetPngResource(IDB_BG_STUDY);

	m_btn_Info.IsMouse_on= false;
	m_btn_Info.IsMouse_Clicked= false;
	m_btn_Info.Img_bg = GetPngResource(IDB_INFOR_THYROID_ST1);
	m_btn_Info.Img_Mouse_On = GetPngResource(IDB_INFOR_THYROID_ST2);
	m_btn_Info.Img_now = m_btn_Info.Img_bg;
	m_btn_Info.rect = CRect(0,Image(m_img_menu_top).GetHeight() , Image(m_btn_Info.Img_now).GetWidth(), Image(m_img_menu_top).GetHeight()+Image(m_btn_Info.Img_now).GetHeight());

	m_btn_Acq.IsMouse_on= false;
	m_btn_Acq.IsMouse_Clicked= false;
	m_btn_Acq.Img_bg = GetPngResource(IDB_ACQ_THYROID_ST1);
	m_btn_Acq.Img_Mouse_On = GetPngResource(IDB_ACQ_THYROID_ST2);
	m_btn_Acq.Img_now = m_btn_Acq.Img_bg;
	m_btn_Acq.rect = CRect(0, Image(m_img_menu_top).GetHeight()+43, Image(m_btn_Info.Img_now).GetWidth(), Image(m_img_menu_top).GetHeight()+Image(m_btn_Acq.Img_now).GetHeight()+43);

	m_btn_Anal.IsMouse_on= false;
	m_btn_Anal.IsMouse_Clicked= false;
	m_btn_Anal.Img_bg = GetPngResource(IDB_ANA_THYROID_PNG1);
	m_btn_Anal.Img_Mouse_On = GetPngResource(IDB_ANA_THYROID_PNG2);
	m_btn_Anal.Img_now = m_btn_Anal.Img_bg;
	m_btn_Anal.rect = CRect(0, Image(m_img_menu_top).GetHeight()+86 , Image(m_btn_Anal.Img_now).GetWidth(), Image(m_img_menu_top).GetHeight()+Image(m_btn_Anal.Img_now).GetHeight()+86);

	m_btn_Print.IsMouse_on= false;
	m_btn_Print.IsMouse_Clicked= false;
	m_btn_Print.Img_bg = GetPngResource(IDB_PRINT_THYROID_ST1);
	m_btn_Print.Img_Mouse_On = GetPngResource(IDB_PRINT_THYROID_ST2);
	m_btn_Print.Img_now = m_btn_Print.Img_bg;
	m_btn_Print.rect = CRect(0, Image(m_img_menu_top).GetHeight()+129 , Image(m_btn_Print.Img_now).GetWidth(), Image(m_img_menu_top).GetHeight()+Image(m_btn_Print.Img_now).GetHeight()+129);
}

CBreastStd::~CBreastStd()
{
	if(Inpbtn != NULL)
	{
		delete Inpbtn;
		Inpbtn = NULL;
	}

	if(Acqbtn != NULL)
	{
		delete Acqbtn;
		Acqbtn = NULL;
	}

	if(Analysisbtn != NULL)
	{
		delete Analysisbtn;
		Analysisbtn = NULL;
	}

	if(Hardcpybtn != NULL)
	{
		delete Hardcpybtn;
		Hardcpybtn = NULL;
	}

	if(lasbtn != NULL)
	{
		delete lasbtn;
		lasbtn = NULL;
	}
	// 
	if(sttbtn != NULL)
	{
		delete sttbtn;
		sttbtn = NULL;
	}


	if(m_tabInp != NULL)
	{
		delete m_tabInp;
		m_tabInp = NULL;
	}
	if(m_tabAcq != NULL)
	{
		delete m_tabAcq;
		m_tabAcq = NULL;
	}

	if(m_tabAnalysis != NULL)
	{
		delete m_tabAnalysis;
		m_tabAnalysis = NULL;
	}

	if(m_tabHardcpy != NULL)
	{
		delete m_tabHardcpy;
		m_tabHardcpy = NULL;
	}


}

void CBreastStd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CBreastStd, CDialog)
	ON_BN_CLICKED(IDCANCEL, &CBreastStd::OnBnClickedCancel)
	ON_BN_CLICKED(321, FullScreen)
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_DRAWITEM()
	ON_WM_PAINT()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CThyroidStd message handlers
void CBreastStd::FullScreen()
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
		//if(m_tabAcq)m_tabAcq->RedrawWindow();
		//this->MoveWindow(CRect(0,0,800,500));

		m_isFullScreen = false;
	}
	//this->SendMessage(WM_SIZE);
	//this->SendMessage(WM_SIZING);

}
BOOL CBreastStd::OnInitDialog()
{	
	m_btn_Fullscreen.Create(IDB_BITMAP3,20,m_MainRect.bottom-49,this,321);
	m_btn_Fullscreen.SetPNG(GetPngResource(IDB_BTN_FULL_SCREEN),GetPngResource(IDB_BTN_FULL_SCREEN_ON));
	m_btn_Fullscreen.PNGmode(true);
	m_btn_Fullscreen.SetParent_bg_res(IDB_BG_INFOR);
	m_btn_Fullscreen.RedrawWindow();

	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

	// TODO: Add extra initialization here
	InitTabDialog();
	first=FALSE;

	CPoint asd;
	asd.x = 75;
	asd.y = 70;
	//OnLButtonUp(0,asd);
	return TRUE;
}

BOOL CBreastStd::InitTabDialog()
{	
	return TRUE;

}
BOOL CBreastStd::AddPagesToTabDialog()
{	



	return TRUE;

}
void CBreastStd::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType,cx,cy);
	if (first==FALSE)Resize(cx,cy);
	GetClientRect(&m_MainRect);

	if(m_tabInp != NULL){m_tabInp->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
	m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
	}

	if(m_tabAcq != NULL) m_tabAcq->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));

	if(m_tabAnalysis != NULL) m_tabAnalysis->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));

	if (m_tabHardcpy !=NULL) m_tabHardcpy->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));


	if(m_btn_Fullscreen)m_btn_Fullscreen.MoveWindow(CRect(20,m_MainRect.bottom-49,64,m_MainRect.bottom-20));

	RedrawWindow();


}

void CBreastStd::Resize(int cx, int cy)
{
	CRect rect;
	GetClientRect(&rect);


}


//How to prevent a resizable window to be smaller than
void CBreastStd::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	// TODO: Add your message handler code here and/or call default
	// set the minimum tracking width
	// and the minimum tracking height of the window

	lpMMI->ptMinTrackSize.x = 600;//because rect=(0,0,1040,691)
	lpMMI->ptMinTrackSize.y = 600;

	CDialog::OnGetMinMaxInfo(lpMMI);
}

HBRUSH CBreastStd::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;

}

BOOL CBreastStd::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}
BOOL CBreastStd::SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient)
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

void CBreastStd::OnBnClickedCancel()
{
	OnCancel();
	CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->ShowWindow(SW_RESTORE);

}

void CBreastStd::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: Add your message handler code here and/or call default

	CDialog::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

void CBreastStd::OnPaint()
{
	CBufferDC dc(this);

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	//_G->SetTextRenderingHint((TextRenderingHint)4); //안티알리아싱
	//SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);

	SBitDraw(&dc,IDB_BG_INFOR,m_MainRect);

	if (First==TRUE)
	{
		if(m_tabInp == NULL)
		{
			m_tabInp = new CThyroidInfor;
			if(m_tabInp->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_INFOR_TAB) == FALSE)
				return ;

			m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
			m_tabInp->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
			m_tabInp->OnInitDialog();
			m_tabInp->RedrawWindow();
			m_tabInp->ShowWindow(SW_SHOW);

		}
		First=FALSE;

	}

	//-------------------------------------------------------------------------------------
	//_G->DrawImage(&Image(m_img_bg),0,0,m_MainRect.Width(),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_menu_top),0,0,Image(m_img_menu_top).GetWidth(),Image(m_img_menu_top).GetHeight());

	_G->DrawImage(&Image(m_btn_Info.Img_now),0,m_btn_Info.rect.top,m_btn_Info.rect.Width(),m_btn_Info.rect.Height());
	_G->DrawImage(&Image(m_btn_Acq.Img_now),0,m_btn_Acq.rect.top,m_btn_Acq.rect.Width(),m_btn_Acq.rect.Height());
	_G->DrawImage(&Image(m_btn_Anal.Img_now),0,m_btn_Anal.rect.top,m_btn_Anal.rect.Width(),m_btn_Anal.rect.Height());	
	_G->DrawImage(&Image(m_btn_Print.Img_now),0,m_btn_Print.rect.top,m_btn_Print.rect.Width(),m_btn_Print.rect.Height());

	_G->DrawImage(&Image(m_img_menu_finish),0,m_btn_Print.rect.bottom,Image(m_img_menu_finish).GetWidth(),Image(m_img_menu_finish).GetHeight());
	//-------------------------------------------------------------------------------------
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}


void CBreastStd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	//////////////////////////////////////////


	//Draw DJ 2014.5.15
	if(m_btn_Acq.rect.PtInRect(point)) 
	{


		if(m_tabInp != NULL){ m_tabInp->ShowWindow((SW_HIDE)) ;}
		if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
		if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE);}


		if(m_tabAcq == NULL)
		{ 
			m_tabAcq = new CThyroidAcq;//(this);<-- when menu to another menu m_tabacq destory menu



			if(m_tabAcq->Create(NULL,NULL,WS_CHILD | WS_VISIBLE|WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,IDD_THYROID_ACQ_TAB) == FALSE)
				return;				
			m_tabAcq->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
			m_tabAcq->OnInitDialog();
			m_tabAcq->RedrawWindow();
			//m_tabAcq->SetWindowPos(NULL,Image(m_img_menu_top).GetWidth(),0,m_MainRect.Width()-Image(m_img_menu_top).GetWidth(),m_MainRect.bottom ,NULL);
			m_tabAcq->ShowWindow(SW_SHOW);
		}
		else{

			m_tabAcq->ShowWindow(SW_SHOW);

		}
	}



	//infortab
	if(m_btn_Info.rect.PtInRect(point)) 
	{
		if (m_tabAcq!=NULL)
		{
			if (m_tabAcq->m_acqTab!=NULL)
			{
				if (m_tabAcq->m_acqTab->STT_START==TRUE||(m_tabAcq->m_acqTab->STT_RUNNING==TRUE&&m_tabAcq->m_acqTab->STT_STOP==TRUE))
				{
					MessageBox("Please waiting for acquisition scanning is completed","Notification",MB_OK);
				}
				else
				{
					//delete m_tabAcq; m_tabAcq=NULL;//DJ
					m_tabAcq->ShowWindow(SW_HIDE);

					if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
					if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE);}

					if(m_tabInp == NULL)
					{
						m_tabInp = new CThyroidInfor;
						if(m_tabInp->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_INFOR_TAB) == FALSE)
							return ;

						m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						m_tabInp->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						m_tabInp->OnInitDialog();
						m_tabInp->RedrawWindow();
						m_tabInp->ShowWindow(SW_SHOW);

					}else{
						m_tabInp->ShowWindow(SW_SHOW);

					}
				}
			}

			else if (m_tabAcq->m_disTab!=NULL)
			{

				if(m_tabAcq != NULL){ m_tabAcq->ShowWindow(SW_HIDE); }
				if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
				if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE);}

				if(m_tabInp == NULL)
				{
					m_tabInp = new CThyroidInfor;
					if(m_tabInp->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_INFOR_TAB) == FALSE)
						return ;

					m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					m_tabInp->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					m_tabInp->OnInitDialog();
					m_tabInp->RedrawWindow();
					m_tabInp->ShowWindow(SW_SHOW);

				}else{
					m_tabInp->ShowWindow(SW_SHOW);

				}

			}
		}
		else
		{
			if(m_tabAcq != NULL){  m_tabAcq->ShowWindow(SW_HIDE); }
			if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
			if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE);}

			if(m_tabInp == NULL)
			{
				m_tabInp = new CThyroidInfor;
				if(m_tabInp->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_INFOR_TAB) == FALSE)
					return ;

				m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				m_tabInp->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				m_tabInp->OnInitDialog();
				m_tabInp->RedrawWindow();
				m_tabInp->ShowWindow(SW_SHOW);

			}else{
				m_tabInp->ShowWindow(SW_SHOW);
			}

		}
	}

	//analysis tab

	if(m_btn_Anal.rect.PtInRect(point)) 
	{
		if (m_tabAcq!=NULL)
		{
			if (m_tabAcq->m_acqTab!=NULL)
			{
				if (m_tabAcq->m_acqTab->STT_START==TRUE||(m_tabAcq->m_acqTab->STT_RUNNING==TRUE&&m_tabAcq->m_acqTab->STT_STOP==TRUE))
				{
					MessageBox("Please waiting for acquisition scanning is completed","Notification",MB_OK);
				}
				else
				{
					//delete m_tabAcq; m_tabAcq=NULL;
					m_tabAcq->ShowWindow(SW_HIDE);

					if(m_tabInp != NULL) {m_tabInp->ShowWindow(SW_HIDE);}
					if(m_tabHardcpy != NULL){m_tabHardcpy->ShowWindow(SW_HIDE);}

					if(m_tabAnalysis == NULL)
					{
						m_tabAnalysis = new CThyroidAna1;
						if(m_tabAnalysis->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_ANA_TAB) == FALSE)
							return ;

						//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						m_tabAnalysis->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						// 						m_tabAnalysis->OnInitDialog();
						// 						m_tabAnalysis->RedrawWindow();
						// 						m_tabAnalysis->ShowWindow(SW_SHOW);
					}else{
						m_tabAnalysis->Tab_stt=1;
						m_tabAnalysis->ShowWindow(SW_SHOW);

					}

				}
			}
			else if (m_tabAcq->m_disTab!=NULL)
			{
				if(m_tabAcq != NULL){m_tabAcq->ShowWindow(SW_HIDE); }
				if(m_tabInp != NULL) {m_tabInp->ShowWindow(SW_HIDE);}
				if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE);}

				if(m_tabAnalysis == NULL)
				{
					m_tabAnalysis = new CThyroidAna1;
					if(m_tabAnalysis->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_ANA_TAB) == FALSE)
						return ;

					//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					m_tabAnalysis->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					//m_tabAnalysis->OnInitDialog();
					//m_tabAnalysis->RedrawWindow();
					//m_tabAnalysis->ShowWindow(SW_SHOW);
				}
			}else{
				m_tabAnalysis->Tab_stt=1;
				m_tabAnalysis->ShowWindow(SW_SHOW);

			}


		}
		else
		{
			if(m_tabAcq != NULL){ m_tabAcq->ShowWindow(SW_HIDE);  }
			if(m_tabInp != NULL) {m_tabInp->ShowWindow(SW_HIDE); }
			if(m_tabHardcpy != NULL){ m_tabHardcpy->ShowWindow(SW_HIDE); }

			if(m_tabAnalysis == NULL)
			{
				m_tabAnalysis = new CThyroidAna1;
				if(m_tabAnalysis->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_ANA_TAB) == FALSE)
					return ;

				//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				m_tabAnalysis->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				//m_tabAnalysis->OnInitDialog();
				//m_tabAnalysis->RedrawWindow();
				//m_tabAnalysis->ShowWindow(SW_SHOW);
			}else{
				m_tabAnalysis->Tab_stt=1;
				m_tabAnalysis->ShowWindow(SW_SHOW);
			}

		}

	}


	//print button

	if(m_btn_Print.rect.PtInRect(point)) 
	{
		if (m_tabAcq!=NULL)
		{
			if (m_tabAcq->m_acqTab!=NULL)
			{
				if (m_tabAcq->m_acqTab->STT_START==TRUE||(m_tabAcq->m_acqTab->STT_RUNNING==TRUE&&m_tabAcq->m_acqTab->STT_STOP==TRUE))
				{
					MessageBox("Please waiting for acquisition scanning is completed","Notification",MB_OK);
				}
				else
				{
					//delete m_tabAcq; m_tabAcq=NULL;
					m_tabAcq->ShowWindow(SW_HIDE);
					if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
					if(m_tabInp != NULL){ m_tabInp->ShowWindow(SW_HIDE);}

					if(m_tabHardcpy == NULL)
					{
						m_tabHardcpy = new CThyroidCpy;
						if(m_tabHardcpy->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_CPPY) == FALSE)
							return ;

						//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						m_tabHardcpy->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
						m_tabHardcpy->OnInitDialog();
						m_tabHardcpy->RedrawWindow();
						m_tabHardcpy->ShowWindow(SW_SHOW);

					}else
					{
						m_tabHardcpy->ShowWindow(SW_SHOW);
					}

				}
			}
			else if (m_tabAcq->m_disTab!=NULL)
			{

				if(m_tabAcq != NULL){ m_tabAcq->ShowWindow(SW_HIDE); }
				if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
				if(m_tabInp != NULL){ m_tabInp->ShowWindow(SW_HIDE);}

				if(m_tabHardcpy == NULL)
				{
					m_tabHardcpy = new CThyroidCpy;
					if(m_tabHardcpy->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_CPPY) == FALSE)
						return ;

					//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					m_tabHardcpy->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
					m_tabHardcpy->OnInitDialog();
					m_tabHardcpy->RedrawWindow();
					m_tabHardcpy->ShowWindow(SW_SHOW);

				}else{
					m_tabHardcpy->ShowWindow(SW_SHOW);

				}
			}
		}
		else
		{
			if(m_tabAcq != NULL){ m_tabAcq->ShowWindow(SW_HIDE);}
			if(m_tabAnalysis != NULL) {m_tabAnalysis->ShowWindow(SW_HIDE);m_tabAnalysis->Tab_stt=0;}
			if(m_tabInp != NULL){ m_tabInp->ShowWindow(SW_HIDE);}

			if(m_tabHardcpy == NULL)
			{
				m_tabHardcpy = new CThyroidCpy;
				if(m_tabHardcpy->Create(NULL,NULL,WS_CHILD | WS_VISIBLE,CRect(0,0,0,0),this,IDD_THYROID_CPPY) == FALSE)
					return ;

				//m_tabInp->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				m_tabHardcpy->MoveWindow(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
				m_tabHardcpy->OnInitDialog();
				m_tabHardcpy->RedrawWindow();
				m_tabHardcpy->ShowWindow(SW_SHOW);

			}else{
				m_tabHardcpy->ShowWindow(SW_SHOW);
			}

		}

	}




	CDialog::OnLButtonUp(nFlags, point);
}

void CBreastStd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if(m_btn_Info.rect.PtInRect(point)) 
	{
		if(m_btn_Info.IsMouse_on == false)
		{
			m_btn_Info.Img_now = m_btn_Info.Img_Mouse_On;
			m_btn_Info.IsMouse_on = true;
			RedrawWindow(m_btn_Info.rect);
		}
	}
	else if(m_btn_Info.IsMouse_on == true)
	{
		m_btn_Info.Img_now = m_btn_Info.Img_bg;
		m_btn_Info.IsMouse_on = false;
		RedrawWindow(m_btn_Info.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Acq.rect.PtInRect(point)) 
	{
		if(m_btn_Acq.IsMouse_on == false)
		{
			m_btn_Acq.Img_now = m_btn_Acq.Img_Mouse_On;
			m_btn_Acq.IsMouse_on = true;
			RedrawWindow(m_btn_Acq.rect);
		}
	}
	else if(m_btn_Acq.IsMouse_on == true)
	{
		m_btn_Acq.Img_now = m_btn_Acq.Img_bg;
		m_btn_Acq.IsMouse_on = false;
		RedrawWindow(m_btn_Acq.rect);
	}
	//////////////////////////////////////////


	if(m_btn_Anal.rect.PtInRect(point)) 
	{
		if(m_btn_Anal.IsMouse_on == false)
		{
			m_btn_Anal.Img_now = m_btn_Anal.Img_Mouse_On;
			m_btn_Anal.IsMouse_on = true;
			RedrawWindow(m_btn_Anal.rect);
		}
	}
	else if(m_btn_Anal.IsMouse_on == true)
	{
		m_btn_Anal.Img_now = m_btn_Anal.Img_bg;
		m_btn_Anal.IsMouse_on = false;
		RedrawWindow(m_btn_Anal.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Print.rect.PtInRect(point)) 
	{
		if(m_btn_Print.IsMouse_on == false)
		{
			m_btn_Print.Img_now = m_btn_Print.Img_Mouse_On;
			m_btn_Print.IsMouse_on = true;
			RedrawWindow(m_btn_Print.rect);
		}
	}
	else if(m_btn_Print.IsMouse_on == true)
	{
		m_btn_Print.Img_now = m_btn_Print.Img_bg;
		m_btn_Print.IsMouse_on = false;
		RedrawWindow(m_btn_Print.rect);
	}
	//////////////////////////////////////////
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CBreastStd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: Add your message handler code here and/or call default
	//if(m_tabAnalysis) m_tabAnalysis->OnMouseWheel(nFlags,zDelta,pt);
	return CDialog::OnMouseWheel(nFlags, zDelta, pt);
}


void CBreastStd::OnClose()
{
	// TODO: Add your message handler code here and/or call default

	if(m_tabAcq!=NULL)
	{
		if(m_tabAcq->m_acqTab!=NULL)
		{

			if(m_tabAcq->m_acqTab->m_sock!=INVALID_SOCKET)
			{
				m_tabAcq->m_acqTab->STT_STOP=TRUE;
				m_tabAcq->m_acqTab->STT_FINISH=TRUE;
			//	int check=m_tabAcq->m_acqTab->SocektClose();
			//	if(check==1)
				{
					
				}
			}

		}

	}
	CDialog::OnClose();
}
BOOL CBreastStd::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message==WM_KEYDOWN)
	{
		//using Delete from keyboard to delete 
		if(pMsg->wParam==VK_DELETE)
		{

			if (m_tabAnalysis)
			{
				if (m_tabAnalysis->ROIAna)
				{
					if (m_tabAnalysis->ROIAna.RectCurrt>-1)
					{
						//delete old rectangle			

						if (m_tabAnalysis->ROIAna.Vertex_Rect_Pre>-1)
						{
							m_tabAnalysis->ROIAna.VertexCirCle_Rect(m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.Vertex_Rect_Pre][0],m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.Vertex_Rect_Pre][1]);

							m_tabAnalysis->ROIAna.Vertex_Rect_Pre=-1;
						}

						m_tabAnalysis->ROIAna.DrawROIRect(m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.RectCurrt][0],m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.RectCurrt][1],m_tabAnalysis->ROIAna.RectCurrt);

						//m_tabAnalysis->ROIAna.DrawCircle(m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.RectCurrt][0],m_tabAnalysis->ROIAna.RectPtArr[m_tabAnalysis->ROIAna.RectCurrt][1],1);

						//delete data
						if (m_tabAnalysis->ROIAna.RectCurrt<m_tabAnalysis->ROIAna.NoRoiRect)
						{
							for (int i=m_tabAnalysis->ROIAna.RectCurrt;i<m_tabAnalysis->ROIAna.NoRoiRect;i++)
							{
								m_tabAnalysis->ROIAna.RectPtArr[i][0]=m_tabAnalysis->ROIAna.RectPtArr[i+1][0];
								m_tabAnalysis->ROIAna.RectPtArr[i][1]=m_tabAnalysis->ROIAna.RectPtArr[i+1][1];

								//update 20140620
								for (int j=0;j<4096;j++)
								{
// 									m_tabAnalysis->ROIGrph.RectROI_Cnt[i][j]=m_tabAnalysis->ROIGrph.RectROI_Cnt[i+1][j];
// 									m_tabAnalysis->ROIGrph.RectROI_Pixel[i][j]=m_tabAnalysis->ROIGrph.RectROI_Pixel[i+1][j];
// 									m_tabAnalysis->ROIGrph.RectROI_Cnt[i+1][j]=0;
// 									m_tabAnalysis->ROIGrph.RectROI_Pixel[i+1][j]=0;
								}
// 								m_tabAnalysis->ROIGrph.RectROI_chck[i]=m_tabAnalysis->ROIGrph.RectROI_chck[i+1];
// 								m_tabAnalysis->ROIGrph.RectROI_Select=0;
// 								m_tabAnalysis->ROIGrph.RectROI_chck[i+1]=0;

// 								m_tabAnalysis->ROIGrph.Rect_Color[i]=m_tabAnalysis->ROIGrph.Rect_Color[i+1];
// 								m_tabAnalysis->ROIGrph.Rect_Color[i+1]=0;

							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
							//m_tabAnalysis->ROIAna.Rect_Color[i]=0xFFFFFF -m_tabAnalysis->ROIGrph.Rect_Color[i];

						}

						m_tabAnalysis->ROIAna.RectCurrt=-1;
						m_tabAnalysis->ROIAna.NoRoiRect=m_tabAnalysis->ROIAna.NoRoiRect-1;



					}


					//delete circle
					if (m_tabAnalysis->ROIAna.CirCurrt>-1)
					{

						if (m_tabAnalysis->ROIAna.Vertex_Cir_Pre>-1)
						{
							m_tabAnalysis->ROIAna.VertexCirCle_Rect(m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][0],m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][1]);

							m_tabAnalysis->ROIAna.Vertex_Cir_Pre=-1;
						}


						//delete old rectangle			
						m_tabAnalysis->ROIAna.DrawCircle(m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][0],m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][1],2,m_tabAnalysis->ROIAna.CirCurrt);
						//m_tabAnalysis->ROIAna.DrawCircle(m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][0],m_tabAnalysis->ROIAna.CirPtArr[m_tabAnalysis->ROIAna.CirCurrt][1],1);

						//delete data
						if (m_tabAnalysis->ROIAna.CirCurrt<m_tabAnalysis->ROIAna.NoRoiCir)
						{
							for (int i=m_tabAnalysis->ROIAna.CirCurrt;i<m_tabAnalysis->ROIAna.NoRoiCir;i++)
							{
								m_tabAnalysis->ROIAna.CirPtArr[i][0]=m_tabAnalysis->ROIAna.CirPtArr[i+1][0];
								m_tabAnalysis->ROIAna.CirPtArr[i][1]=m_tabAnalysis->ROIAna.CirPtArr[i+1][1];

								//update 20140620
								for (int j=0;j<4096;j++)
								{
// 									m_tabAnalysis->ROIGrph.CirROI_Cnt[i][j]=m_tabAnalysis->ROIGrph.CirROI_Cnt[i+1][j];
// 									m_tabAnalysis->ROIGrph.CirROI_Pixel[i][j]=m_tabAnalysis->ROIGrph.CirROI_Pixel[i+1][j];
// 									m_tabAnalysis->ROIGrph.CirROI_Cnt[i+1][j]=0;
// 									m_tabAnalysis->ROIGrph.CirROI_Pixel[i+1][j]=0;
								}
// 								m_tabAnalysis->ROIGrph.CirROI_chck[i]=m_tabAnalysis->ROIGrph.CirROI_chck[i+1];
// 								m_tabAnalysis->ROIGrph.CirROI_Select=0;
// 								m_tabAnalysis->ROIGrph.CirROI_chck[i+1]=0;
// 
// 								m_tabAnalysis->ROIGrph.Cir_Color[i]=m_tabAnalysis->ROIGrph.Cir_Color[i+1];
// 								m_tabAnalysis->ROIGrph.Cir_Color[i+1]=0;

							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
						//	m_tabAnalysis->ROIAna.Cir_Color[i]=0xFFFFFF -m_tabAnalysis->ROIGrph.Cir_Color[i];

						}


						m_tabAnalysis->ROIAna.CirCurrt=-1;
						m_tabAnalysis->ROIAna.NoRoiCir=m_tabAnalysis->ROIAna.NoRoiCir-1;

					}
				}


				//delete polygon
				if (m_tabAnalysis->ROIAna.PolyCurrt>-1)
				{
					if (m_tabAnalysis->ROIAna.Vertex_Poly_Pre>-1)
					{
						for (int i=0;i<m_tabAnalysis->ROIAna.SaveNoPoly[m_tabAnalysis->ROIAna.Vertex_Poly_Pre];i++)
						{
							m_tabAnalysis->ROIAna.Vertex_Point(m_tabAnalysis->ROIAna.PolyPtArr[m_tabAnalysis->ROIAna.Vertex_Poly_Pre][i]);
						}
						m_tabAnalysis->ROIAna.Vertex_Poly_Pre=-1;

					}

					//delete polygon
					for (int i=0;i<m_tabAnalysis->ROIAna.SaveNoPoly[m_tabAnalysis->ROIAna.PolyCurrt];i++)
					{
						if (i==m_tabAnalysis->ROIAna.SaveNoPoly[m_tabAnalysis->ROIAna.PolyCurrt]-1)
						{
							m_tabAnalysis->ROIAna.DrawLine(m_tabAnalysis->ROIAna.PolyPtArr[m_tabAnalysis->ROIAna.PolyCurrt][i],m_tabAnalysis->ROIAna.PolyPtArr[m_tabAnalysis->ROIAna.PolyCurrt][0],m_tabAnalysis->ROIAna.PolyCurrt);

						}
						else m_tabAnalysis->ROIAna.DrawLine(m_tabAnalysis->ROIAna.PolyPtArr[m_tabAnalysis->ROIAna.PolyCurrt][i],m_tabAnalysis->ROIAna.PolyPtArr[m_tabAnalysis->ROIAna.PolyCurrt][i+1],m_tabAnalysis->ROIAna.PolyCurrt);

					}



					//delete data
					if (m_tabAnalysis->ROIAna.PolyCurrt<m_tabAnalysis->ROIAna.NoPoly)
					{
						for (int i=m_tabAnalysis->ROIAna.PolyCurrt;i<m_tabAnalysis->ROIAna.NoPoly;i++)
						{
							for (int j=0;j<m_tabAnalysis->ROIAna.SaveNoPoly[i+1];j++)
							{
								m_tabAnalysis->ROIAna.PolyPtArr[i][j]=m_tabAnalysis->ROIAna.PolyPtArr[i+1][j];	

							}

							//update 20140620
							for (int k=0;k<4096;k++)
							{
// 								m_tabAnalysis->ROIGrph.PolyROI_Cnt[i][k]=m_tabAnalysis->ROIGrph.PolyROI_Cnt[i+1][k];
// 								m_tabAnalysis->ROIGrph.PolyROI_Pixel[i][k]=m_tabAnalysis->ROIGrph.PolyROI_Pixel[i+1][k];
// 								m_tabAnalysis->ROIGrph.PolyROI_Cnt[i+1][k]=0;
// 								m_tabAnalysis->ROIGrph.PolyROI_Pixel[i+1][k]=0;
							}
// 							m_tabAnalysis->ROIGrph.PolyROI_chck[i]=m_tabAnalysis->ROIGrph.PolyROI_chck[i+1];
// 							m_tabAnalysis->ROIGrph.PolyROI_Select=0;
// 							m_tabAnalysis->ROIGrph.PolyROI_chck[i+1]=0;
// 
// 							m_tabAnalysis->ROIGrph.Poly_Color[i]=m_tabAnalysis->ROIGrph.Poly_Color[i+1];
// 							m_tabAnalysis->ROIGrph.Poly_Color[i+1]=0;


							m_tabAnalysis->ROIAna.SaveNoPoly[i]=m_tabAnalysis->ROIAna.SaveNoPoly[i+1];
						}

					}


					//update color
					for (int i=0;i<16;i++)
					{
					//	m_tabAnalysis->ROIAna.Poly_Color[i]=0xFFFFFF -m_tabAnalysis->ROIGrph.Poly_Color[i];

					}

					//detele Number polygon

					m_tabAnalysis->ROIAna.PolyCurrt=-1;
					m_tabAnalysis->ROIAna.NoPoly=m_tabAnalysis->ROIAna.NoPoly-1;


				}				

			}
			//m_tabAnalysis->ROIGrph.m_IntenData.Clear();
			//m_tabAnalysis->ROIGrph.Count_ROI=0;
			m_tabAnalysis->ROIGrph.RedrawWindow();

		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}
