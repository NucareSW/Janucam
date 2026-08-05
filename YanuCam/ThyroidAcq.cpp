// ThyroidAcq.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidAcq.h"


// CThyroidAcq dialog

IMPLEMENT_DYNAMIC(CThyroidAcq, CWnd)

CThyroidAcq::CThyroidAcq()
{
 	m_img_bg = GetPngResource(IDB_BG_STUDY);
 	m_img_top_line = GetPngResource(IDB_STUDY_TOP_LINE);
	
	m_acqTab=NULL;
	m_disTab=NULL;
	/*m_pTabDialog=NULL;*/
	acqbtn1=NULL;
	disbtn1=NULL;


	first=TRUE;
	First=TRUE;

	tabbtn = GetPngResource(IDB_ACQBTN_PNG1);
	distab=GetPngResource(IDB_DISPLAYBTN_PNG1);

	m_Tab_acq.IsMouse_on= false;
	m_Tab_acq.IsMouse_Clicked= false;
	m_Tab_acq.Img_bg = GetPngResource(IDB_ACQBTN_PNG1);
	m_Tab_acq.Img_Mouse_On = GetPngResource(IDB_ACQBTN_PNG2);
	m_Tab_acq.Img_now = m_Tab_acq.Img_bg;

	m_Tab_acq.rect = CRect(0,15 , Image(m_Tab_acq.Img_now).GetWidth(), Image(m_Tab_acq.Img_now).GetHeight()+15);

	m_Tab_dis.IsMouse_on= false;
	m_Tab_dis.IsMouse_Clicked= false;
	m_Tab_dis.Img_bg = GetPngResource(IDB_DISPLAYBTN_PNG1);
	m_Tab_dis.Img_Mouse_On = GetPngResource(IDB_DISPLAYBTN_PNG2);
	m_Tab_dis.Img_now = m_Tab_dis.Img_bg;
	m_Tab_dis.rect = CRect(Image(m_Tab_acq.Img_now).GetWidth(),15,Image(m_Tab_acq.Img_now).GetWidth()+Image(m_Tab_dis.Img_now).GetWidth(),Image(m_Tab_dis.Img_now).GetHeight()+15);


}

CThyroidAcq::~CThyroidAcq()
{
	if(m_acqTab != NULL)
	{
		delete m_acqTab;
		m_acqTab = NULL;
	}

	if(m_disTab != NULL)
	{
		delete m_disTab;
		m_disTab = NULL;
	}

	if(acqbtn1 != NULL)
	{
		delete acqbtn1;
		acqbtn1 = NULL;
	}

	if(disbtn1 != NULL)
	{
		delete disbtn1;
		disbtn1 = NULL;
	}

// 	if(m_pTabDialog != NULL)
// 	{
// 		delete m_pTabDialog;
// 		m_pTabDialog = NULL;
// 	}
}

void CThyroidAcq::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CThyroidAcq, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
	ON_WM_MOVE()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


// CThyroidAcq message handlers

void CThyroidAcq::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);


	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	//_G->SetTextRenderingHint((TextRenderingHint)4); //안티알리아싱
	//SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);

	
	CRect rect;
	GetParent()->GetClientRect(&rect);
	GetWindowRect(&rect);
	rect.top = rect.top - 30;
	//	 CWnd super= GetParent();

	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	if (First==TRUE)
	{ 
		if(m_acqTab == NULL)
		{
			m_acqTab = new CAcqSubTab;
			if(m_acqTab->Create(NULL,NULL,WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,123) == FALSE)
				return ; 

			//m_acqTab->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
			m_acqTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
			m_acqTab->OnInitDialog();
			m_acqTab->RedrawWindow();
			m_acqTab->ShowWindow(SW_SHOW);

		}
		First=FALSE;
	}

	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	CString text_infor;

	Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);

	text_infor.Format(_T("%s"),_T("Acquisition"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.right-100, m_MainRect.top+10),&SolidBrush(Color(220,220,220))); text_infor.ReleaseBuffer();

	//-------------------------------------------------------------------------------------
	//_G->DrawImage(&Image(m_img_bg),-1,-1,m_MainRect.Width()+1,m_MainRect.Height()+1);
	//_G->DrawImage(&Image(m_img_top_line),-100,23,m_MainRect.Width()+100,Image(m_img_top_line).GetHeight());

	_G->DrawImage(&Image(m_Tab_acq.Img_now),0,m_Tab_acq.rect.top,m_Tab_acq.rect.Width(),m_Tab_acq.rect.Height());
	_G->DrawImage(&Image(m_Tab_dis.Img_now),m_Tab_dis.rect.left,m_Tab_dis.rect.top,m_Tab_dis.rect.Width(),m_Tab_dis.rect.Height());
	_G->DrawImage(&Image(m_img_top_line),-100,23,m_MainRect.Width()+100,Image(m_img_top_line).GetHeight());
	//-------------------------------------------------------------------------------------
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	//insert button	


	

	
	delete _G;

	
}

void CThyroidAcq::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType,cx,cy);
	//if (first==FALSE)Resize(cx,cy);
	Image temp(tabbtn);

	GetClientRect(&m_MainRect);


	if(acqbtn1)
	{
		acqbtn1->MoveWindow(CRect(0,0,temp.GetWidth(),temp.GetHeight()));
	}

	Image temp1(distab);

	if(disbtn1)
	{
		disbtn1->MoveWindow(CRect(0,0,temp1.GetWidth(),temp1.GetHeight()));
	}


	if(m_acqTab)
	{
		m_acqTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
	}

	if(m_disTab)
	{
		m_disTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
	}

	
	//RedrawWindow();
		
	RedrawWindow();
	
	// TODO: Add your message handler code here
}

void CThyroidAcq::Resize(int cx, int cy)
{
	//change size
	CRect rect;
	GetClientRect(&rect);

	//set position of dialog
//  	m_pTabDialog->PosDlg=CPoint(rect.left,rect.top+30);
//  	m_pTabDialog->HeightDlg=rect.Height()-30;
//  	m_pTabDialog->WidthDlg=rect.Width();
//  
//  	m_pTabDialog->SetWindowPos(this, 0, 0, cx , cy, /*SWP_NOSIZE | */SWP_NOZORDER| SWP_SHOWWINDOW);
//  
//  	m_pTabDialog->InitDialogShow();

}

BOOL CThyroidAcq::OnInitDialog()
{
	//CWnd::OnInitDialog();

 	if(m_acqTab == NULL)
 	{
 		m_acqTab = new CAcqSubTab;
 		if(m_acqTab->Create(NULL,NULL,WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,123) == FALSE)
 			return false ; 
 
 		//m_acqTab->set_tempRect(CRect(Image(m_img_menu_top).GetWidth(),0,m_MainRect.right,m_MainRect.bottom));
 		m_acqTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
 		m_acqTab->OnInitDialog();
 		m_acqTab->RedrawWindow();
 		m_acqTab->ShowWindow(SW_SHOW);
 	}

	//InitTabDialog();
	first=FALSE;
	return TRUE;
}

BOOL CThyroidAcq::InitTabDialog()
 {

//  	m_pTabDialog=new CAcqSubTabCtrl(IDD_ACQ_SUBTAB_CTRL,this);
//  	if (m_pTabDialog->Create(IDD_ACQ_SUBTAB_CTRL,this)==FALSE) 
//  		return FALSE;
//  
//  


	//get rect client
	CRect rect;
	GetClientRect(&rect);

	//set position of dialog
//  	m_pTabDialog->PosDlg=CPoint(rect.left+40,rect.top+30);
//  	m_pTabDialog->HeightDlg=rect.Height()-30;
//  	m_pTabDialog->WidthDlg=rect.Width();
//  

	first=FALSE;


	// TODO: Add extra initialization here
	return TRUE;

}

BOOL CThyroidAcq::AddPagesToTabDialog()
{	
	//first create button
	
  	CRect rectbtn;
 	rectbtn=CRect(0,13,BUTTON_WIDTH*5,BUTTON_HEIGHT);
 
 	acqbtn1=new CButtonNC;
  	acqbtn1->Create(IDB_ACQBTN1_BMP,rectbtn.left,rectbtn.top,this,BTTN_ACQSUB);
 	//adding PNG
 	acqbtn1->SetPNG(GetPngResource(IDB_ACQBTN_PNG1),GetPngResource(IDB_ACQBTN_PNG2));
 	acqbtn1->PNGmode(TRUE);
 
 
 	//insert button display
 	rectbtn=CRect(75,13,BUTTON_WIDTH*5,BUTTON_HEIGHT);
 	disbtn1=new CButtonNC;
 	disbtn1->Create(IDB_DISPLAYBTN_BMP,rectbtn.left,rectbtn.top,this,BTTN_DISSUB);
 	//adding PNG
 	disbtn1->SetPNG(GetPngResource(IDB_DISPLAYBTN_PNG1),GetPngResource(IDB_DISPLAYBTN_PNG2));
 	disbtn1->PNGmode(TRUE);




	// TODO: Add extra initialization here
	return TRUE;

}

void CThyroidAcq::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{


	lpMMI->ptMinTrackSize.x = 600;//because rect=(0,0,1040,691)
	lpMMI->ptMinTrackSize.y = 600;

	CWnd::OnGetMinMaxInfo(lpMMI);
}

void CThyroidAcq::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);

	tempRect.left = x;
	tempRect.top = y;

	// TODO: Add your message handler code here
}

BOOL CThyroidAcq::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return true;
}

void CThyroidAcq::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_Tab_acq.rect.PtInRect(point)) 
	{
		if(m_Tab_acq.IsMouse_on == false)
		{
			m_Tab_acq.Img_now = m_Tab_acq.Img_Mouse_On;
			m_Tab_acq.IsMouse_on = true;
			RedrawWindow(m_Tab_acq.rect);
		}
	}
	else if(m_Tab_acq.IsMouse_on == true)
	{
		m_Tab_acq.Img_now = m_Tab_acq.Img_bg;
		m_Tab_acq.IsMouse_on = false;
		RedrawWindow(m_Tab_acq.rect);
	}
	//////////////////////////////////////////

	if(m_Tab_dis.rect.PtInRect(point)) 
	{
		if(m_Tab_dis.IsMouse_on == false)
		{
			m_Tab_dis.Img_now = m_Tab_dis.Img_Mouse_On;
			m_Tab_dis.IsMouse_on = true;
			RedrawWindow(m_Tab_dis.rect);
		}
	}
	else if(m_Tab_dis.IsMouse_on == true)
	{
		m_Tab_dis.Img_now = m_Tab_dis.Img_bg;
		m_Tab_dis.IsMouse_on = false;
		RedrawWindow(m_Tab_dis.rect);
	}
	//////////////////////////////////////////

	

	CWnd::OnMouseMove(nFlags, point);
}

void CThyroidAcq::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	//////////////////////////////////////////
	if(m_Tab_acq.rect.PtInRect(point)) 
	{
		BOOL chck=FALSE;

		//chck=TRUE;
		if(m_disTab != NULL)
		{
 			//if (m_disTab->pData&&m_disTab->SaveFlg==FALSE)
 			{
				//int m11=MessageBox("Please make sure that your data is already saved","Notification",MB_OKCANCEL);

				//m1==1:OK
				//m1=2:Cancel
 				//if(m11==2)
				{
						chck=TRUE;
				}			
				
 			}
		}

		if (chck)
		{


			
			{
				if (m_disTab->pData) 
				{
					delete [] m_disTab->pData;
					m_disTab->pData=NULL;
				}
				//free(pData);


				if (m_disTab->pData_Orig) 
				{
					delete [] m_disTab->pData_Orig;
					m_disTab->pData_Orig=NULL;
				}
				

				m_disTab->nFrame=0;
				

				m_disTab->SaveFlg=FALSE;
			}


			delete m_disTab; m_disTab=NULL; 
		}


		if(m_acqTab == NULL&&chck==TRUE)
		{

			m_acqTab = new CAcqSubTab;
			if(m_acqTab->Create(NULL,NULL,WS_CHILD | WS_VISIBLE |WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,123) == FALSE)
				return ; 

		
			m_acqTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
			m_acqTab->OnInitDialog();
			m_acqTab->RedrawWindow();
			m_acqTab->ShowWindow(SW_SHOW);

		}
	}

	if(m_Tab_dis.rect.PtInRect(point)) 
	{
		if (m_acqTab != NULL)
		{
			if (m_acqTab->STT_START==TRUE||(m_acqTab->STT_RUNNING==TRUE&&m_acqTab->STT_STOP==TRUE))
			{
				MessageBox("Please waiting for acquisition scanning is completed","Notification",MB_OK);
			}
			else
			{
				delete m_acqTab; m_acqTab=NULL;

				if(m_disTab == NULL)
				{
					m_disTab = new CAcqDisp;
					if(m_disTab->Create(NULL,NULL,WS_CHILD | WS_VISIBLE|WS_CLIPSIBLINGS |WS_CLIPCHILDREN,CRect(0,0,0,0),this,124) == FALSE)
						return ;


					m_disTab->MoveWindow(CRect(0,45,m_MainRect.right,m_MainRect.bottom));
					//m_disTab->OnInitDialog();
					m_disTab->RedrawWindow();
					m_disTab->ShowWindow(SW_SHOW);

				}
			}
		}
		


		
	}

	
	//////////////////////////////////////////
	if(m_Tab_dis.rect.PtInRect(point)) 
	{

	}
	CWnd::OnLButtonUp(nFlags, point);
}
