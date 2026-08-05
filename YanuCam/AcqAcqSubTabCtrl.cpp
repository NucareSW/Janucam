// AcqAcqSubTabCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "AcqAcqSubTabCtrl.h"


// CAcqAcqSubTabCtrl dialog

IMPLEMENT_DYNAMIC(CAcqAcqSubTabCtrl, CDialog)

CAcqAcqSubTabCtrl::CAcqAcqSubTabCtrl(UINT nID, CWnd* pParent /*=NULL*/)
	: CDialog(CAcqAcqSubTabCtrl::IDD, pParent)
{
	m_img_bg = GetPngResource(IDB_BG_STUDY);
	m_nTotalPage = 0;
	first=TRUE;

	clrBarBg=RGB(154,156,160);
	clrBar=RGB(81,162,21);

	m_btn_start.IsMouse_on= false;
	m_btn_start.IsMouse_Clicked= false;
	m_btn_start.Img_bg = GetPngResource(IDB_BTN_START1);
	m_btn_start.Img_Mouse_On = GetPngResource(IDB_BTN_START2);
	m_btn_start.Img_now = m_btn_start.Img_bg;
 
  	m_btn_pause.IsMouse_on= false;
  	m_btn_pause.IsMouse_Clicked= false;
  	m_btn_pause.Img_bg = GetPngResource(IDB_BTN_PAUSE1);
  	m_btn_pause.Img_Mouse_On = GetPngResource(IDB_BTN_PAUSE2);
  	m_btn_pause.Img_now = m_btn_pause.Img_bg;
 	
 	m_btn_done.IsMouse_on= false;
 	m_btn_done.IsMouse_Clicked= false;
 	m_btn_done.Img_bg = GetPngResource(IDB_BTN_DONE1);
 	m_btn_done.Img_Mouse_On = GetPngResource(IDB_BTN_DONE2);
 	m_btn_done.Img_now = m_btn_done.Img_bg;



}

CAcqAcqSubTabCtrl::~CAcqAcqSubTabCtrl()
{
}

void CAcqAcqSubTabCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAcqAcqSubTabCtrl, CDialog)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


// CAcqAcqSubTabCtrl message handlers
void CAcqAcqSubTabCtrl::OnPaint()
{

	// TODO: Add your message handler code here
	// Do not call CDialog::OnPaint() for painting messages

	USES_CONVERSION;

	CPaintDC dc(this); // device context for painting

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가


	_G->DrawImage(&Image(m_img_bg),0,0,m_MainRect.Width(),m_MainRect.Height());

	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);
	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	CString text_infor;


	 text_infor.Format(_T("%s"),_T("Detector 1"));
	
	 int m=text_infor.GetLength();
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1)+128-m*2, (m_MainRect.Height()*0.05)-25),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Detector 2"));

	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.9)-128-m*2, (m_MainRect.Height()*0.05)-25),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	 //insert button
	 _G->DrawImage(&Image(m_btn_start.Img_now),m_btn_start.rect.left,m_btn_start.rect.top,35,35);

	 _G->DrawImage(&Image(m_btn_pause.Img_now),m_btn_pause.rect.left,m_btn_pause.rect.top,35,35);

	 _G->DrawImage(&Image(m_btn_done.Img_now),m_btn_done.rect.left,m_btn_done.rect.top,35,35);


	//-------------------------------------------------------------------------------------
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());



	delete _G;

}

void CAcqAcqSubTabCtrl::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	//RedrawWindow();rect.Height()*0.05+256
	// TODO: Add your message handler code here

	m_btn_start.rect = CRect(m_MainRect.Width()*0.1+256+40,m_MainRect.Height()*0.05+256-35, m_MainRect.Width()*0.1+256+40+Image(m_btn_start.Img_now).GetWidth(), m_MainRect.Height()*0.05+256-35+Image(m_btn_start.Img_now).GetHeight());
	m_btn_pause.rect = CRect(m_MainRect.Width()*0.5-10,m_MainRect.Height()*0.05+256-35 , (m_MainRect.Width()*0.5-10)+Image(m_btn_pause.Img_now).GetWidth(), (m_MainRect.Height()*0.05+256-35)+Image(m_btn_pause.Img_now).GetHeight());
	m_btn_done.rect = CRect(m_MainRect.Width()*0.9-256-60,m_MainRect.Height()*0.05+256-35, m_MainRect.Width()*0.9-256-60+Image(m_btn_done.Img_now).GetWidth(),m_MainRect.Height()*0.05+256-35+Image(m_btn_done.Img_now).GetHeight());
	
	RedrawWindow();
}




BOOL CAcqAcqSubTabCtrl::AddPage(CDialog* pDialog, CButton* pButton)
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

void CAcqAcqSubTabCtrl::InitPagesShow()
{
	InitButtonsShow();
	InitDialogShow();
}



///////////////////////////////////////////////////////////////
//show all the buttons
void CAcqAcqSubTabCtrl::InitButtonsShow()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CButton* pButton = NULL;

		if(m_ButtonMap.Lookup(i, pButton)==FALSE)
			return;

		if(pButton != NULL)
			pButton->SetWindowPos(NULL, TABSUB_BTNONE_LC.x+(TABSUB_WIDTH+TABSUB_DIS)*i, TABSUB_BTNONE_LC.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
	}
}

///////////////////////////////////////////////////////////
//display the first dialog and hide all other dialog
//this is the default display of dialog tab
void CAcqAcqSubTabCtrl::InitDialogShow()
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
void CAcqAcqSubTabCtrl::HideAllPages()
{
	for(int i = 0; i < m_nTotalPage; i ++)
	{
		CDialog* pDialog;
		m_DialogMap.Lookup(i, pDialog);

		pDialog->ShowWindow(SW_HIDE);
	}
}

BOOL CAcqAcqSubTabCtrl::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	if (wParam!=5001&&wParam!=5002&&wParam!=5003)
	{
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
			}
			return FALSE;
		}
	}


	return CDialog::OnCommand(wParam, lParam);
}



BOOL CAcqAcqSubTabCtrl::OnInitDialog()
{
	CDialog::OnInitDialog();
	if (first==TRUE)
	{
		CRect rect;
		m_CtrlData.Create(NULL,NULL,WS_CHILD |WS_BORDER |WS_VISIBLE,CRect(rect.right/2+200,rect.top+40,rect.right/2+200+258,rect.top+40+258),this,1001); //size max of image is 256*256
		drawROI1.Create(NULL,NULL,WS_CHILD |WS_BORDER |WS_VISIBLE,CRect(rect.right/2+200+300,rect.top+40,rect.right/2+200+300+256,rect.top+40+256),this,1002);
	

		m_progess1.Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH,CRect(rect.right/2+200,rect.top+40+256+5,rect.right/2+200+256,rect.top+40+256+25),this,6001);
		m_progess1.SendMessage(PBM_SETBKCOLOR,0,clrBarBg);
		m_progess1.SendMessage(PBM_SETBARCOLOR,0,clrBar);
		m_progess1.SetWindowText("Progressing  ");

		m_progess2.Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH,CRect(rect.right/2+300+200,rect.top+40+256+5,rect.right/2+200+300+256,rect.top+40+256+25),this,6002);
		m_progess2.SendMessage(PBM_SETBKCOLOR,0,clrBarBg);
		m_progess2.SendMessage(PBM_SETBARCOLOR,0,clrBar);
		m_progess2.SetWindowText("Progressing  ");
		
		first=FALSE;
	
	
	}

	return TRUE;
}
BOOL CAcqAcqSubTabCtrl::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	CRect rect;
	GetClientRect(&rect);
	CRect rect1;

	rect1=CRect(rect.Width()*0.1,rect.Height()*0.05,rect.Width()*0.1+256,rect.Height()*0.05+256);	

	m_CtrlData.MoveWindow(rect1);
	
	rect1=CRect(rect.Width()*0.1,rect.Height()*0.05+256+5,rect.Width()*0.1+256,rect.Height()*0.05+256+25);	

	m_progess1.MoveWindow(rect1);


	rect1=CRect(rect.Width()*0.9-256,rect.Height()*0.05,rect.Width()*0.9,rect.Height()*0.05+256);	

	drawROI1.MoveWindow(rect1);
	

	rect1=CRect(rect.Width()*0.9-256,rect.Height()*0.05+256+5,rect.Width()*0.9,rect.Height()*0.05+256+25);	

	m_progess2.MoveWindow(rect1);


	return TRUE;
}


void CAcqAcqSubTabCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if(m_btn_start.rect.PtInRect(point)) 
	{
		if(m_btn_start.IsMouse_on == false)
		{
			m_btn_start.Img_now = m_btn_start.Img_Mouse_On;
			m_btn_start.IsMouse_on = true;
			RedrawWindow(m_btn_start.rect);
		}
	}

	else if(m_btn_start.IsMouse_on == true)
	{
		m_btn_start.Img_now = m_btn_start.Img_bg;
		m_btn_start.IsMouse_on = false;
		RedrawWindow(m_btn_start.rect);
	}

	if(m_btn_pause.rect.PtInRect(point)) 
	{
		if(m_btn_pause.IsMouse_on == false)
		{
			m_btn_pause.Img_now = m_btn_pause.Img_Mouse_On;
			m_btn_pause.IsMouse_on = true;
			RedrawWindow(m_btn_pause.rect);
		}
	}
	else if(m_btn_pause.IsMouse_on == true)
	{
		m_btn_pause.Img_now = m_btn_pause.Img_bg;
		m_btn_pause.IsMouse_on = false;
		RedrawWindow(m_btn_pause.rect);
	}


	if(m_btn_done.rect.PtInRect(point)) 
	{
		if(m_btn_done.IsMouse_on == false)
		{
			m_btn_done.Img_now = m_btn_done.Img_Mouse_On;
			m_btn_done.IsMouse_on = true;
			RedrawWindow(m_btn_done.rect);
		}
	}
	else if(m_btn_done.IsMouse_on == true)
	{
		m_btn_done.Img_now = m_btn_done.Img_bg;
		m_btn_done.IsMouse_on = false;
		RedrawWindow(m_btn_done.rect);
	}

	


	CDialog::OnMouseMove(nFlags, point);
}

void CAcqAcqSubTabCtrl::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_btn_start.rect.PtInRect(point)) 
	{
		AfxMessageBox(_T("start function"));


	}

	if(m_btn_pause.rect.PtInRect(point)) 
	{
		AfxMessageBox(_T("pause function"));

	}

	if(m_btn_done.rect.PtInRect(point)) 
	{
		AfxMessageBox(_T("Done function"));

	}

	

	CDialog::OnLButtonUp(nFlags, point);
}
