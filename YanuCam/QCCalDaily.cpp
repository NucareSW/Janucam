// QCCalDaily.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "QCCalDaily.h"

// #include "math.h"
// #include "limits"
// using namespace std;
// CQCCalDaily dialog
#define SIZE_IMAGE_BOX 350

IMPLEMENT_DYNAMIC(CQCCalDaily, CWnd)

CQCCalDaily::CQCCalDaily()
{
	
	m_img_bg = GetPngResource(IDB_BG_STUDY);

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


	m_btn_cal.IsMouse_on= false;
	m_btn_cal.IsMouse_Clicked= false;
	m_btn_cal.Img_bg = GetPngResource(IDB_PEAK_DET);
	m_btn_cal.Img_Mouse_On = GetPngResource(IDB_PEAK_DET_ON);
	m_btn_cal.Img_now = m_btn_cal.Img_bg;

	m_btn_apply.IsMouse_on= false;
	m_btn_apply.IsMouse_Clicked= false;
	m_btn_apply.Img_bg = GetPngResource(IDB_BTN_UPDATE);
	m_btn_apply.Img_Mouse_On = GetPngResource(IDB_BTN_UPDATE_ON);
	m_btn_apply.Img_now = m_btn_apply.Img_bg;


	m_btn_reset.IsMouse_on= false;
	m_btn_reset.IsMouse_Clicked= false;
	m_btn_reset.Img_bg = GetPngResource(IDB_BTN_DAILY_RESET);
	m_btn_reset.Img_Mouse_On = GetPngResource(IDB_BTN_DAILY_RESET_ON);
	m_btn_reset.Img_now = m_btn_reset.Img_bg;



	m_img_bar = GetPngResource(IDB_STD_ACQ_BAR);
	m_img_finish = GetPngResource(IDB_STD_ACQ_FINISH);


	//Code: Get and Process image
	CON_STOP=0;
	//TotalCount=0;
	SumCount=0;
	PreTime=0;

	timestop=0;
	countstop=0;
	STT_STOP=FALSE;
	STT_FINISH=FALSE;
	STT_START=FALSE;
	STT_RUNNING=TRUE;//cannot clicking 2 time consequence

	Ulstart=0;
	Ulstop=0;

	CntImg=0;
	nFrame=0;

	TimeFrm=20000; //time for one frame =10sec; unit microsecond

	Cols=260;
	Rows=160;
	SamPerPix=1;
	BitAlocate=16;
	

	
	FLgCk=FALSE;

	
	
	Ping_X=0;
	Pong_X=0;
	Ping_Y=0;
	Pong_Y=0;
	Ping_Z=0;
	Pong_Z=0;
	
 //True: Ping buffer and False: Pong buffer
	CntPing=0;
	CntPong=0;


	//FlgThProc=FALSE;
	NoIgnorePack=0;

	

	CntPingX=0;
	CntPingY=0;
	CntPingZ=0;


	CntPongX=0;
	CntPongY=0;
	CntPongZ=0;

	Ping_Flg=TRUE;
	Pong_Flg=FALSE;
	Start_Flg=FALSE;
	Init_Flg=FALSE;
	Change_Flg=FALSE;

	RevMethod=0;

	Frist_Packet=0;

	Sumcont111=0;

	Sumcont112=0;

	Stop_time=FALSE;

	firsttime=TRUE;
	
	lowThreshd=0;

	highThreshod=0;


	KeepTap=TRUE;

	LUTX=0;
	LUTY=0;
	LUTZ=0;
	LUTU=0;
	

	outimg=0;
	outimg1=0;
	outimg2=0;

	PosInTemp=0;
	PosInTemp1=0;

	m_UseNetwork=TRUE;

	m_Quit=FALSE;


	SaveData_Flag=FALSE;

	FileOpen_Flg=TRUE;

	Stop_time=0;//=1:time and =2:counts

	Static_Mode=FALSE;
	Dynamic_Mode=FALSE;

	Ping_Flg_Dicom=TRUE;
	Pong_Flg_Dicom=FALSE;
	Start_Flg_Dicom=FALSE;
	Init_Flg_Dicom=FALSE;
	Change_Flg_Dicom=FALSE;

	USBDevice=NULL;
	
	delta_chn=0;

	
}

CQCCalDaily::~CQCCalDaily()
{

	KeepTap=FALSE;



	if (Ping_X)
	{
		delete []Ping_X;
		Ping_X=0;

		delete []Pong_X;
		Pong_X=0;

		delete []Ping_Y;
		Ping_Y=0;

		delete []Pong_Y;
		Pong_Y=0;

		delete []Ping_Z;
		Ping_Z=0;

		delete []Pong_Z;
		Pong_Z=0;

	}

	if (LUTX)
	{
		for (int i=0;i<401;i++) delete [] LUTX[i];
		delete []LUTX;

		for (int i=0;i<401;i++) delete [] LUTY[i];
		delete []LUTY;

		for (int i=0;i<401;i++) delete [] LUTZ[i];
		delete []LUTZ;

		for (int i=0;i<MAGSIZEY;i++) delete [] LUTU[i];
		delete []LUTU;
		
		
	}

	
	if (outimg)
	{
		for (int i=0;i<MAGSIZEY;i++) delete []outimg[i];
		delete []outimg;

		for (int i=0;i<MAGSIZEY;i++) delete []PosInTemp[i];
		delete []PosInTemp;

		for (int i=0;i<MAGSIZEY;i++) delete []PosInTemp1[i];
		delete []PosInTemp1;
	}

	if (outimg1)
	{
		for (int i=0;i<OrginY;i++) delete []outimg1[i];
		delete []outimg1;

		for (int i=0;i<OrginY;i++) delete []outimg2[i];
		delete []outimg2;
	}
	m_CtrlData.DestroyWindow();
	
	drawROI1.DestroyWindow();
	

	m_progess1.DestroyWindow();
	
	// 	m_progess2.Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH,CRect(0,0,0,0),this,6002);
	// 	m_progess2.SendMessage(PBM_SETBKCOLOR,0,clrBarBg);
	// 	m_progess2.SendMessage(PBM_SETBARCOLOR,0,clrBar);
	// 	m_progess2.SetWindowText("Progressing  ");

	//Image temp(GetPngResource(IDB_SUMBTN1_PNG));

	//m_btn_sum.DestroyWindow();
	


	//m_btn_infor.DestroyWindow();
	

	m_btn_para.DestroyWindow();
	

	m_btn_cond.DestroyWindow();
	

	m_btn_anal.DestroyWindow();



	DestroyWindow();

	
	
}

void CQCCalDaily::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CQCCalDaily, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_SIZING()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(325, ClickedPara)
	ON_BN_CLICKED(326, ClickedCond)
	ON_BN_CLICKED(327, ClickedAnal)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CQCCalDaily message handlers
void CQCCalDaily::ClickedAnal()
{
	if(m_paraTab)m_paraTab.DestroyWindow();
	if(m_stopTab)m_stopTab.DestroyWindow();
	if(!m_anaTab) m_anaTab.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20),this,405);
}

void CQCCalDaily::ClickedCond()
{

	if(m_paraTab)m_paraTab.DestroyWindow();
	if(m_anaTab)m_anaTab.DestroyWindow();
	if(!m_stopTab) m_stopTab.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20),this,404);
}

void CQCCalDaily::ClickedPara()
{
	if(m_stopTab)m_stopTab.DestroyWindow();
	if(m_anaTab)m_anaTab.DestroyWindow();
	if(!m_paraTab) m_paraTab.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20),this,403);
}


void CQCCalDaily::OnPaint()
{
	
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages

	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting

	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);
	

	FontFamily fontFamily(L"MS PGothic");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);
	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	Gdiplus::Font smallTitle3(&fontFamily,40,FontStyleBold,UnitPixel);
	CString text_infor;

	StringFormat SF;
	SF.SetAlignment(StringAlignmentCenter);
	SF.SetLineAlignment(StringAlignmentCenter);


	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	//////////////////////////////////////////////////////////////////////////


	text_infor.Format(_T("%s"),_T("Daily Quality Control Test"));
	SIZE sizeText;	
	GetTextExtentPoint32(dc, text_infor, text_infor.GetLength(), &sizeText);

	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle3,PointF((m_MainRect.Width()*0.45-sizeText.cx), (m_MainRect.Height()*0.01)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	//_G->FillRectangle(&SolidBrush(Color.White),0,0,m_MainRect.Width(),m_MainRect.Height());

	_G->DrawImage(&Image(m_img_bar),m_bar.left,m_bar.top,m_bar.Width(),m_bar.Height());
	_G->DrawImage(&Image(m_img_finish),m_bar.right,m_bar.top-1,Image(m_img_finish).GetWidth(),m_bar.Height());
	

	CRect rect;
	//rect = CRect(m_MainRect.Width()*0.05,m_MainRect.Height()*0.05+55,(m_MainRect.Width()*0.55), m_MainRect.bottom-360);
	rect.top=m_MainRect.Height()*0.05+55;
	rect.bottom=m_MainRect.bottom-360;
	rect.left=m_MainRect.Width()*0.05;
	rect.right=rect.left+rect.Height()*double(260)/double(160);

	text_infor.Format(_T("%s"),_T("Detector 1"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(rect.left+rect.Width()/2, m_MainRect.Height()*0.05-18+55),&SF,&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	rect = CRect(rect.left+rect.Height()*double(260)/double(160)+150,m_MainRect.Height()*0.05+55,(m_MainRect.Width()*0.98),m_MainRect.bottom-330);

	//text_infor.Format(_T("%s"),_T("Uniformity Results "));
	//_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(rect.left+rect.Width()/2, m_MainRect.Height()*0.05-18+55),&SF,&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//insert button
	_G->DrawImage(&Image(m_btn_start.Img_now),m_btn_start.rect.left,m_btn_start.rect.top,m_btn_start.rect.Width(),m_btn_start.rect.Height());

	_G->DrawImage(&Image(m_btn_pause.Img_now),m_btn_pause.rect.left,m_btn_pause.rect.top,m_btn_pause.rect.Width(),m_btn_pause.rect.Height());

	_G->DrawImage(&Image(m_btn_done.Img_now),m_btn_done.rect.left,m_btn_done.rect.top,m_btn_pause.rect.Width(),m_btn_pause.rect.Height());


	_G->DrawImage(&Image(m_btn_cal.Img_now),m_btn_cal.rect.left,m_btn_cal.rect.top,m_btn_cal.rect.Width(),m_btn_cal.rect.Height());


	_G->DrawImage(&Image(m_btn_apply.Img_now),m_btn_apply.rect.left,m_btn_apply.rect.top,m_btn_apply.rect.Width(),m_btn_apply.rect.Height());


	_G->DrawImage(&Image(m_btn_reset.Img_now),m_btn_reset.rect.left,m_btn_reset.rect.top,m_btn_reset.rect.Width(),m_btn_reset.rect.Height());



	

	//-------------------------------------------------------------------------------------
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());


	ReleaseDC(&dc);
	delete _G;


}
void CQCCalDaily::Draw_ImageControl_box(Graphics *G, CRect Rect)
{
	G->FillRectangle(&SolidBrush(Color(255*0.45,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.85,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}
void CQCCalDaily::OnSize(UINT nType, int cx, int cy)
{
	
	GetClientRect(&m_MainRect);
	//if (first==FALSE)Resize(cx,cy);
 
	CRect rect;
	//rect = CRect(m_MainRect.Width()*0.05,m_MainRect.Height()*0.05+55,(m_MainRect.Width()*0.55), m_MainRect.bottom-360);
	rect.top=m_MainRect.Height()*0.05+55;
	rect.bottom=m_MainRect.bottom-360;
	rect.left=m_MainRect.Width()*0.05;
	rect.right=rect.left+rect.Height()*double(260)/double(160);

	int w1=rect.Width();
	int h1=rect.Height();

	if(m_CtrlData) m_CtrlData.MoveWindow(rect);

	//rect=CRect(m_MainRect.Width()*0.48,m_MainRect.Height()*0.05+55, (m_MainRect.Width()*0.98), m_MainRect.bottom-335);
	if(drawROI1)     drawROI1.MoveWindow(rect);

	rect = CRect(rect.left+rect.Height()*double(260)/double(160)+150,m_MainRect.Height()*0.05+55,(m_MainRect.Width()*0.98),m_MainRect.bottom-330);
	
	if(m_result_wnd) m_result_wnd.MoveWindow(rect);
	if(drawROI1)     drawROI1.MoveWindow(rect);

	//insert button
	rect.left=rect.left-150+30;
	rect.right=rect.left+90;
	rect.top=m_MainRect.Height()*0.05+55+h1*0.3;
	rect.bottom=rect.top+30;	

	m_btn_cal.rect =rect;

	rect.top=m_MainRect.Height()*0.05+55+h1*0.5;
	rect.bottom=rect.top+30;

	m_btn_apply.rect=rect;

	rect.top=m_MainRect.Height()*0.05+55+h1*0.7;
	rect.bottom=rect.top+30;

	m_btn_reset.rect=rect;



	rect=CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-350, m_MainRect.Width()*0.05+w1, m_MainRect.bottom-330);
	if(m_progess1) m_progess1.MoveWindow(rect);
		
	//rect=CRect(m_MainRect.Width()*0.55,m_MainRect.bottom-390, (m_MainRect.Width()*0.95), m_MainRect.bottom-370);
	//if(m_progess2) m_progess2.MoveWindow(rect);
	
	if(m_CtrlData)
	{
	 	//rect = CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-350,(m_MainRect.Width()*0.55), m_MainRect.bottom-330);
		rect.top=m_MainRect.bottom-350;
		rect.bottom=m_MainRect.bottom-330;
		rect.left=m_MainRect.Width()*0.05;
		rect.right=m_MainRect.Width()*0.05+w1;

	   int temp = rect.Width();
		m_btn_start.rect = CRect(rect.left+(temp*0.3)-17,    (rect.bottom) , 
								 rect.left+(temp*0.3)+18,    (rect.bottom) +35 );

		m_btn_pause.rect = CRect((rect.left+(temp*0.5))-17,    (rect.bottom) , 
								  rect.left+(temp*0.5)+18,    (rect.bottom) +35   );

		m_btn_done.rect = CRect(rect.left+(temp*0.7)-17,    (rect.bottom) , 
								rect.left+(temp*0.7)+18,    (rect.bottom) +35   );

	}
	

	if(m_CtrlData)
	{
		rect=CRect(m_MainRect.Width()*0.55,m_MainRect.bottom-390, (m_MainRect.Width()*0.95), m_MainRect.bottom-370);
		int temp = rect.Width();

	}
	drawROI1.RedrawWindow();


		
	if(m_stopTab) m_stopTab.MoveWindow(CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20));	
	if(m_paraTab) m_paraTab.MoveWindow(CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20));	
	if(m_anaTab) m_anaTab.MoveWindow(CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275,m_MainRect.right-20,m_MainRect.bottom-20));



	rect = CRect(m_MainRect.Width()*0.05,m_MainRect.bottom-275-rect.Height(),24+rect.Width(),m_MainRect.bottom-275);
//	m_btn_infor.MoveWindow(CRect(rect.left+(78*1), m_MainRect.bottom-300-rect.Height(),  rect.left+(78*2),    m_MainRect.bottom-300));
	m_btn_para.MoveWindow(CRect(rect.left+(78*0),  m_MainRect.bottom-275-rect.Height(),  rect.left+(78*1),m_MainRect.bottom-275));
	m_btn_anal.MoveWindow(CRect(rect.left+(78*1),  m_MainRect.bottom-275-rect.Height(),  rect.left+(78*2),m_MainRect.bottom-275));
	m_btn_cond.MoveWindow(CRect(rect.left+(78*2),  m_MainRect.bottom-275-rect.Height(),  rect.left+(78*3),m_MainRect.bottom-275));
	m_bar = CRect(rect.left+(78*3), m_MainRect.bottom-275-rect.Height(),m_MainRect.right-20-30,m_MainRect.bottom-275);
	CWnd::OnSize(nType, cx, cy);
	RedrawWindow();


	m_result_wnd.ShowWindow(SW_HIDE);

	// TODO: Add your message handler code here
}
BOOL CQCCalDaily::OnInitDialog()
{
	


	//ClickedSum();
	ClickedPara();
	return TRUE;
}


BOOL CQCCalDaily::InitTabDialog()
{

	
	return TRUE;
}


BOOL CQCCalDaily::AddPagesToTabDialog()
{	
	
	
return true;
}

void CQCCalDaily::Resize(int cx, int cy)
{
	
 	

}

BOOL CQCCalDaily::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}

void CQCCalDaily::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}

int CQCCalDaily::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	//DICOMSave();

	m_CtrlData.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(0,0,0,0),this,1001); //size max of image is 256*256
	m_CtrlData.RedrawWindow();
	drawROI1.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(0,0,0,0),this,1002); //size max of image is 256*256
	drawROI1.RedrawWindow();
	//drawROI1.ShowWindow(SW_HIDE);
	
	m_result_wnd.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(0,0,0,0),this,1005); //size max of image is 256*256
	m_result_wnd.RedrawWindow();
	m_result_wnd.ShowWindow(SW_HIDE);


	m_progess1.Create(WS_CHILD|WS_VISIBLE|PBS_SMOOTH,CRect(0,0,0,0),this,6001);
	m_progess1.SendMessage(PBM_SETBKCOLOR,0,clrBarBg);
	m_progess1.SendMessage(PBM_SETBARCOLOR,0,clrBar);
	m_progess1.SetWindowText("Progressing  ");



	m_btn_para.Create(IDB_PARABTN1,0,0,this,325);
	m_btn_para.SetPNG(GetPngResource(IDB_PARABTN1_PNG),GetPngResource(IDB_PARABTN2_PNG));
	m_btn_para.SetParent_bg_res(IDB_BG_STUDY);
	m_btn_para.PNGmode(true);

	m_btn_cond.Create(IDB_PARABTN1,0,0,this,326);
	m_btn_cond.SetPNG(GetPngResource(IDB_STOPCONDBTN1_PNG),GetPngResource(IDB_STOPCONDBTN2_PNG));
	m_btn_cond.SetParent_bg_res(IDB_BG_STUDY);
	m_btn_cond.PNGmode(true);

	m_btn_anal.Create(IDB_PARABTN1,0,0,this,327);
	m_btn_anal.SetPNG(GetPngResource(IDB_ANABTN1_PNg),GetPngResource(IDB_ANABTN2_PNG));
	m_btn_anal.SetParent_bg_res(IDB_BG_STUDY);
	m_btn_anal.PNGmode(true);

	//restart some file for example Number of Frame
	FILE *f;
	f=fopen(_T("NoFrame.txt"),"w");
	fclose(f);

	
	// TODO:  Add your specialized creation code here
  //  RedrawWindow();
	return 0;
}

void CQCCalDaily::OnSizing(UINT fwSide, LPRECT pRect)
{
	CWnd::OnSizing(fwSide, pRect);

	//RedrawWindow();
	// TODO: Add your message handler code here
}

void CQCCalDaily::OnMouseMove(UINT nFlags, CPoint point)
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
	//////////////////////////////////////////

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
	//////////////////////////////////////////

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


	//calculation
	if(m_btn_cal.rect.PtInRect(point)) 
	{
		if(m_btn_cal.IsMouse_on == false)
		{
			m_btn_cal.Img_now = m_btn_cal.Img_Mouse_On;
			m_btn_cal.IsMouse_on = true;
			RedrawWindow(m_btn_cal.rect);
		}
	}
	else if(m_btn_cal.IsMouse_on == true)
	{
		m_btn_cal.Img_now = m_btn_cal.Img_bg;
		m_btn_cal.IsMouse_on = false;
		RedrawWindow(m_btn_cal.rect);
	}

	//calculation
	if(m_btn_apply.rect.PtInRect(point)) 
	{
		if(m_btn_apply.IsMouse_on == false)
		{
			m_btn_apply.Img_now = m_btn_apply.Img_Mouse_On;
			m_btn_apply.IsMouse_on = true;
			RedrawWindow(m_btn_apply.rect);
		}
	}
	else if(m_btn_apply.IsMouse_on == true)
	{
		m_btn_apply.Img_now = m_btn_apply.Img_bg;
		m_btn_apply.IsMouse_on = false;
		RedrawWindow(m_btn_apply.rect);
	}


		

	//reset
	if(m_btn_reset.rect.PtInRect(point)) 
	{
		if(m_btn_reset.IsMouse_on == false)
		{
			m_btn_reset.Img_now = m_btn_reset.Img_Mouse_On;
			m_btn_reset.IsMouse_on = true;
			RedrawWindow(m_btn_reset.rect);
		}
	}
	else if(m_btn_reset.IsMouse_on == true)
	{
		m_btn_reset.Img_now = m_btn_reset.Img_bg;
		m_btn_reset.IsMouse_on = false;
		RedrawWindow(m_btn_reset.rect);
	}

	CWnd::OnMouseMove(nFlags, point);
}

	//Code: Get and Process image
void CQCCalDaily::OnLButtonUp1(UINT nFlags, CPoint point)
{
	
	//cal_culation
	if (m_btn_cal.rect.PtInRect(point))
	{	
		if(STT_START==FALSE)
		{

			double sum1=0;
			for (int i=0;i<MAGSIZEY;i++)
			{
				for(int j=0;j<MAGSIZEX;j++)
				{
					sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
				}
			}

			//if 
			if (sum1>0)
			{	
				//Calculate peak energy
				CalCulate_EnergyResolution();
				drawROI1.RedrawWindow();
			
			}
			else MessageBox(_T("Do not have data to calculate"));
		}
		else if (STT_START==TRUE)
		{
			MessageBox(_T("Cannot click this button while running"));	

		}
		  
	}


	//update peak
 	if (m_btn_apply.rect.PtInRect(point))
 	{
 		if(STT_START==FALSE)
 		{
 
 			double sum1=0;
 			for (int i=0;i<MAGSIZEY;i++)
 			{
 				for(int j=0;j<MAGSIZEX;j++)
 				{
 					sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
 				}
 			}
 
 			//if 
 			if (sum1>0)
 			{
 				int ck=MessageBox("Do you really want update peak energy? ","Notification",MB_OKCANCEL);
 				if (ck==1)
 				{
				

					CalCulate_EnergyResolution();
 					//save new reference energy

					FILE *f;
					f=fopen("Refen_C++.txt","w");
					fprintf(f,"%d\n",drawROI1.m_SpcData.Peak_Chanel); //box check Det1 condition 
					fclose(f);						

					
					//with a, b,c coefficients we know that 140 kev is channel 1307

					int  dz=1307-drawROI1.m_SpcData.Peak_Chanel;
					
					if(abs(dz)>1)					
					{	
						f=fopen("dz_moving.txt","w");
						fprintf(f,"%d\n",dz); //box check Det1 condition 
						fclose(f);
					}

					//drawROI1.m_SpcData.Peak_Chanel=1307;//update				
				
					drawROI1.RedrawWindow();
 
 					MessageBox("Peak energy is updated!");	
 
 				}						
 				
 			}
 			else MessageBox(_T("Do not have data to update"));
 		}
 		else if (STT_START==TRUE)
 		{
 			MessageBox(_T("Cannot click this button while running"));	
 
 		}
 
 
 	}


	//reset buttoon
	if (m_btn_reset.rect.PtInRect(point))
	{
		if(STT_START==FALSE)
		{
			if(STT_START==FALSE)
			{

				double sum1=0;
				for (int i=0;i<MAGSIZEY;i++)
				{
					for(int j=0;j<MAGSIZEX;j++)
					{
						sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
					}
				}

				//if 
				if (sum1>0)
				{
					int ck=MessageBox("Do you really want delete all data? ","Notification",MB_OKCANCEL);
					if (ck==1)
					{
						ClearAll();	
						Clear();
						m_result_wnd.ClearAll();

						m_result_wnd.RedrawWindow();

						m_CtrlData.m_Data.ClearAll();

						m_CtrlData.RedrawWindow();	

						drawROI1.m_SpcData.Clear();
						drawROI1.RedrawWindow();

						m_progess1.SetPos(0);
					}

					
				}			
				
			}
			else MessageBox(_T("Do not have data to calculate"));		
			
		}

		else if (STT_START==TRUE)
		{
			MessageBox(_T("Cannot click this button while running"));	

		}
	}


	//
	if(m_btn_start.rect.PtInRect(point)) 
	{
		if (STT_RUNNING)
		{
			
			

			//RevMethod=1;// from 2=Ethernet
			// from 1=USB	
			FILE *f;
			char* str1=new char[1000];
			f=fopen(_T("ReceivedMethod.txt"),"r");	
			fgets(str1,1000,f);
			RevMethod=atoi(str1);
			fclose(f);
			delete []str1;

			//check static mode and dynamic mode

			int cnt=0;
			CString str_temp[3];
			f=fopen(_T("AcquisitionMode.txt"),"r");	
			str1=new char[1000];

			while(fgets(str1,1000,f))
			{
				str_temp[cnt]=str1;
				str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
				cnt=cnt+1;
			}
			fclose(f);

			delete []str1;

			int checktimemode=0;

			if (StrCmp(str_temp[0],"1")==0)
			{
				Static_Mode=TRUE;
			}
			else if (StrCmp(str_temp[1],"1")==0)
			{
				Dynamic_Mode=TRUE;
				TimeFrm=atoi(str_temp[2]);

				TimeFrm=TimeFrm*1000;
				if (TimeFrm==0)
				{
					MessageBox(_T("Please Setting Frame time"));
					checktimemode=1;

				}

			}

			//start


			if (SetParaSTop1()==TRUE&&checktimemode==0)
			{
				if (Stop_time==1)
				{


					//RevMethod=2;

					if (RevMethod==0)
					{
						MessageBox(_T("Please choose received method"));;

					}
					else
					{

						//FROM NETWORK
						if(	RevMethod==2)
						{

							if (SetParaSTop()==TRUE)
							{

								ReadIPandPort();
								//timestop=60*60*1000;
								if (KeepTap)
								{
									ReadLUTTable();
									KeepTap=FALSE;
								}	
								else if (KeepTap==FALSE)
								{
									ClearAll();
								}

								SetTimePart();

								if (m_UseNetwork)
								{
									InitializeSOCK();
								}

								AfxBeginThread(ClientSocketReceiv,this);



							}
							else
							{
								MessageBox(_T("Please fill all paprameters in Stop Condition Tab and Make sure Saved Button is clicked"));;
								STT_RUNNING=TRUE;

							}


						}

						//FROM usb
						if(	RevMethod==1)
						{

							if (SetParaSTop()==TRUE)
							{

								if (KeepTap)
								{
									ReadLUTTable();
									KeepTap=FALSE;
								}	

								else if (KeepTap==FALSE)
								{
									ClearAll();
								}

// 								if(USBDevice==NULL)
// 									//if(!USBDevice)
// 								{	
// 									InitializeUSB();
// 								}


								SetTimePart();

								AfxBeginThread(USBRecv1,this);
							}
							else
							{
								MessageBox(_T("Please fill all paprameters in Stop Condition Tab and Make sure Saved Button is clicked"));;
								STT_RUNNING=TRUE;

							}


						}

					}


				}


				//setting count stop condition
				else if (Stop_time==2)
				{

					if (RevMethod==0)
					{
						MessageBox(_T("Please choose received method"));;

					}
					else				
					{
						if(	RevMethod==2)
						{
							ReadIPandPort();
							//timestop=60*60*1000;
							if (KeepTap)
							{
								ReadLUTTable();
								KeepTap=FALSE;
							}
							else if (KeepTap==FALSE)
							{
								ClearAll();
							}

							SetTimePart1();	



							if (m_UseNetwork)
							{
								InitializeSOCK();
							}


							AfxBeginThread(ClientSocketReceiv,this);
						}

						if (RevMethod==1)
						{
							if (KeepTap)
							{
								ReadLUTTable();
								KeepTap=FALSE;
							}
							else if (KeepTap==FALSE)
							{
								ClearAll();
							}
//		
// 							if(USBDevice==NULL)
// 								//if(!USBDevice)
// 							{	
// 								InitializeUSB();
// 							}


							SetTimePart1();

							AfxBeginThread(USBRecv1,this);


						}


					}

				}



			}
		}else MessageBox(_T("Cannot click START Button again while running"));		


	}








	if(m_btn_pause.rect.PtInRect(point)) 
	{

		if (STT_START)
		{
			if (Stop_time==1)
			{
				m_TransferStt=TS_STOP;
				//send packet to hw to stop 
				SendDataBuffer[0]=0x61;
				SendDataBuffer[1]=4;

				STT_STOP=TRUE;
				STT_RUNNING=TRUE;

				//kill start thread
				KillTimer(PROG_START);
				KillTimer(PROG_TIMER);
				KillTimer(PROG_RUNNING);
				KillTimer(PROG_WRITEBMP);
				KillTimer(PROG_WRITEDATA);			



				SYSTEMTIME sSysTime;
				GetSystemTime(&sSysTime);
				Ulstop=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;


			}

			else if (Stop_time==2)
			{


				m_TransferStt=TS_STOP;
				//send packet to hw to stop 
				SendDataBuffer[0]=0x61;
				SendDataBuffer[1]=4;

				STT_STOP=TRUE;
				STT_RUNNING=TRUE;

				//kill start thread
				KillTimer(PROG_START);
				KillTimer(PROG_TIMER);
				KillTimer(PROG_RUNNING);
				KillTimer(PROG_WRITEBMP);
				KillTimer(PROG_WRITEDATA);	

				KillTimer(COUNT_STOP);				

			}

			//AfxBeginThread(USBRecv,this);
			//KillTimer(991);

		}
		else MessageBox(_T("STOP Button is only active after cliking START Button"));


	}
	//done buton
	if(m_btn_done.rect.PtInRect(point)) 
	{
		//save text file

		if (STT_STOP==TRUE)
		{

			if (Stop_time==1)
			{
				Change_Flg=FALSE;

				m_Quit=TRUE;

				STT_STOP=FALSE;
				STT_FINISH=TRUE;
				STT_RUNNING=TRUE;
				STT_START=FALSE;

				//running for last time
				//because some time we cannot achive 100% because time/100
				int Poscurrent;
				Poscurrent=m_progess1.GetPos();


				if (Static_Mode==TRUE)
				{
					TimeFrm=double(Poscurrent)*double(TimeFrm)/double(100);
				}

				int m1=100-Poscurrent;
				if (m1>0)
				{
					for (int i=0;i<m1;i++)
					{
						m_progess1.StepIt();
						//m_progess2.StepIt();

					}
				}
			}

			else if (Stop_time==2)
			{

				Change_Flg=FALSE;

				m_Quit=TRUE;

				STT_STOP=FALSE;
				STT_FINISH=TRUE;
				STT_RUNNING=TRUE;
				STT_START=FALSE;

				//running for last time
				//because some time we cannot achive 100% because time/100

				if (Static_Mode==TRUE)
				{
					TimeFrm=timestop;
				}

				int Poscurrent;
				Poscurrent=m_progess1.GetPos();

				int m1=100-Poscurrent;
				if (m1>0)
				{
					for (int i=0;i<m1;i++)
					{
						m_progess1.StepIt();					

					}
				}
			}



			SaveStopDone();



		}
		else
		{

			//save text file

			if (STT_START)
			{
				if (Stop_time==1)
				{
					Change_Flg=FALSE;

					m_Quit=TRUE;

					STT_STOP=FALSE;
					STT_FINISH=TRUE;
					STT_RUNNING=TRUE;
					STT_START=FALSE;

					//running for last time
					//because some time we cannot achive 100% because time/100
					int Poscurrent;
					Poscurrent=m_progess1.GetPos();

					if (Static_Mode==TRUE)
					{

						TimeFrm=double(Poscurrent)*double(TimeFrm)/double(100);
					}

					int m1=100-Poscurrent;
					if (m1>0)
					{
						for (int i=0;i<m1;i++)
						{
							m_progess1.StepIt();
							//m_progess2.StepIt();

						}
					}
				}

				else if (Stop_time==2)
				{

					Change_Flg=FALSE;

					m_Quit=TRUE;

					STT_STOP=FALSE;
					STT_FINISH=TRUE;
					STT_RUNNING=TRUE;
					STT_START=FALSE;

					//running for last time
					//because some time we cannot achive 100% because time/100

					if (Static_Mode==TRUE)
					{

						TimeFrm=timestop;
					}



					int Poscurrent;
					Poscurrent=m_progess1.GetPos();

					int m1=100-Poscurrent;
					if (m1>0)
					{
						for (int i=0;i<m1;i++)
						{
							m_progess1.StepIt();					

						}
					}
				}

			}
		}


	}


	CWnd::OnLButtonUp(nFlags, point);
}


void CQCCalDaily::OnLButtonUp(UINT nFlags, CPoint point)
{
	//cal_culation
	if (m_btn_cal.rect.PtInRect(point))
	{	
		if(STT_START==FALSE)
		{

			double sum1=0;
			for (int i=0;i<MAGSIZEY;i++)
			{
				for(int j=0;j<MAGSIZEX;j++)
				{
					sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
				}
			}

			//if 
			if (sum1>0)
			{	
				//Calculate peak energy
				CalCulate_EnergyResolution();
				drawROI1.RedrawWindow();

			}
			else MessageBox(_T("Do not have data to calculate"));
		}
		else if (STT_START==TRUE)
		{
			MessageBox(_T("Cannot click this button while running"));	

		}

	}


	//update peak
	if (m_btn_apply.rect.PtInRect(point))
	{
		if(STT_START==FALSE)
		{

			double sum1=0;
			for (int i=0;i<MAGSIZEY;i++)
			{
				for(int j=0;j<MAGSIZEX;j++)
				{
					sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
				}
			}

			//if 
			if (sum1>0)
			{
				int ck=MessageBox("Do you really want update peak energy? ","Notification",MB_OKCANCEL);
				if (ck==1)
				{

					FILE *f1 ;
					f1=fopen(_T("dz_moving.txt"),"r");
					fscanf(f1,"%d",&delta_chn);
					fclose(f1);


					CalCulate_EnergyResolution();
					//save new reference energy

					//FILE *f1 ;
					int Ref_en1=0;
					f1=fopen(_T("Ref_en1.txt"),"r");
					fscanf(f1,"%d",&Ref_en1);
					fclose(f1);


					if(abs(drawROI1.m_SpcData.Peak_Chanel-Ref_en1)>5)
					{

						FILE *f;
						f=fopen("Refen_C++.txt","w");
						fprintf(f,"%d\n",drawROI1.m_SpcData.Peak_Chanel-delta_chn); //box check Det1 condition 
						fclose(f);						


						//with a, b,c coefficients we know that 140 kev is channel 1307

						int  dz=Ref_en1-(drawROI1.m_SpcData.Peak_Chanel-delta_chn);
						//if(abs(dz)>1)					
						{
							f=fopen("dz_moving.txt","w");
							fprintf(f,"%d\n",dz); //box check Det1 condition 
							fclose(f);
						}
						//drawROI1.m_SpcData.Peak_Chanel=1307;//update				

						drawROI1.RedrawWindow();

						MessageBox("Peak energy is updated!");	
					}

				}						

			}
			else MessageBox(_T("Do not have data to calculate"));
		}
		else if (STT_START==TRUE)
		{
			MessageBox(_T("Cannot click this button while running"));	

		}


	}


	//reset buttoon
	if (m_btn_reset.rect.PtInRect(point))
	{
		if(STT_START==FALSE)
		{
			if(STT_START==FALSE)
			{

				double sum1=0;
				for (int i=0;i<MAGSIZEY;i++)
				{
					for(int j=0;j<MAGSIZEX;j++)
					{
						sum1=sum1+m_CtrlData.m_Data.PosInCnt[i][j];
					}
				}

				//if 
				if (sum1>0)
				{
					int ck=MessageBox("Do you really want delete all data? ","Notification",MB_OKCANCEL);
					if (ck==1)
					{
						ClearAll();	
						Clear();
						m_result_wnd.ClearAll();

						m_result_wnd.RedrawWindow();

						m_CtrlData.m_Data.ClearAll();

						m_CtrlData.RedrawWindow();	

						drawROI1.m_SpcData.Clear();
						drawROI1.RedrawWindow();

						m_progess1.SetPos(0);
					}


				}			

			}
			else MessageBox(_T("Do not have data to calculate"));		

		}

		else if (STT_START==TRUE)
		{
			MessageBox(_T("Cannot click this button while running"));	

		}
	}


	
	if(m_btn_start.rect.PtInRect(point)) 
	{
		if (STT_RUNNING)
		{
						
			//RevMethod=1;// from 2=Ethernet
			// from 1=USB	
			FILE *f;
			char* str1=new char[1000];
			f=fopen(_T("ReceivedMethod.txt"),"r");	
			fgets(str1,1000,f);
			RevMethod=atoi(str1);
			fclose(f);
			delete []str1;

			//check static mode and dynamic mode

			int cnt=0;
			CString str_temp[3];
			f=fopen(_T("AcquisitionMode.txt"),"r");	
			str1=new char[1000];

			while(fgets(str1,1000,f))
			{
				str_temp[cnt]=str1;
				str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
				cnt=cnt+1;
			}
			fclose(f);

			delete []str1;

			int checktimemode=0;

			if (StrCmp(str_temp[0],"1")==0)
			{
				Static_Mode=TRUE;
			}
			else if (StrCmp(str_temp[1],"1")==0)
			{
				Dynamic_Mode=TRUE;
				TimeFrm=atoi(str_temp[2]);

				TimeFrm=TimeFrm*1000;
				if (TimeFrm==0)
				{
					MessageBox(_T("Please Setting Frame time"));
					checktimemode=1;

				}
				
			}

			//start


			if (SetParaSTop1()==TRUE&&checktimemode==0)
			{
				if (Stop_time==1)
				{


					//RevMethod=2;

					if (RevMethod==0)
					{
						MessageBox(_T("Please choose received method"));;

					}
					else
					{

						//FROM NETWORK
						if(	RevMethod==2)
						{

							if (SetParaSTop()==TRUE)
							{

								ReadIPandPort();
								//timestop=60*60*1000;
								if (KeepTap)
								{
									ReadLUTTable();
									KeepTap=FALSE;
								}	
								else if (KeepTap==FALSE)
								{
									ClearAll();
								}

								SetTimePart();

								if (m_UseNetwork)
								{
									InitializeSOCK();
								}

								AfxBeginThread(ClientSocketReceiv,this);



							}
							else
							{
								MessageBox(_T("Please fill all paprameters in Stop Condition Tab and Make sure Saved Button is clicked"));;
								STT_RUNNING=TRUE;

							}


						}

						//FROM usb
						if(	RevMethod==1)
						{

							if (SetParaSTop()==TRUE)
							{

								if (KeepTap)
								{
									ReadLUTTable();
									KeepTap=FALSE;
								}	
								else if (KeepTap==FALSE)
								{
									ClearAll();
								}

								if(USBDevice==NULL) //for release Mode
								//if(!USBDevice)  //for Debug Mode
								{	
									InitializeUSB();
								}


								SetTimePart();

								AfxBeginThread(USBRecv,this);
							}
							else
							{
								MessageBox(_T("Please fill all paprameters in Stop Condition Tab and Make sure Saved Button is clicked"));;
								STT_RUNNING=TRUE;

							}


						}

					}


				}


				//setting count stop condition
				else if (Stop_time==2)
				{

					if (RevMethod==0)
					{
						MessageBox(_T("Please choose received method"));;

					}
					else				
					{
						if(	RevMethod==2)
						{
							ReadIPandPort();
							//timestop=60*60*1000;
							if (KeepTap)
							{
								ReadLUTTable();
								KeepTap=FALSE;
							}	
							else if (KeepTap==FALSE)
							{
								ClearAll();
							}

							SetTimePart1();	



							if (m_UseNetwork)
							{
								InitializeSOCK();
							}


							AfxBeginThread(ClientSocketReceiv,this);
						}

						if (RevMethod==1)
						{
							if (KeepTap)
							{
								ReadLUTTable();
								KeepTap=FALSE;
							}	
							else if (KeepTap==FALSE)
							{
								ClearAll();
							}

							if(USBDevice==NULL) //for release Mode
							//	if(!USBDevice)  //for Debug Mode
							{	
								InitializeUSB();
							}


							SetTimePart1();

							AfxBeginThread(USBRecv,this);


						}


					}

				}



			}
		}else MessageBox(_T("Cannot click START Button again while running"));		


	}




	
	


		if(m_btn_pause.rect.PtInRect(point)) 
		{
		
			if (STT_START)
			{
				if (Stop_time==1)
				{
					m_TransferStt=TS_STOP;
					//send packet to hw to stop 
					SendDataBuffer[0]=0x61;
					SendDataBuffer[1]=4;

					STT_STOP=TRUE;
					STT_RUNNING=TRUE;

					//kill start thread
					KillTimer(PROG_START);
					KillTimer(PROG_TIMER);
					KillTimer(PROG_RUNNING);
					KillTimer(PROG_WRITEBMP);
					KillTimer(PROG_WRITEDATA);			



					SYSTEMTIME sSysTime;
					GetSystemTime(&sSysTime);
					Ulstop=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;


				}

				else if (Stop_time==2)
				{


					m_TransferStt=TS_STOP;
					//send packet to hw to stop 
					SendDataBuffer[0]=0x61;
					SendDataBuffer[1]=4;

					STT_STOP=TRUE;
					STT_RUNNING=TRUE;

					//kill start thread
					KillTimer(PROG_START);
					KillTimer(PROG_TIMER);
					KillTimer(PROG_RUNNING);
					KillTimer(PROG_WRITEBMP);
					KillTimer(PROG_WRITEDATA);	

					KillTimer(COUNT_STOP);				

				}
				
				//AfxBeginThread(USBRecv,this);
				//KillTimer(991);

			}
			else MessageBox(_T("STOP Button is only active after cliking START Button"));


		}
		//done buton
		if(m_btn_done.rect.PtInRect(point)) 
		{

			if (STT_STOP==TRUE)
			{

				if (Stop_time==1)
				{
					Change_Flg=FALSE;

					m_Quit=TRUE;

					STT_STOP=FALSE;
					STT_FINISH=TRUE;
					STT_RUNNING=TRUE;
					STT_START=FALSE;

					//running for last time
					//because some time we cannot achive 100% because time/100
					int Poscurrent;
					Poscurrent=m_progess1.GetPos();


					if (Static_Mode==TRUE)
					{
						TimeFrm=double(Poscurrent)*double(TimeFrm)/double(100);
					}
					
					int m1=100-Poscurrent;
					if (m1>0)
					{
						for (int i=0;i<m1;i++)
						{
							m_progess1.StepIt();
							//m_progess2.StepIt();

						}
					}
				}

				else if (Stop_time==2)
				{

					Change_Flg=FALSE;

					m_Quit=TRUE;

					STT_STOP=FALSE;
					STT_FINISH=TRUE;
					STT_RUNNING=TRUE;
					STT_START=FALSE;

					//running for last time
					//because some time we cannot achive 100% because time/100

					if (Static_Mode==TRUE)
					{
						TimeFrm=timestop;
					}
					
					int Poscurrent;
					Poscurrent=m_progess1.GetPos();

					int m1=100-Poscurrent;
					if (m1>0)
					{
						for (int i=0;i<m1;i++)
						{
							m_progess1.StepIt();					

						}
					}
				}



				SaveStopDone();



			}
			else
			{

				//save text file

				if (STT_START)
				{
					if (Stop_time==1)
					{
						Change_Flg=FALSE;

						m_Quit=TRUE;

						STT_STOP=FALSE;
						STT_FINISH=TRUE;
						STT_RUNNING=TRUE;
						STT_START=FALSE;

						//running for last time
						//because some time we cannot achive 100% because time/100
						int Poscurrent;
						Poscurrent=m_progess1.GetPos();

						if (Static_Mode==TRUE)
						{

							TimeFrm=double(Poscurrent)*double(TimeFrm)/double(100);
						}
						
						int m1=100-Poscurrent;
						if (m1>0)
						{
							for (int i=0;i<m1;i++)
							{
								m_progess1.StepIt();
								//m_progess2.StepIt();

							}
						}
					}

					else if (Stop_time==2)
					{

						Change_Flg=FALSE;

						m_Quit=TRUE;

						STT_STOP=FALSE;
						STT_FINISH=TRUE;
						STT_RUNNING=TRUE;
						STT_START=FALSE;

						//running for last time
						//because some time we cannot achive 100% because time/100

						if (Static_Mode==TRUE)
						{

							TimeFrm=timestop;
						}


						
						int Poscurrent;
						Poscurrent=m_progess1.GetPos();

						int m1=100-Poscurrent;
						if (m1>0)
						{
							for (int i=0;i<m1;i++)
							{
								m_progess1.StepIt();					

							}
						}
					}
					
				}
			}
	}

	
	CWnd::OnLButtonUp(nFlags, point);
}


void CQCCalDaily::InitializeUSB(void)
{
	USBDevice = new CCyUSBDevice(m_hWnd);
 	//attempt to open device #0 because always have only one device
 	//check if there is a device is a device available and if device 0 is not already open
 	if(USBDevice->DeviceCount()&&(!USBDevice->Open(0)))
 	{
 		USBDevice->Reset();
 		USBDevice->Open(0);
 	}
 
 	//check device open or not open
 	if (!USBDevice->IsOpen())
 	{
 		MessageBox(_T("Please check USB cable and restart TB program"));
 		exit(0);
 	}

}

UINT CQCCalDaily::USBRecv(LPVOID pParam)
{

	CQCCalDaily* dlg=(CQCCalDaily*)pParam;
	BOOL SenSucess;
	BOOL ReadSucess=FALSE;
	ULONG ulRead;
	int forLoop;
	int CountPack=0;


	if (dlg->FileOpen_Flg==TRUE)
	{
		//set max speed=500 kps
		//in 5second, buffer needed for storing is 500.000*5=2.5M


	
		dlg->raw1=fopen("rawPosX_QC.bin","wb");
		dlg->raw2=fopen("rawPosY_QC.bin","wb");
		dlg->raw3=fopen("rawZ_QC.bin","wb");


		dlg->FileOpen_Flg=FALSE;


	}



	SenSucess=dlg->USBSend(dlg->SendDataBuffer,2);	


	//starting to read data
	if (SenSucess)
	{
		while(TRUE)
		{
			//Sleep(0);
			//process stop, finish
			if (dlg->STT_STOP)
			{
				//dlg->FlgThProc=FALSE;
				AfxEndThread(0,1);
			}
			if (dlg->STT_FINISH)
			{
				//dlg->FlgThProc=FALSE;


				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);		
				dlg->KillTimer(COUNT_STOP);



 				FILE *f1;
 				f1=fopen(_T("TotaCount1.txt"),"w");	
 				if (f1!=NULL)
 				{
 
 					fprintf(f1,"%.0f\t",double(dlg->m_CtrlData.m_Data.TotalCount));
 				}
 				fclose(f1);


				//becuase of time so we neeed to check

				dlg->Static_Mode=FALSE;
				dlg->Dynamic_Mode=FALSE;

				dlg->Stop_time=0;
				dlg->CntImg=0;

				//end


				//make sure last data is saved into file
  				if (dlg->CntPing>0/*&&dlg->Ping_Flg==FALSE*/) //last time for getting is Ping buffer
  				{
  
  					fwrite(dlg->Ping_X,1,sizeof(float)*dlg->CntPing,dlg->raw1);
  					fwrite(dlg->Ping_Y,1,sizeof(float)*dlg->CntPing,dlg->raw2);
  					fwrite(dlg->Ping_Z,1,sizeof(unsigned int)*dlg->CntPing,dlg->raw3);
  					
  				}
  
  				if (dlg->CntPong>0/*&&dlg->Pong_Flg==FALSE*/) //last time for getting is Pong buffer
  				{
  
  					fwrite(dlg->Pong_X,1,sizeof(float)*dlg->CntPong,dlg->raw1);
  					fwrite(dlg->Pong_Y,1,sizeof(float)*dlg->CntPong,dlg->raw2);
  					fwrite(dlg->Pong_Z,1,sizeof(unsigned int)*dlg->CntPong,dlg->raw3);
  
  				}



				dlg->CntPong=0;
 				dlg->CntPing=0;

				fclose(dlg->raw1);
				fclose(dlg->raw2);
				fclose(dlg->raw3); 	

				dlg->FileOpen_Flg=TRUE;

				
 
				dlg->NoIgnorePack=0;
				//if (dlg->m_Quit==FALSE)
				{
					dlg->AutoSaveData();

				}


				AfxEndThread(0,1);
				//calculate speed

			}



			//initialize buffer
			dlg->RecvBuffer=new unsigned char[2048];
			dlg->LengRecvBuffer=2048;
			

		
			ReadSucess=dlg->USBDevice->BulkInEndPt->XferData(dlg->RecvBuffer,dlg->LengRecvBuffer);

			ulRead=dlg->LengRecvBuffer;

			if (!ReadSucess)
			{
				dlg->MessageBox(_T("Read data failed. Try again."));
				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);
				AfxEndThread(0,1);
			}
			//processing data
			//size packet:512byte=8+31*16+8

			else 
			{
			
				if (dlg->firsttime==FALSE) //remove 4 first packets
				{
					dlg->UseResource(dlg->RecvBuffer,0);
					dlg->UseResource(dlg->RecvBuffer,512);
					dlg->UseResource(dlg->RecvBuffer,1024);
					dlg->UseResource(dlg->RecvBuffer,1536);
				}
				else if (dlg->firsttime==TRUE)
				{
					dlg->firsttime=FALSE;
				}
		
			}
		
	
		delete []dlg->RecvBuffer;	
		
	}

		dlg->XferThread = NULL;

		dlg->USBDevice->Close();

	}

	return TRUE;
}
 
void CQCCalDaily::SaveStopDone() //when click stop and then done
{
	KillTimer(PROG_TIMER);
	KillTimer(PROG_START);
	KillTimer(PROG_FINISH);
	KillTimer(PROG_STOP);
	KillTimer(PROG_RUNNING);
	KillTimer(PROG_WRITEBMP);
	KillTimer(PROG_WRITEDATA);		
	KillTimer(COUNT_STOP);



	FILE *f1;
	f1=fopen(_T("TotaCount1.txt"),"w");	
	if (f1!=NULL)
	{

		fprintf(f1,"%.0f\t",double(m_CtrlData.m_Data.TotalCount));
	}
	fclose(f1);


	//becuase of time so we neeed to check



	Static_Mode=FALSE;
	Dynamic_Mode=FALSE;

	Stop_time=0;
	CntImg=0;

	//end


	//make sure last data is saved into file
	if (CntPing>0/*&&dlg->Ping_Flg==FALSE*/) //last time for getting is Ping buffer
	{

		fwrite(Ping_X,1,sizeof(float)*CntPing,raw1);
		fwrite(Ping_Y,1,sizeof(float)*CntPing,raw2);
		fwrite(Ping_Z,1,sizeof(unsigned int)*CntPing,raw3);
		
	}

	if (CntPong>0/*&&dlg->Pong_Flg==FALSE*/) //last time for getting is Pong buffer
	{

		fwrite(Pong_X,1,sizeof(float)*CntPong,raw1);
		fwrite(Pong_Y,1,sizeof(float)*CntPong,raw2);
		fwrite(Pong_Z,1,sizeof(unsigned int)*CntPong,raw3);

	}



	CntPong=0;
	CntPing=0;

	fclose(raw1);
	fclose(raw2);
	fclose(raw3); 	

	FileOpen_Flg=TRUE;

	//clear memory

//  			
	

	NoIgnorePack=0;
	//if (dlg->m_Quit==FALSE)
	{
		AutoSaveData();

	}







}

void CQCCalDaily::UseResource(unsigned char *Buffer,ULONG startpt)
{

	ULONG ulRead=512;
	int forLoop;

	if (Buffer[startpt+0]=='U'&&Buffer[startpt+1]=='U'&&Buffer[startpt+2]=='U'&&Buffer[startpt+3]=='U'&&Buffer[startpt+4]=='U'&&Buffer[startpt+5]=='U'&&Buffer[startpt+6]=='U'&&Buffer[startpt+7]=='8'&&Buffer[startpt+504]=='f'&&Buffer[startpt+505]=='f'&&Buffer[startpt+506]=='f'&&Buffer[startpt+507]=='f'&&Buffer[startpt+508]=='f'&&Buffer[startpt+509]=='f'&&Buffer[startpt+510]=='f'&&Buffer[startpt+511]=='f')
	{
		Sumcont112=Sumcont112+1;
		ulRead-=8;
		for (forLoop=8;forLoop<ulRead;forLoop+=16)
		{	
			int x1,y1,x2,y2; //int =4bytes
			unsigned int z;//for 4096 channel
			
			double x,y/*,z_temp*/;

			//0x10000=256*256
			//0x100=256
			//calculate x
			x1=MSB(Buffer[startpt+forLoop+2],Buffer[startpt+forLoop+3],Buffer[startpt+forLoop+4]);
			x2=(Buffer[startpt+forLoop+5])*0x10000+(Buffer[startpt+forLoop+6])*0x100+Buffer[startpt+forLoop+7];

			//calculate y
			y1=MSBY(Buffer[startpt+forLoop+8],Buffer[startpt+forLoop+9],Buffer[startpt+forLoop+10]);
			y2=(Buffer[startpt+forLoop+11])*0x10000+(Buffer[startpt+forLoop+12])*0x100+Buffer[startpt+forLoop+13];

			//calculate z
			//z_temp=(Buffer[startpt+forLoop+14])*0x100+Buffer[startpt+forLoop+15];

			z=unsigned int((Buffer[startpt+forLoop+14])*0x100+Buffer[startpt+forLoop+15]);	

			if(x2==0) continue;
			if(y2==0) continue;

			x=double(x1)/double(x2);
			y=double(y1)/double(y2);

			

			z=int((double(z)/65536)*4096);
			if(z<0) continue;
			if(z>4095) continue;

			

// 			if(x>6||x<-6) continue;
// 			if(y>2||y<-2) continue;


			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

			int x_new=int((x+6)*100);
			int y_new=int((y+2)*100);

 			//if(x_new<0||x_new>=1201)continue;
 			//if(y_new<0||y_new>=401)continue;

			if(z<0) continue;
			if(z>4095) continue;

			float x11=float(x);
			float y11=float(y);
			unsigned int z11=unsigned int(z);

				
		

 			x=x+LUTX[y_new][x_new];
 			y=y+LUTY[y_new][x_new];
 			z=z+LUTZ[y_new][x_new];

			//compenstate energy9
			z=z+delta_chn;

 
			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

//   			if(z<Thshld1) continue;
//  			if(z>Thshld2) continue;

			if(z<0) continue;
			if(z>4095) continue;

		

			drawROI1.m_SpcData.Add(z);

			float xin=0;
			float yin=0;
			xin=float(x11);
			yin=float(y11);
			unsigned int zin=z11;		

			if (Start_Flg==TRUE &&Change_Flg==TRUE)
			{
				if (Ping_Flg==TRUE)
				{
					Ping_Flg=FALSE;
					Pong_Flg=TRUE;
				}

				else if (Pong_Flg==TRUE)
				{
					Pong_Flg=FALSE;
					Ping_Flg=TRUE;
				}

				Init_Flg=TRUE;
				Change_Flg=FALSE;

			}



			if (Start_Flg_Dicom==TRUE &&Change_Flg_Dicom==TRUE)
			{
				if (Ping_Flg_Dicom==TRUE)
				{
					Ping_Flg_Dicom=FALSE;
					Pong_Flg_Dicom=TRUE;
				}

				else if (Pong_Flg_Dicom==TRUE)
				{
					Pong_Flg_Dicom=FALSE;
					Ping_Flg_Dicom=TRUE;
				}

				Init_Flg_Dicom=TRUE;
				Change_Flg_Dicom=FALSE;

			}


// 			if(zin<Refen*0.9) continue;	
// 			if(zin>Refen*1.1) continue;

			//writing to buffer
		 //saving data to Ping Buffer

			if(z<lowThreshd) continue;	
			if(z>highThreshod) continue;

			int posx,posy;

			double rat=3;
			double tempx=(x*double(256*3)/double(12)+double(256*3)/double(2)+double(MAGSIZEX-256*3)/double(2));
			double tempy=(y*double(148*3)/double(4)+double(148*3)/double(2)+double(MAGSIZEY-148*3)/double(2));	

			//posy=int(MAGSIZEY-1-tempy);
			posy=int(tempy);
			posx=int(tempx);			



			if ((posx>d0_cut*3&&posx<(MAGSIZEX-d0_cut*3))&&(posy>d0_cut*3&&posy<MAGSIZEY-d0_cut*3)&&posy>-posx+2*d0_cut*3+dx_cut*3&&posy>posx+2*d0_cut*3+dx_cut*3-MAGSIZEX&&posy<posx+MAGSIZEY-2*d0_cut*3-dx_cut*3&&posy<-posx+MAGSIZEY+MAGSIZEX-2*d0_cut*3-dx_cut*3) 
			{
				m_CtrlData.m_Data.TotalCount++;
			}			


		
			if (Ping_Flg==TRUE)
			{
				Ping_X[CntPing]=x;
				Ping_Y[CntPing]=y;
				Ping_Z[CntPing]=z;

				CntPing++;	

				//m_CtrlData.m_Data.TotalCount++;

				m_CtrlData.m_Data.Add1(x,y,z);		

				if (Ping_Flg_Dicom==TRUE)
				{
					m_CtrlData.m_Data.AddPing(x,y,z);										
				}	

				if (Pong_Flg_Dicom==TRUE)
				{
					m_CtrlData.m_Data.AddPong(x,y,z);			
				}		
			}	

			if (Pong_Flg==TRUE)
			{

				Pong_X[CntPong]=x;
				Pong_Y[CntPong]=y;
				Pong_Z[CntPong]=z;	

				CntPong++;	
				//m_CtrlData.m_Data.TotalCount++;
				m_CtrlData.m_Data.Add1(x,y,z);		

				if (Ping_Flg_Dicom==TRUE)
				{
					m_CtrlData.m_Data.AddPing(x,y,z);										
				}	

				if (Pong_Flg_Dicom==TRUE)
				{
					m_CtrlData.m_Data.AddPong(x,y,z);			
				}		
			}		
		

			


		}
	}

	

}

BOOL CQCCalDaily::USBSend(unsigned char out[2], LONG Length)
{
	BOOL OK;

	if (USBDevice->BulkOutEndPt)
	{
		//OK=USBDevice->BulkOutEndPt->XferData(out,Length);  //sending data
		CCyControlEndPoint *ept=USBDevice->ControlEndPt;
		ept->Target=TGT_DEVICE;

		ept->ReqType=REQ_VENDOR;
		ept->Direction=DIR_TO_DEVICE;

		//1st:send 0xa4 for reset
		unsigned char out1[2];
		out1[0]=0x61;
		out1[0]=4;
		ept->ReqCode=0xa4;
		ept->Value=0x00;
		ept->Index=0;
		ept->XferData(out1,Length);


		//1st:send 0xa4 for reset		
		ept->ReqCode=0xa2;
		ept->Value=0x00;
		ept->Index=0;

		ept->XferData(out,Length);
		OK=TRUE;
	}

	else
	{
		OK=FALSE;
		MessageBox(_T("Please check that the USB cable between System and PC is properly connected"));
		KillTimer(PROG_TIMER);
		KillTimer(PROG_START);
		KillTimer(PROG_FINISH);
		KillTimer(PROG_STOP);
		KillTimer(PROG_RUNNING);
		KillTimer(PROG_WRITEBMP);
	}

	return OK;

}

int CQCCalDaily::MSB(unsigned char x1, unsigned char x2, unsigned char x3)
{
	int m=0;
	int m_temp;
	int mid;
	//check sign bit x1
	int msb=(x1)&0x80;
	//range of value:-2^23->+2^23
	mid=0x800000;//2^23	

	//0x10000=256*256
	//0x100=256
	m_temp=(x1)*0x10000+(x2)*0x100+x3;

	if (msb==0)  //positive
	{

		m=m_temp;
	}

	else //negative
	{
		int m_temp1=m_temp-mid;
		m=-(mid)+m_temp1; 
	}

	return m;

}
int CQCCalDaily::MSBY(unsigned char x1,unsigned char x2, unsigned char x3)
{
	int m=0;
	int m_temp;
	int mid;
	unsigned char x1_temp=x1&0x3F; //remove 2first bits of X1 3F=111111
	//check sign bit x1
	int msb=(x1_temp)&0x20; //0x20=binary(100000)
	//range of value:-2^23->+2^23
	mid=0x200000;//2^23	

	//0x10000=256*256
	//0x100=256
	m_temp=(x1_temp)*0x10000+(x2)*0x100+x3;

	if (msb==0)  //positive
	{

		m=m_temp;
	}

	else //negative
	{
		int m_temp1=m_temp-mid;
		m=-(mid)+m_temp1; 
	}

	return m;

}

void CQCCalDaily::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	//progess
	if(nIDEvent  == PROG_TIMER)
	{
		m_progess1.StepIt();
		//m_progess2.StepIt();
	}
	if (nIDEvent==PROG_RUNNING)
	{
		
		//smooth
		outimg=Flt_Smooth(outimg,m_CtrlData.m_Data.PosInCnt);



		//aply to table LUTU
 		for (int i=0;i<MAGSIZEY;i++)
 		{
 			for (int j=0;j<MAGSIZEX;j++)
 			{				
			//	PosInTemp[i][j]=m_CtrlData.m_Data.PosInCnt[i][j]-double(m_CtrlData.m_Data.PosInCnt[i][j])*double(LUTU[i][j]);		
				PosInTemp[i][j]=outimg[i][j]-double(outimg[i][j])*double(LUTU[i][j]);	
 			}
 
 		}		


		//resize image by summing
		
		outimg1=imgresize(PosInTemp,outimg1);
	
		//outimg2=outimg1;
	

		float maxcount=1;

		for (int i=0;i<OrginY;i++)
		{
			for (int j=0;j<OrginX;j++)
			{
				

					//if ((j>=20&&j<=240)&&(i>=20&&i<=140)&&(i>=-j+(20+20))&&(i>=j+20-240)&&(i<=j+140-20)&&(i<=-j+140+240))
					//if ((j>=16&&j<=244)&&(i>=16&&i<=144)&&(i>=-j+(16+16))&&(i>=j+16-244)&&(i<=j+144-16)&&(i<=-j+144+244))
				 if ((j>d0_cut&&j<(260-d0_cut))&&(i>d0_cut&&i<160-d0_cut)&&i>-j+2*d0_cut+dx_cut&&i>j+2*d0_cut+dx_cut-260&&i<j+160-2*d0_cut-dx_cut&&i<-j+160+260-2*d0_cut-dx_cut)      
				{
				//	outimg2[i][j]=outimg1[i][j];

					if (outimg1[i][j]>maxcount) 				
						maxcount=outimg1[i][j];	
				}
							

			}
		}

		

		//input
		for (int i=0;i<OrginY;i++)
		{
			for (int j=0;j<OrginX;j++)
			{
				//if ((j>=16&&j<=244)&&(i>=16&&i<=144)&&(i>=-j+(16+16))&&(i>=j+16-244)&&(i<=j+144-16)&&(i<=-j+144+244))
					//if ((j>=20&&j<=240)&&(i>=20&&i<=140)&&(i>=-j+(20+20))&&(i>=j+20-240)&&(i<=j+140-20)&&(i<=-j+140+240))
				if ((j>d0_cut&&j<(260-d0_cut))&&(i>d0_cut&&i<160-d0_cut)&&i>-j+2*d0_cut+dx_cut&&i>j+2*d0_cut+dx_cut-260&&i<j+160-2*d0_cut-dx_cut&&i<-j+160+260-2*d0_cut-dx_cut)   
				{
					if (outimg1[i][j]>0)
					{
						m_CtrlData.m_Data.PosSum[i][j]=float(double(outimg1[i][j])/double(maxcount))*255;
					}
				}
				

			}
		}



		m_CtrlData.RedrawWindow();
		drawROI1.RedrawWindow();


	}

	//writing data to file
	if (nIDEvent==PROG_WRITEDATA)
	{

		Start_Flg=TRUE;
		Change_Flg=TRUE;		


	}

	//writing image in here
	if (nIDEvent==PROG_WRITEBMP)
	{

		if(SaveData_Flag==FALSE)
				SaveData_Flag=TRUE;	

		Start_Flg_Dicom=TRUE;
		Change_Flg_Dicom=TRUE;

	}

	

	//991=id of start
	if (nIDEvent==PROG_START)
	{
 		KillTimer(PROG_START);
		KillTimer(PROG_TIMER);

		STT_STOP=FALSE;
		STT_FINISH=TRUE;
		STT_RUNNING=TRUE;

		//running for last time
		//because some time we cannot achive 100% because time/100
		int Poscurrent;
		Poscurrent=m_progess1.GetPos();
		int m1=100-Poscurrent;
		if (m1>0)
		{
			for (int i=0;i<m1;i++)
			{
				m_progess1.StepIt();
				//m_progess2.StepIt();

			}
		}

	}

	if (nIDEvent==PROG_STOP)
	{
		KillTimer(PROG_STOP);
		KillTimer(PROG_TIMER);
		KillTimer(PROG_RUNNING);


		STT_STOP=FALSE;
		STT_FINISH=TRUE;
		STT_RUNNING=TRUE;
		//running for last time
		int Poscurrent;
		Poscurrent=m_progess1.GetPos();
		int m1=100-Poscurrent;
		if (m1>0)
		{
			for (int i=0;i<m1;i++)
			{
				m_progess1.StepIt();
				//m_progess2.StepIt();

			}
		}
	}

	if (nIDEvent==PROG_FINISH)
	{
		KillTimer(PROG_FINISH);
		KillTimer(PROG_TIMER);
		KillTimer(PROG_RUNNING);
		KillTimer(PROG_WRITEBMP);
		CntImg=0;

		STT_STOP=FALSE;
		STT_FINISH=TRUE;
		STT_RUNNING=TRUE;
		drawROI1.m_SpcData.Clear();


		int Poscurrent;
		Poscurrent=m_progess1.GetPos();
		int m1=100-Poscurrent;
		if (m1>0)
		{
			for (int i=0;i<m1;i++)
			{
				m_progess1.StepIt();
			//	m_progess2.StepIt();

			}
		}

	}


	//new conditoon by counts
	if (nIDEvent==COUNT_STOP)
	{
		if (m_CtrlData.m_Data.TotalCount>countstop)
		{

// 			KillTimer(COUNT_STOP);
// 			KillTimer(PROG_FINISH);
// 			KillTimer(PROG_TIMER);
// 			KillTimer(PROG_RUNNING);
// 			KillTimer(PROG_WRITEBMP);
			//CntImg=0;

			STT_STOP=FALSE;
			STT_FINISH=TRUE;
			STT_RUNNING=TRUE;
		//	drawROI1.m_SpcData.Clear();


			int Poscurrent;
			Poscurrent=m_progess1.GetPos();
			int m1=100-Poscurrent;
			if (m1>0)
			{
				for (int i=0;i<m1;i++)
				{
					m_progess1.StepIt();
					//	m_progess2.StepIt();

				}
			}

			
		}
		float per=float(m_CtrlData.m_Data.TotalCount)/float(countstop)*100;

		int per1=int(per);
		m_progess1.SetPos(per1);

		timestop=timestop+1000;
		
	}

	if (nIDEvent==COUNT_PROG_WRITEBMP)
	{
	}
	CWnd::OnTimer(nIDEvent);

}

BOOL CQCCalDaily::SetParaSTop()
{

	

 	FILE *f;
	//referen energy

	f=fopen(_T("Refen_C++.txt"),"r");
	fscanf(f,"%lf",&Refen);
	fclose(f);



	f=fopen(_T("EnergyWnd.txt"),"r");	
	char* str1=new char[1000];
	fgets(str1,1000,f);
	fclose(f);
	CString Enwnd=str1;
	int m1=atoi(Enwnd);
	double e_wnd=double(m1)/100/2;
	
	lowThreshd=Refen*(1-e_wnd);

	highThreshod=Refen*(1+e_wnd);

	//check iisotope
	f=fopen(_T("Peak_center.txt"),"r");
	fgets(str1,1000,f);
	fclose(f);

	CString tmp=CString(str1);
	//CString isotope=tmp.Left(tmp.GetLength()-1);

	//CString iso1=isotope.Left(2);
	int m_peaken=atoi(tmp);
	
	ReadCoeffAB();
	int m2=1307;
	if(abs(coef_a)>0)
	{
		double delta=coef_b*coef_b-4*coef_a*(coef_c-m_peaken);
		m2=(-coef_b+sqrtf(delta))/(2*coef_a);
		//Refen=(m_peaken-coef_b)/coef_a;

	}
	else m2=double(m_peaken-coef_c)/double(coef_b);

	//int m2=1307;
	FILE *f1 ;
	f1=fopen(_T("Ref_en1.txt"),"w");
	fprintf(f1,"%d",m2);
	fclose(f1);

	if (m_peaken!=140)
	{
		ReadCoeffAB();
		//convert channel to energy based on coef_a,coef_b
		//float y_e1=coef_a*(m_RangeStart+i)+coef_b;

// 		coef_a=0.000001929;
// 		coef_b=0.11760721390555301;
// 		double coef_c=-17.020006362504354;


		if(abs(coef_a)>0)
		{
			double delta=coef_b*coef_b-4*coef_a*(coef_c-m_peaken);
			Refen=(-coef_b+sqrtf(delta))/(2*coef_a);
			//Refen=(m_peaken-coef_b)/coef_a;

		}
		else Refen=double(m_peaken-coef_c)/double(coef_b);

		int m2=Refen;
		FILE *f1 ;
		f1=fopen(_T("Ref_en1.txt"),"w");
		fprintf(f1,"%d",m2);
		fclose(f1);




		lowThreshd=Refen*(1-e_wnd);

		highThreshod=Refen*(1+e_wnd);

	}



	//read timestop

	BOOL OK;
	OK=TRUE;

	//FILE *f;
	f=fopen(_T("SelectedRow.txt"),"r");
	fseek(f,0,SEEK_SET);
	CString *str_temp=new CString [12];
	int cnt=0;
	str1=new char[1000];
	while(fgets(str1,1000,f))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);

	if (cnt>0)
	{
		CString time1=str_temp[2].Left(str_temp[2].GetLength()-5);
		int mintime=atoi(time1);
		timestop= mintime*60*1000; //convert to msecond
	}

	else OK=FALSE;


	if (e_wnd<=0||e_wnd>1)
	{
		OK=FALSE;
	}


	delete [] str1;
	delete [] str_temp;

	
	return OK;




}



BOOL CQCCalDaily::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: Add your message handler code here and/or call default
	//drawROI1.OnMouseWheel(nFlags, zDelta, pt);

	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
int CQCCalDaily::Round(float x)
{
	int m=floor(x + 0.5);
	return m;
}
void CQCCalDaily::Clear()
{
	//Code: Get and Process image
	CON_STOP=0;
	//TotalCount=0;
	SumCount=0;
	PreTime=0;

	timestop=0;
	countstop=0;
	STT_STOP=FALSE;
	STT_FINISH=FALSE;
	STT_START=FALSE;
	STT_RUNNING=TRUE;//cannot clicking 2 time consequence

	Ulstart=0;
	Ulstop=0;

	CntImg=0;
	nFrame=0;

	TimeFrm=20000; //time for one frame =10sec; unit microsecond

	Cols=260;
	Rows=160;
	SamPerPix=1;
	BitAlocate=16;
	

	FLgCk=FALSE;

	//KeepTap=TRUE;
		

	m_CtrlData.m_Data.ClearAll();
	drawROI1.m_SpcData.Clear();
 
	delta_chn=0;	

	


}
void CQCCalDaily::AutoSaveData()
{

	Static_Mode=FALSE;
	Dynamic_Mode=FALSE;

	Ping_Flg=TRUE;
	Pong_Flg=FALSE;
	Start_Flg=FALSE;
	Init_Flg=FALSE;
	Change_Flg=FALSE;


	Ping_Flg_Dicom=TRUE;
	Pong_Flg_Dicom=FALSE;
	Start_Flg_Dicom=FALSE;
	Init_Flg_Dicom=FALSE;
	Change_Flg_Dicom=FALSE;


// 
 	FILE *f;
// 
// 	f=fopen(_T("DataImgae_With_Uniform.txt"),"w");
// 	if(f != NULL)
// 	{
// 		for (int i=0;i<MAGSIZEY;i++)
// 		{
// 			for (int j=0;j<MAGSIZEX;j++)
// 			{
// 				fprintf(f,"%lf\t",PosInTemp[i][j]);
// 			}
// 			fprintf(f,"\n");
// 		}	
// 
// 		fclose(f);
// 	}



// 
// 	FILE *f1;
// 	f1=fopen(_T("TotaCount.txt"),"w");	
// 	if (f1!=NULL)
// 	{
// 
// 		fprintf(f1,"%.0f\t",double(m_CtrlData.m_Data.TotalCount));fclose(f1);
// 	}

	//save full spectrum
	
	f=fopen(_T("Energy_spectrum_QC.txt"),"w");
	if(f != NULL)
	{	
		for (int i=0;i<4096;i++)
		{			
			fprintf(f,"%ld\t",drawROI1.m_SpcData.m_ChCnt[i]);
			
		    fprintf(f,"\n");
		}	

		fclose(f);
	}
	

	NoIgnorePack=0;

	MessageBox("Data Saved successfully","Notification",MB_OK);

	if(STT_FINISH==TRUE)
	{
		SendDataBuffer[0]=0x61;
		SendDataBuffer[1]=4;

		STT_START=FALSE;
		STT_STOP=FALSE;
		STT_FINISH=FALSE;
		STT_RUNNING=TRUE;

		//write speed.txt
		FILE *f;
		f=fopen(_T("Speed.txt"),"w");	
		if (f!=NULL)
		{
			double speed;
			speed=double(m_CtrlData.m_Data.TotalCount)/double(timestop);
			fprintf(f,"%.3f\t",speed);
		}
		fclose(f);


		//saving temporary DICOM file

		//ClearAll();


		
	}
	else MessageBox(_T("Please Wait while getting data or DONE Button is cliked before"));
}

void CQCCalDaily::ClearAll()
{
	
	m_CtrlData.m_Data.ClearAll();
	drawROI1.m_SpcData.Clear();


	CntImg=0;


	//DICOMSave();

	//apply to table LUTU
	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{	
			outimg[i][j]=0;
			m_CtrlData.m_Data.PosInCnt[i][j]=0;
			m_CtrlData.m_Data.PosInCnt_Ping[i][j]=0;
			m_CtrlData.m_Data.PosInCnt_Pong[i][j]=0;
			PosInTemp[i][j]=0;
		}
	}


	for (int i=0;i<OrginY;i++)
	{
		for (int j=0;j<OrginX;j++)
		{
			outimg1[i][j]=0;
			m_CtrlData.m_Data.PosSum[i][j]=0;
		}
	}



	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{
			PosInTemp[i][j]=0;
			outimg[i][j]=0;	
			PosInTemp1[i][j]=0;
		}
	}

	for (int i=0;i<OrginY;i++)
	{
		for (int j=0;j<OrginX;j++)
		{
			outimg1[i][j]=0;
			outimg2[i][j]=0;
		}
	}



	m_CtrlData.m_Data.ClearAll();
	drawROI1.m_SpcData.Clear();
	m_CtrlData.RedrawWindow();
	drawROI1.RedrawWindow();

	delta_chn=0;

}
UINT CQCCalDaily::SaveDataFroDicom(LPVOID pParam)
{
	CQCCalDaily* dlg=(CQCCalDaily*)pParam;

	
	return TRUE;



}
UINT CQCCalDaily::WritingData(LPVOID pParam)
{

	CQCCalDaily* dlg=(CQCCalDaily*)pParam;
	
	while(TRUE)
	{
		if (dlg->STT_FINISH==TRUE||dlg->STT_STOP==TRUE)
		{
			
			AfxEndThread(0,1);
		}

		if (dlg->Start_Flg==TRUE&&dlg->Init_Flg==TRUE)
		{
				//write Ping buffer
			if (dlg->Ping_Flg==FALSE)
			{
				

				int s1=fwrite(dlg->Ping_X,1,sizeof(float)*dlg->CntPing,dlg->raw1);
				int s2=fwrite(dlg->Ping_Y,1,sizeof(float)*dlg->CntPing,dlg->raw2);
				int s3=fwrite(dlg->Ping_Z,1,sizeof(unsigned int)*dlg->CntPing,dlg->raw3);	
				

				dlg->CntPing=0;
			
			}

			//write Pong buffer


			if (dlg->Pong_Flg==FALSE)
			{
				

				int s1=fwrite(dlg->Pong_X,1,sizeof(float)*dlg->CntPong,dlg->raw1);
				int s2=fwrite(dlg->Pong_Y,1,sizeof(float)*dlg->CntPong,dlg->raw2);
				int s3=fwrite(dlg->Pong_Z,1,sizeof(unsigned int)*dlg->CntPong,dlg->raw3);	

			

				dlg->CntPong=0;
			
			}
			

			dlg->Start_Flg=FALSE;
			dlg->Init_Flg=FALSE;

		}

		
	}

	return TRUE;
}




UINT CQCCalDaily::USBRecv1(LPVOID pParam)
{

	CQCCalDaily* dlg=(CQCCalDaily*)pParam;
	BOOL SenSucess;
	BOOL ReadSucess=FALSE;
	ULONG ulRead;
	int forLoop;
	int CountPack=0;


	if (dlg->FileOpen_Flg==TRUE)
	{
		//set max speed=500 kps
		//in 5second, buffer needed for storing is 500.000*5=2.5M



		dlg->raw1=fopen("rawPosX_QC.bin","wb");
		dlg->raw2=fopen("rawPosY_QC.bin","wb");
		dlg->raw3=fopen("rawZ_QC.bin","wb");


		dlg->FileOpen_Flg=FALSE;


	}



	FILE *raw11,*raw22,*raw33;	

	raw11=fopen("rawPosX_Flood_60Min_20140102.bin","rb");
	raw22=fopen("rawPosY_Flood_60Min_20140102.bin","rb");
	raw33=fopen("rawZ_Flood_60Min_20140102.bin","rb");


	//SenSucess=dlg->USBSend(dlg->SendDataBuffer,2);	

	SenSucess=1;
	//starting to read data
	if (SenSucess)
	{
		while(TRUE)
		{
			//Sleep(0);
			//process stop, finish
			if (dlg->STT_STOP)
			{
				//dlg->FlgThProc=FALSE;
				AfxEndThread(0,1);
			}
			if (dlg->STT_FINISH)
			{
				//dlg->FlgThProc=FALSE;


				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);		
				dlg->KillTimer(COUNT_STOP);



				FILE *f1;
				f1=fopen(_T("TotaCount1.txt"),"w");	
				if (f1!=NULL)
				{

					fprintf(f1,"%.0f\t",double(dlg->m_CtrlData.m_Data.TotalCount));
				}
				fclose(f1);


				//becuase of time so we neeed to check			


				dlg->Static_Mode=FALSE;
				dlg->Dynamic_Mode=FALSE;

				dlg->Stop_time=0;
				dlg->CntImg=0;

				//end


				//make sure last data is saved into file
				if (dlg->CntPing>0/*&&dlg->Ping_Flg==FALSE*/) //last time for getting is Ping buffer
				{

					fwrite(dlg->Ping_X,1,sizeof(float)*dlg->CntPing,dlg->raw1);
					fwrite(dlg->Ping_Y,1,sizeof(float)*dlg->CntPing,dlg->raw2);
					fwrite(dlg->Ping_Z,1,sizeof(unsigned int)*dlg->CntPing,dlg->raw3);

				}

				if (dlg->CntPong>0/*&&dlg->Pong_Flg==FALSE*/) //last time for getting is Pong buffer
				{

					fwrite(dlg->Pong_X,1,sizeof(float)*dlg->CntPong,dlg->raw1);
					fwrite(dlg->Pong_Y,1,sizeof(float)*dlg->CntPong,dlg->raw2);
					fwrite(dlg->Pong_Z,1,sizeof(unsigned int)*dlg->CntPong,dlg->raw3);

				}



				dlg->CntPong=0;
				dlg->CntPing=0;

				fclose(dlg->raw1);
				fclose(dlg->raw2);
				fclose(dlg->raw3); 	

				dlg->FileOpen_Flg=TRUE;



				dlg->NoIgnorePack=0;
				//if (dlg->m_Quit==FALSE)
				{
					dlg->AutoSaveData();

				}


				AfxEndThread(0,1);
				//calculate speed

			}



			//read data

			Sleep(0.1);

			float x,y;
			double xzom1,yzom1;
			unsigned int z;//for 4096 channel

			if(feof(raw33))
			{
				fseek(raw11,0,SEEK_SET);
				fseek(raw22,0,SEEK_SET);
				fseek(raw33,0,SEEK_SET);
				//dlg->STT_FINISH=TRUE;
			}


			fread(&x,1,sizeof(float),raw11);
			fread(&y,1,sizeof(float),raw22);
			fread(&z,1,sizeof(unsigned int),raw33);

			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

			int x_new=int((x+6)*100);
			int y_new=int((y+2)*100);



			//if(x_new<0||x_new>=1201)continue;
			//if(y_new<0||y_new>=401)continue;

			if(z<0) continue;
			if(z>4095) continue;


			float x11=float(x);
			float y11=float(y);
			unsigned int z11=unsigned int(z);


			x=x+dlg->LUTX[y_new][x_new];
			y=y+dlg->LUTY[y_new][x_new];
			z=z+dlg->LUTZ[y_new][x_new];		

			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

			//compenstate energy9
			z=z+dlg->delta_chn;


			if(z<0) continue;
			if(z>4095) continue;


			dlg->drawROI1.m_SpcData.Add(z);

			float xin=0;
			float yin=0;
			xin=float(x11);
			yin=float(y11);
			unsigned int zin=z11;		

			if (dlg->Start_Flg==TRUE &&dlg->Change_Flg==TRUE)
			{
				if (dlg->Ping_Flg==TRUE)
				{
					dlg->Ping_Flg=FALSE;
					dlg->Pong_Flg=TRUE;
				}

				else if (dlg->Pong_Flg==TRUE)
				{
					dlg->Pong_Flg=FALSE;
					dlg->Ping_Flg=TRUE;
				}

				dlg->Init_Flg=TRUE;
				dlg->Change_Flg=FALSE;

			}


		
			if (dlg->Start_Flg_Dicom==TRUE &&dlg->Change_Flg_Dicom==TRUE)
			{
				if (dlg->Ping_Flg_Dicom==TRUE)
				{
					dlg->Ping_Flg_Dicom=FALSE;
					dlg->Pong_Flg_Dicom=TRUE;
				}

				else if (dlg->Pong_Flg_Dicom==TRUE)
				{
					dlg->Pong_Flg_Dicom=FALSE;
					dlg->Ping_Flg_Dicom=TRUE;
				}

				dlg->Init_Flg_Dicom=TRUE;
				dlg->Change_Flg_Dicom=FALSE;

			}



			if(z<dlg->lowThreshd) continue;	
			if(z>dlg->highThreshod) continue;

			int posx,posy;

			double rat=3;
			double tempx=(x*double(256*3)/double(12)+double(256*3)/double(2)+double(MAGSIZEX-256*3)/double(2));
			double tempy=(y*double(148*3)/double(4)+double(148*3)/double(2)+double(MAGSIZEY-148*3)/double(2));	

			//posy=int(MAGSIZEY-1-tempy);
			posy=int(tempy);
			posx=int(tempx);			
				
			
			
			if ((posx>d0_cut*3&&posx<(MAGSIZEX-d0_cut*3))&&(posy>d0_cut*3&&posy<MAGSIZEY-d0_cut*3)&&posy>-posx+2*d0_cut*3+dx_cut*3&&posy>posx+2*d0_cut*3+dx_cut*3-MAGSIZEX&&posy<posx+MAGSIZEY-2*d0_cut*3-dx_cut*3&&posy<-posx+MAGSIZEY+MAGSIZEX-2*d0_cut*3-dx_cut*3) 
			{
				dlg->m_CtrlData.m_Data.TotalCount++;
			}			


			if (dlg->Ping_Flg==TRUE)
			{
				dlg->Ping_X[dlg->CntPing]=x;
				dlg->Ping_Y[dlg->CntPing]=y;
				dlg->Ping_Z[dlg->CntPing]=z;

				dlg->CntPing++;	

				//dlg->m_CtrlData.m_Data.TotalCount++;

				dlg->m_CtrlData.m_Data.Add1(x,y,z);		

				if (dlg->Ping_Flg_Dicom==TRUE)
				{
					dlg->m_CtrlData.m_Data.AddPing(x,y,z);										
				}	

				if (dlg->Pong_Flg_Dicom==TRUE)
				{
					dlg->m_CtrlData.m_Data.AddPong(x,y,z);			
				}		
			}	

			if (dlg->Pong_Flg==TRUE)
			{

				dlg->Pong_X[dlg->CntPong]=x;
				dlg->Pong_Y[dlg->CntPong]=y;
				dlg->Pong_Z[dlg->CntPong]=z;	

				dlg->CntPong++;	
				//dlg->m_CtrlData.m_Data.TotalCount++;
				dlg->m_CtrlData.m_Data.Add1(x,y,z);		

				if (dlg->Ping_Flg_Dicom==TRUE)
				{
					dlg->m_CtrlData.m_Data.AddPing(x,y,z);										
				}	

				if (dlg->Pong_Flg_Dicom==TRUE)
				{
					dlg->m_CtrlData.m_Data.AddPong(x,y,z);			
				}		
			}		

		}

		dlg->XferThread = NULL;

		//dlg->USBDevice->Close();

	}



	/*CAcqSubTab* dlg=(CAcqSubTab*)pParam;
	BOOL SenSucess;
	BOOL ReadSucess;
	ULONG ulRead;
	int forLoop;
	int CountPack=0;


	if (dlg->STT_STOP==FALSE)
	{
		//set max speed=500 kps
		//in 5second, buffer needed for storing is 500.000*5=2.5M

		dlg->raw1=fopen("rawPosX.bin","wb");
		dlg->raw2=fopen("rawPosY.bin","wb");
		dlg->raw3=fopen("rawZ.bin","wb");

		dlg->Ping_X= new float[30000000];
		dlg->Pong_X= new float[30000000];

		dlg->Ping_Y=new float[30000000];
		dlg->Pong_Y= new float[30000000];

		dlg->Ping_Z=new unsigned int [30000000];
		dlg->Pong_Z=new unsigned int [30000000];

		for(int i=0;i<30000000;i++)
		{
			dlg->Ping_X[i]=0;
			dlg->Pong_X[i]=0;

			dlg->Ping_Y[i]=0;
			dlg->Pong_Y[i]=0;

			dlg->Ping_Z[i]=0;
			dlg->Pong_Z[i]=0;
		}

	}

	//send head to Hardware
	//SenSucess=dlg->USBSend(dlg->SendDataBuffer,2);	

	//starting to read data

	FILE *raw11,*raw22,*raw33;	

	raw11=fopen("rawPosX_Thyroid_1hr.bin","rb");
	raw22=fopen("rawPosY_Thyroid_1hr.bin","rb");
	raw33=fopen("rawZ_Thyroid_1hr.bin","rb");



	if (TRUE)
	{
		while(TRUE)
		{


			//Sleep(1);

			float x,y;
			double xzom1,yzom1;
			unsigned int z;//for 4096 channel

			if(feof(raw33))
			{
				fseek(raw11,0,SEEK_SET);
				fseek(raw22,0,SEEK_SET);
				fseek(raw33,0,SEEK_SET);
				//dlg->STT_FINISH=TRUE;
			}


			fread(&x,1,sizeof(float),raw11);
			fread(&y,1,sizeof(float),raw22);
			fread(&z,1,sizeof(unsigned int),raw33);


			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

			int x_new=int((x+6)*100);
			int y_new=int((y+2)*100);

			//if(x_new<0||x_new>=1201)continue;
			//if(y_new<0||y_new>=401)continue;

			if(z<0) continue;
			if(z>4095) continue;


			float x11=float(x);
			float y11=float(y);
			unsigned int z11=unsigned int(z);


			x=x+dlg->LUTX[y_new][x_new];
			y=y+dlg->LUTY[y_new][x_new];
			z=z+dlg->LUTZ[y_new][x_new];



			if(x>6||x<-6) continue;
			if(y>2||y<-2) continue;

	
			if(z<0) continue;
			if(z>4095) continue;


			dlg->drawROI1.m_SpcData.Add(z);

			float xin=0;
			float yin=0;
			xin=float(x11);
			yin=float(y11);
			unsigned int zin=z11;		

			if (dlg->Start_Flg==TRUE &&dlg->Change_Flg==TRUE)
			{
				if (dlg->Ping_Flg==TRUE)
				{
					dlg->Ping_Flg=FALSE;
					dlg->Pong_Flg=TRUE;
				}

				else if (dlg->Pong_Flg==TRUE)
				{
					dlg->Pong_Flg=FALSE;
					dlg->Ping_Flg=TRUE;
				}

				dlg->Init_Flg=TRUE;
				dlg->Change_Flg=FALSE;

			}


			// 			if(zin<Refen*0.9) continue;	
			// 			if(zin>Refen*1.1) continue;

			//writing to buffer
			//saving data to Ping Buffer

			if (dlg->Ping_Flg==TRUE&&dlg->CntPing<10000000)
			{
				dlg->Ping_X[dlg->CntPing]=xin;
				dlg->Ping_Y[dlg->CntPing]=yin;
				dlg->Ping_Z[dlg->CntPing]=zin;

				dlg->CntPing++;	

				dlg->m_CtrlData.m_Data.TotalCount++;


				if(z<dlg->Refen*0.9) continue;	
				if(z>dlg->Refen*1.1) continue;


				dlg->m_CtrlData.m_Data.Add1(x,y,z);
				//drawROI1.m_SpcData.Add(z);									
			}	

			if (dlg->Pong_Flg==TRUE&&dlg->CntPong<10000000)
			{
				dlg->Pong_X[dlg->CntPong]=xin;
				dlg->Pong_Y[dlg->CntPong]=yin;
				dlg->Pong_Z[dlg->CntPong]=zin;



				dlg->CntPong++;	

				dlg->m_CtrlData.m_Data.TotalCount++;

				if(z<dlg->Refen*0.9) continue;	
				if(z>dlg->Refen*1.1) continue;


				dlg->m_CtrlData.m_Data.Add1(x,y,z);
				//drawROI1.m_SpcData.Add(z);
			}		




			if (dlg->STT_FINISH)
			{

				fclose(raw11);
				fclose(raw22);
				fclose(raw33); 		

				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);		 	



				FILE *f1;
				f1=fopen(_T("TotaCount1.txt"),"w");	
				if (f1!=NULL)
				{

					fprintf(f1,"%.0f\t",double(dlg->m_CtrlData.m_Data.TotalCount));
				}
				fclose(f1);



				dlg->CntPong=0;
				dlg->CntPing=0;

				fclose(dlg->raw1);
				fclose(dlg->raw2);
				fclose(dlg->raw3); 	

				//clear memory
				if (dlg->Ping_X)
				{
					delete []dlg->Ping_X;
					dlg->Ping_X=0;

					delete []dlg->Pong_X;
					dlg->Pong_X=0;

					delete []dlg->Ping_Y;
					dlg->Ping_Y=0;

					delete []dlg->Pong_Y;
					dlg->Pong_Y=0;

					delete []dlg->Ping_Z;
					dlg->Ping_Z=0;

					delete []dlg->Pong_Z;
					dlg->Pong_Z=0;

				}



				dlg->NoIgnorePack=0;
				dlg->AutoSaveData();


				AfxEndThread(0,1);





			}


	
		}



	
	}


	*/
	return TRUE;
}
void CQCCalDaily::ReadLUTTable()
{
		
		LUTX=new double *[401];
		LUTY=new double *[401];
		LUTZ=new double *[401];

		for (int i=0;i<401;i++)
		{
			LUTX[i]=new double [1201];
			LUTY[i]=new double [1201];
			LUTZ[i]=new double [1201];

		}

		for (int i=0;i<401;i++)
		{
			for (int j=0;j<1201;j++)
			{
				LUTX[i][j]=0;
				LUTY[i][j]=0;
				LUTZ[i][j]=0;

			}
		}

		LUTX=ReadTaFile_Binary("LUTX.bin",LUTX,1201,401);	
		LUTY=ReadTaFile_Binary("LUTY.bin",LUTY,1201,401);	
		LUTZ=ReadTaFile_Binary("LUTZ.bin",LUTZ,1201,401);	


		//LUTU 
		LUTU=new double *[MAGSIZEY];


		for (int i=0;i<MAGSIZEY;i++)	
		{
			LUTU[i]=new double[MAGSIZEX];		
		}

		for (int i=0;i<MAGSIZEY;i++)
		{
			for (int j=0;j<MAGSIZEX;j++)
			{
				LUTU[i][j]=0;	
			
			}
		}

		LUTU=ReadTaFile_Binary("LUTU.bin",LUTU,MAGSIZEX,MAGSIZEY);	

	



		outimg=new double *[MAGSIZEY];
		PosInTemp=new float *[MAGSIZEY];
		PosInTemp1=new float *[MAGSIZEY];

		for (int i=0;i<MAGSIZEY;i++)
		{
			outimg[i]=new double [MAGSIZEX];
			PosInTemp[i]=new float [MAGSIZEX];
			PosInTemp1[i]=new float [MAGSIZEX];
		}


		outimg1=new float *[OrginY];
		for (int i=0;i<OrginY;i++)
			outimg1[i]=new float [OrginX];

		outimg2=new float *[OrginY];
		for (int i=0;i<OrginY;i++)
			outimg2[i]=new float [OrginX];


		for (int i=0;i<MAGSIZEY;i++)
		{
			for (int j=0;j<MAGSIZEX;j++)
			{
				PosInTemp[i][j]=0;
				outimg[i][j]=0;	
				PosInTemp1[i][j]=0;
			}
		}

		for (int i=0;i<OrginY;i++)
		{
			for (int j=0;j<OrginX;j++)
			{
				outimg1[i][j]=0;
				outimg2[i][j]=0;
			}
		}


	
		Ping_X= new float[10000000];
		Pong_X= new float[10000000];

		Ping_Y=new float[10000000];
		Pong_Y= new float[10000000];

		Ping_Z=new unsigned int [10000000];
		Pong_Z=new unsigned int [10000000];

		for(int i=0;i<10000000;i++)
		{
			Ping_X[i]=0;
			Pong_X[i]=0;

			Ping_Y[i]=0;
			Pong_Y[i]=0;

			Ping_Z[i]=0;
			Pong_Z[i]=0;
		}


}
void CQCCalDaily::SetTimePart()
{
	FILE *f1 ;
	f1=fopen(_T("dz_moving.txt"),"r");
	fscanf(f1,"%d",&delta_chn);
	fclose(f1);

	m_Quit=FALSE;
	STT_START=TRUE;
	STT_RUNNING=FALSE;
	if (STT_FINISH==TRUE)
	{
		m_CtrlData.m_Data.ClearAll();
		drawROI1.m_SpcData.Clear();
		m_CtrlData.RedrawWindow();
		drawROI1.RedrawWindow();

		if (Static_Mode==TRUE)
		{
			TimeFrm=timestop;
		}
		
		nFrame=timestop/TimeFrm;

		FILE *f;
		f=fopen(_T("NoFrame.txt"),"w");
		fprintf(f,"%d\n",nFrame);
		fclose(f);

		f=fopen(_T("TimeFrame.txt"),"w");
		fprintf(f,"%d\n",TimeFrm);
		fclose(f);

		//GET time location
		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));


		f=fopen(_T("AcqTime.txt"),"w");
		fprintf(f,"%s\n",m_strtime);
		fclose(f);


		int nFrameSize = Cols * Rows; //short,2 bytes
		int nLength = nFrame * nFrameSize;



		//click new progess
		STT_FINISH=FALSE;
		SetTimer(PROG_FINISH,timestop,NULL);
		SetTimer(PROG_TIMER,(timestop)/100,NULL);
	}

	//why using time in here?
	//answer:using for calculate progressing time
	if (STT_STOP==FALSE)
	{
		m_CtrlData.m_Data.ClearAll();
		drawROI1.m_SpcData.Clear();
		m_CtrlData.RedrawWindow();
		drawROI1.RedrawWindow();

		if (Static_Mode==TRUE)
		{
			TimeFrm=timestop;
		}


		nFrame=timestop/TimeFrm;

		FILE *f;
		f=fopen(_T("NoFrame.txt"),"w");
		fprintf(f,"%d\n",nFrame);
		fclose(f);

		f=fopen(_T("TimeFrame.txt"),"w");
		fprintf(f,"%d\n",TimeFrm);
		fclose(f);

		//GET time location
		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));


		f=fopen(_T("AcqTime.txt"),"w");
		fprintf(f,"%s\n",m_strtime);
		fclose(f);


		int nFrameSize = Cols * Rows; //short,2 bytes
		int nLength = nFrame * nFrameSize;



		//SetTimer(PROG_START,timestop,NULL);
		SetTimer(PROG_START,timestop,NULL);
		SetTimer(PROG_TIMER,(timestop)/100,NULL);
		//SetTimer(PROG_WRITEBMP,TimeFrm-10,NULL);

		//SetTimer(PROG_WRITEBMP,TimeFrm-10,NULL);

		SYSTEMTIME sSysTime;
		GetSystemTime(&sSysTime);
		Ulstart=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;

	}
	else 
	{
		STT_STOP=FALSE;
		ULONG Ulnow;//time for running after cliking stop
		Ulnow=Ulstop-Ulstart;
		SetTimer(PROG_STOP,timestop-Ulnow,NULL);
		//get how many percent we maitain
		int PosCurent=m_progess1.GetPos();

		SetTimer(PROG_TIMER,(timestop-Ulnow)/((100-PosCurent)),NULL);

		int nFrame=double(timestop)/double(TimeFrm);

		//SetTimer(PROG_WRITEBMP,(timestop-Ulnow)/(nFrame-CntImg)-100,NULL);
	}


	SetTimer(PROG_RUNNING,5000,NULL);
	SetTimer(PROG_WRITEDATA,3000,NULL);	

	if (Dynamic_Mode==TRUE)
	{
		SetTimer(PROG_WRITEBMP,TimeFrm,NULL);
	}
	
	AfxBeginThread(WritingData,this);
	//AfxBeginThread(SaveDataFroDicom,this);



}




void CQCCalDaily::ReadIPandPort()
{
	CString  tmp;
	// from 1=USB	
	FILE *f;
	char* str1=new char[1000];
	f=fopen(_T("ipadress.txt"),"r");	
	fgets(str1,1000,f);
	tmp=CString(str1);	
	fclose(f);
	delete []str1;

	IP_adress=tmp.Left(tmp.GetLength()-1);

	str1=new char[1000];
	f=fopen(_T("ip_port.txt"),"r");
	fgets(str1,1000,f);
	tmp=CString(str1);	
	fclose(f);
	delete []str1;


	CString stp1=tmp.Left(tmp.GetLength()-1);

	IP_Port=atoi(stp1);

}

 UINT CQCCalDaily::ClientSocketReceiv(LPVOID pParam)
{

	CQCCalDaily* dlg=(CQCCalDaily*)pParam;
	int SenSucess;
	int ReadSucess;
	ULONG ulRead;
	int forLoop;
	int CountPack=0;

 
 	if (dlg->FileOpen_Flg==TRUE)
 	{
 		//set max speed=500 kps
 		//in 5second, buffer needed for storing is 500.000*5=2.5M
 
 
 
 		dlg->raw1=fopen("rawPosX.bin","wb");
 		dlg->raw2=fopen("rawPosY.bin","wb");
 		dlg->raw3=fopen("rawZ.bin","wb");

		dlg->FileOpen_Flg=FALSE;
 

 
 	}

	char szTime[100];
	sprintf_s(szTime,"U2AA");
	SenSucess=send(dlg->m_sock,szTime,(int)strlen(szTime),0);




	
	//starting to read data
	if (SenSucess!=SOCKET_ERROR)
	{
		while(TRUE)
		{
			if (dlg->STT_STOP)
			{
				//dlg->FlgThProc=FALSE;
				char szTime1[100];
				sprintf_s(szTime1,"U2AB");

				int SenSucess1=send(dlg->m_sock,szTime1,(int)strlen(szTime1),0);
				closesocket(dlg->m_sock);
				AfxEndThread(0,1);
			}

			if (dlg->STT_FINISH )
			{
				
				char szTime1[100];
				sprintf_s(szTime1,"U2AB");
				
				int SenSucess1=send(dlg->m_sock,szTime1,(int)strlen(szTime1),0);
				
				if (SenSucess1!=SOCKET_ERROR)
				{

					closesocket(dlg->m_sock);
				}
				
				//dlg->FlgThProc=FALSE;

				dlg->KillTimer(COUNT_STOP);
				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);		 	
				dlg->KillTimer(COUNT_STOP);


				FILE *f1;
				f1=fopen(_T("TotaCount1.txt"),"w");	
				if (f1!=NULL)
				{

					fprintf(f1,"%.0f\t",double(dlg->m_CtrlData.m_Data.TotalCount));
				}
				fclose(f1);

				

				//becuase of time so we neeed to check

				


				dlg->Static_Mode=FALSE;
				dlg->Dynamic_Mode=FALSE;

				dlg->Stop_time=0;
				dlg->CntImg=0;


				//make sure last data is saved into file
				if (dlg->CntPing>0/*&&dlg->Ping_Flg==FALSE*/) //last time for getting is Ping buffer
				{

					fwrite(dlg->Ping_X,1,sizeof(float)*dlg->CntPing,dlg->raw1);
					fwrite(dlg->Ping_Y,1,sizeof(float)*dlg->CntPing,dlg->raw2);
					fwrite(dlg->Ping_Z,1,sizeof(unsigned int)*dlg->CntPing,dlg->raw3);

				}

				if (dlg->CntPong>0/*&&dlg->Pong_Flg==FALSE*/) //last time for getting is Pong buffer
				{

					fwrite(dlg->Pong_X,1,sizeof(float)*dlg->CntPong,dlg->raw1);
					fwrite(dlg->Pong_Y,1,sizeof(float)*dlg->CntPong,dlg->raw2);
					fwrite(dlg->Pong_Z,1,sizeof(unsigned int)*dlg->CntPong,dlg->raw3);

				}



				dlg->CntPong=0;
				dlg->CntPing=0;

				fclose(dlg->raw1);
				fclose(dlg->raw2);
				fclose(dlg->raw3); 	

				dlg->FileOpen_Flg=TRUE;

// 				//clear memory
// 				if (dlg->Ping_X)
// 				{
// 					delete []dlg->Ping_X;
// 					dlg->Ping_X=0;
// 
// 					delete []dlg->Pong_X;
// 					dlg->Pong_X=0;
// 
// 					delete []dlg->Ping_Y;
// 					dlg->Ping_Y=0;
// 
// 					delete []dlg->Pong_Y;
// 					dlg->Pong_Y=0;
// 
// 					delete []dlg->Ping_Z;
// 					dlg->Ping_Z=0;
// 
// 					delete []dlg->Pong_Z;
// 					dlg->Pong_Z=0;
// 
// 					dlg->firsttime=TRUE;
// 
// 					dlg->Frist_Packet=0;
// 
// 					dlg->KeepTap=FALSE;
// 
// 				}



				//dlg->m_pClientSocket.Send("U2AA",4,0);

				//	dlg->m_pClientSocket.ShutDown();
				//dlg->m_pClientSocket.Close();

				dlg->NoIgnorePack=0;
				//if (dlg->m_Quit==FALSE)
				{
					dlg->AutoSaveData();
				}
				

				//close socket

// 				char szTime1[100];
// 				sprintf_s(szTime1,"U2AB");
// 				int SenSucess1=send(dlg->m_sock,szTime1,(int)strlen(szTime1),0);
// 				if (SenSucess1!=SOCKET_ERROR)
// 				{
// 					closesocket(dlg->m_sock);
// 				}


				
				AfxEndThread(0,1);
				//calculate speed

			}		

			//initialize buffer
			dlg->RecvBuffer=new unsigned char[512];
			dlg->LengRecvBuffer=512;

			//2014.4.30 S.DJ
			int ReadSucess1;
			if(dlg->m_sock!=INVALID_SOCKET)
			{
				
				ReadSucess1=recv(dlg->m_sock,(char *)dlg->RecvBuffer,dlg->LengRecvBuffer,0);
			}
			//ReadSucess1=1;

			//Sleep(1000);

			if (ReadSucess1==SOCKET_ERROR)
			{
				dlg->MessageBox(_T("Read data failed. Try again."));
				dlg->KillTimer(PROG_TIMER);
				dlg->KillTimer(PROG_START);
				dlg->KillTimer(PROG_FINISH);
				dlg->KillTimer(PROG_STOP);
				dlg->KillTimer(PROG_RUNNING);
				dlg->KillTimer(PROG_WRITEBMP);
				dlg->KillTimer(PROG_WRITEDATA);
				AfxEndThread(0,1);
			}

			else
			{

				if(dlg->firsttime==FALSE)
				{
					dlg->UseResource(dlg->RecvBuffer, 0);
					


				}
				else if (dlg->firsttime==TRUE)
				{
					dlg->Frist_Packet=dlg->Frist_Packet+1;

					if (dlg->Frist_Packet==4)
					{
						dlg->firsttime=FALSE;
					}
				}	

				
			}		

				
			delete []dlg->RecvBuffer;
		}
	}
	return 0;

}
 void  CQCCalDaily::InitializeSOCK()
 {
	// m_sock=new SOCKET;

	 m_sock=socket(PF_INET,SOCK_STREAM,IPPROTO_TCP);
	 
	 if (m_sock==INVALID_SOCKET)
	 {

		 MessageBox(_T("Initilize socket error"));
		 exit(0);
	 }
	 else
	 {
		 struct sockaddr_in addr;
		 addr.sin_family=AF_INET;
		 addr.sin_port=htons(IP_Port);
		 addr.sin_addr.s_addr=inet_addr(IP_adress);

		 if (connect(m_sock,(struct sockaddr*)&addr,sizeof(addr))==SOCKET_ERROR)
		 {
			 MessageBox(_T("Initilize socket error"));
			 exit(0);
		 }

	 }


// 
// 		 USBDevice = new CCyUSBDevice(m_hWnd);
// 	 //attempt to open device #0 because always have only one device
// 	 //check if there is a device is a device available and if device 0 is not already open
// 	 if(USBDevice->DeviceCount()&&(!USBDevice->Open(0)))
// 	 {
// 		 USBDevice->Reset();
// 		 USBDevice->Open(0);
// 	 }
// 
// 	 //check device open or not open
// 	 if (!USBDevice->IsOpen())
// 	 {
// 		 MessageBox(_T("Please check USB cable and restart TB program"));
// 		 exit(0);
// 	 }


 }

 void CQCCalDaily::OnClose()
 {
	 // TODO: Add your message handler code here and/or call default

	 CWnd::OnClose();
 }

 BOOL CQCCalDaily::DestroyWindow()
 {
	 // TODO: Add your specialized code here and/or call the base class

	 return CWnd::DestroyWindow();
 }
int CQCCalDaily::SocektClose()
 {

	 char szTime1[100];
	 sprintf_s(szTime1,"U2AB");

	 int SenSucess1=send(m_sock,szTime1,(int)strlen(szTime1),0);
	 closesocket(m_sock);
		
	 return 1;
 }

BOOL CQCCalDaily::SetParaSTop1()
{

	
 	FILE *f;
	//referen energy

	f=fopen(_T("Refen_C++.txt"),"r");
	fscanf(f,"%lf",&Refen);
	fclose(f);


	f=fopen(_T("EnergyWnd.txt"),"r");	
	char* str1=new char[1000];
	fgets(str1,1000,f);
	fclose(f);
	CString Enwnd=str1;
	int m1=atoi(Enwnd);
	double e_wnd=double(m1)/100/2;
	
	lowThreshd=Refen*(1-e_wnd);

	highThreshod=Refen*(1+e_wnd);


	//check iisotope
	f=fopen(_T("Peak_center.txt"),"r");
	fgets(str1,1000,f);
	fclose(f);

	CString tmp=CString(str1);
	//CString isotope=tmp.Left(tmp.GetLength()-1);

	//CString iso1=isotope.Left(2);
	int m_peaken=atoi(tmp);

	ReadCoeffAB();
	int m2=1307;
	if(abs(coef_a)>0)
	{
		double delta=coef_b*coef_b-4*coef_a*(coef_c-m_peaken);
		m2=(-coef_b+sqrtf(delta))/(2*coef_a);
		//Refen=(m_peaken-coef_b)/coef_a;

	}
	else m2=double(m_peaken-coef_c)/double(coef_b);

	//int m2=1307;
	FILE *f1 ;
	f1=fopen(_T("Ref_en1.txt"),"w");
	fprintf(f1,"%d",m2);
	fclose(f1);

	if (m_peaken!=140)
	{
		ReadCoeffAB();
		//convert channel to energy based on coef_a,coef_b
		//float y_e1=coef_a*(m_RangeStart+i)+coef_b;

// 		coef_a=0.000001929;
// 		coef_b=0.11760721390555301;
// 		double coef_c=-17.020006362504354;


		//update for KIRAM 20140707
		//we dont know Coeff_a,Coef_b,Coef_c

		
		if(abs(coef_a)>0)
		{
			double delta=coef_b*coef_b-4*coef_a*(coef_c-m_peaken);
			Refen=(-coef_b+sqrtf(delta))/(2*coef_a);
			//Refen=(m_peaken-coef_b)/coef_a;

		}
		else Refen=double(m_peaken-coef_c)/double(coef_b);
		

		int m2=Refen;
		FILE *f1 ;
		f1=fopen(_T("Ref_en1.txt"),"w");
		fprintf(f1,"%d",m2);
		fclose(f1);

		lowThreshd=Refen*(1-e_wnd);

		highThreshod=Refen*(1+e_wnd);

	}



	//read timestop

	BOOL OK;
	OK=TRUE;

	//FILE *f;
	f=fopen(_T("SelectedRow.txt"),"r");
	fseek(f,0,SEEK_SET);
	CString *str_temp=new CString [12];
	int cnt=0;
	str1=new char[1000];
	while(fgets(str1,1000,f))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);


	if (cnt>0)
	{
		CString str1,str2;
		str1=str_temp[2].Right(4);
		str2=str_temp[2].Right(7);
		
		if (StrCmp(str1,"mins")==0)
		{
			CString time1=str_temp[2].Left(str_temp[2].GetLength()-5);
			int mintime=atoi(time1);
			timestop= mintime*60*1000; //convert to msecond

			Stop_time=1;

		}

		if (StrCmp(str2,"Kcounts")==0)
		{
			CString count1=str_temp[2].Left(str_temp[2].GetLength()-8);
			int mintime=atoi(count1);
			countstop= mintime*1000; //convert to msecond

			Stop_time=2;
		}

		if (StrCmp(str2,"Mcounts")==0)
		{
			CString count1=str_temp[2].Left(str_temp[2].GetLength()-8);
			int mintime=atoi(count1);
			countstop= mintime*1000*1000; //convert to msecond

			Stop_time=2;
		}

		
	}

	else OK=FALSE;


	if (e_wnd<=0||e_wnd>1)
	{
		OK=FALSE;
	}


	delete [] str1;
	delete [] str_temp;

	
	return OK;




	/*
	double speed=10;//cps=100



	BOOL OK;
	OK=TRUE;


	FILE *f;
	f=fopen(_T("StopAllInfor.txt"),"r");
	fseek(f,0,SEEK_SET);
	CString *str_temp=new CString [12];
	int cnt=0;
	char* str1=new char[1000];
	while(fgets(str1,1000,f))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);

	for (int i=0;i<cnt;i++)
	{
		CString m1=str_temp[i];
		int m2=m1.GetLength();
		int m3=0;
	}

	if(str_temp[0]=="1") //set condition for Det1
	{
		if (str_temp[2]=="1")  //time	
		{
			CON_STOP=1;
			timestop=atoi(str_temp[5]); //unit minutes
			timestop= timestop*60*1000; //convert to msecond
		}
		if (str_temp[3]=="1")  //count	
		{
			CON_STOP=2;
			countstop=atoi(str_temp[7]);
			if (str_temp[8]=="Kcounts") countstop=countstop*1000;
			else if( str_temp[8]=="Mcounts")  countstop=countstop*1000*1000;

			//update timer
			timestop=double(countstop)/double(speed);


		}
		if (str_temp[4]=="1")  //time and count	
		{
			CON_STOP=3;

			timestop=atoi(str_temp[5]); //unit minutes
			timestop= timestop*60*1000; //convert to msecond			
			countstop=atoi(str_temp[7]);
			if (str_temp[8]=="Kcounts") countstop=countstop*1000;
			else if( str_temp[8]=="Mcounts")  countstop=countstop*1000*1000;

	 		if (str_temp[9]=="1")
	 		{
	 			timestop=double(countstop)/double(speed);
	 		}

		}


	}

	if (timestop==0&&countstop==0)
	{
		OK=FALSE;
	}

	if ((PreTime==timestop)&&FLgCk==TRUE) //don't change any thing
	{
		fclose(raw1);
		fclose(raw2);
		fclose(raw3);

		FLgCk=FALSE;
	}

	PreTime=timestop;

	delete []str1;
	delete []str_temp;
	return OK;
	

	*/
}


void CQCCalDaily::SetTimePart1()
{
	FILE *f1 ;
	f1=fopen(_T("dz_moving.txt"),"r");
	fscanf(f1,"%d",&delta_chn);
	fclose(f1);

	m_Quit=FALSE;
	STT_START=TRUE;
	STT_RUNNING=FALSE;

	if (STT_FINISH==TRUE)
	{
		m_CtrlData.m_Data.ClearAll();
		drawROI1.m_SpcData.Clear();
		m_CtrlData.RedrawWindow();
		drawROI1.RedrawWindow();


		FILE *f;	

		//GET time location
		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));

		f=fopen(_T("AcqTime.txt"),"w");
		fprintf(f,"%s\n",m_strtime);
		fclose(f);

	

		int nFrameSize = Cols * Rows; //short,2 bytes
		int nLength = 500 * nFrameSize;





		//click new progess

		STT_FINISH=FALSE;
		//SetTimer(PROG_FINISH,timestop,NULL);
		//SetTimer(PROG_TIMER,(timestop)/100,NULL);
	}

	//why using time in here?
	//answer:using for calculate progressing time
	if (STT_STOP==FALSE)
	{
		m_CtrlData.m_Data.ClearAll();
		drawROI1.m_SpcData.Clear();
		m_CtrlData.RedrawWindow();
		drawROI1.RedrawWindow();

	

		FILE *f;	

		//GET time location
		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));


		f=fopen(_T("AcqTime.txt"),"w");
		fprintf(f,"%s\n",m_strtime);
		fclose(f);


		int nFrameSize = Cols * Rows; //short,2 bytes
		int nLength = 500 * nFrameSize;


		



		//SetTimer(PROG_START,timestop,NULL);
	//	SetTimer(PROG_START,timestop,NULL);
		//SetTimer(PROG_TIMER,(timestop)/100,NULL);
		//SetTimer(PROG_WRITEBMP,TimeFrm-10,NULL);

		//SetTimer(PROG_WRITEBMP,TimeFrm-10,NULL);

	//	SYSTEMTIME sSysTime;
	//	GetSystemTime(&sSysTime);
	//	Ulstart=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;

	}
	else 
	{
 		STT_STOP=FALSE;
// 		ULONG Ulnow;//time for running after cliking stop
// 		Ulnow=Ulstop-Ulstart;
// 		SetTimer(PROG_STOP,timestop-Ulnow,NULL);
// 		//get how many percent we maitain
// 		int PosCurent=m_progess1.GetPos();
// 
// 		SetTimer(PROG_TIMER,(timestop-Ulnow)/((100-PosCurent)),NULL);
// 
// 		int nFrame=double(timestop)/double(TimeFrm);

		//SetTimer(PROG_WRITEBMP,(timestop-Ulnow)/(nFrame-CntImg)-100,NULL);
	}


	SetTimer(PROG_RUNNING,5000,NULL);
	SetTimer(PROG_WRITEDATA,3000,NULL);

	if (Dynamic_Mode==TRUE)
	{
		SetTimer(PROG_WRITEBMP,TimeFrm,NULL);
	}
	

	SetTimer(COUNT_STOP,1000,NULL);

	AfxBeginThread(WritingData,this);

	//AfxBeginThread(SaveDataFroDicombyCOUNTSTOP,this);

}

UINT CQCCalDaily::SaveDataFroDicombyCOUNTSTOP(LPVOID pParam)
{

 	CQCCalDaily* dlg=(CQCCalDaily*)pParam;
// 
// 	while(TRUE)
// 	{
// 		if (dlg->STT_FINISH==TRUE||dlg->STT_STOP==TRUE)
// 		{
// 
// 			AfxEndThread(0,1);
// 		}
// 		if (dlg->SaveData_Flag==TRUE)
// 		{
// 			if (dlg->Start_Flg_Dicom==TRUE&&dlg->Init_Flg_Dicom==TRUE)
// 			{
// 
// 				//write Ping buffer
// 				if (dlg->Ping_Flg_Dicom==FALSE)
// 				{
// 					//aply to table LUTU
// 					for (int i=0;i<MAGSIZEY;i++)
// 					{
// 						for (int j=0;j<MAGSIZEX;j++)
// 						{	
// 							dlg->PosInTemp1[i][j]=dlg->m_CtrlData.m_Data.PosInCnt_Ping[i][j]-double(dlg->m_CtrlData.m_Data.PosInCnt_Ping[i][j])*double(dlg->LUTU[i][j]);
// 							dlg->m_CtrlData.m_Data.PosInCnt_Ping[i][j]=0;//reset
// 
// 						}
// 
// 					}	
// 
// 				}
// 
// 				//write Pong buffer
// 				if (dlg->Pong_Flg_Dicom==FALSE)
// 				{
// 					for (int i=0;i<MAGSIZEY;i++)
// 					{
// 						for (int j=0;j<MAGSIZEX;j++)
// 						{	
// 							dlg->PosInTemp1[i][j]=dlg->m_CtrlData.m_Data.PosInCnt_Pong[i][j]-double(dlg->m_CtrlData.m_Data.PosInCnt_Pong[i][j])*double(dlg->LUTU[i][j]);
// 							dlg->m_CtrlData.m_Data.PosInCnt_Pong[i][j]=0;//reset
// 
// 						}
// 
// 					}	
// 
// 				}
// 
// 				dlg->Start_Flg_Dicom=FALSE;
// 				dlg->Init_Flg_Dicom=FALSE;
// 
// 
// 
// 				dlg->outimg2=imgresize(dlg->PosInTemp1,dlg->outimg2);
// 
// 
// 			//	if (dlg->CntImg<dlg->nFrame)
// 				{
// 					int nFrameSize = dlg->Cols * dlg->Rows;
// 
// 					for (int i=0;i<OrginY;i++)
// 					{
// 						for (int j=0;j<OrginX;j++)
// 						{
// 							long temp=i*OrginX+j+dlg->CntImg*nFrameSize;	
// 
// 							//if ((j>=16&&j<=246)&&(i>=16&&i<=146)&&(i>=-j+(16+16))&&(i>=j+16-246)&&(i<=j+146-16)&&(i<=-j+146+246))
// 
// 							//if ((j>=20&&j<=240)&&(i>=20&&i<=140)&&(i>=-j+(20+20))&&(i>=j+20-240)&&(i<=j+140-20)&&(i<=-j+140+240))
// 							if ((j>d0_cut&&j<(260-d0_cut))&&(i>d0_cut&&i<160-d0_cut)&&i>-j+2*d0_cut+dx_cut&&i>j+2*d0_cut+dx_cut-260&&i<j+160-2*d0_cut-dx_cut&&i<-j+160+260-2*d0_cut-dx_cut)     
// 							{
// 								dlg->pData[temp]=int(dlg->outimg2[i][j]);
// 							}
// 							else dlg->pData[temp]=0;
// 
// 
// 						}
// 					}
// 
// 				}	
// 
// 				dlg->CntImg=dlg->CntImg+1;
// 				dlg->SaveData_Flag=FALSE;
// 
// 				FILE *f;
// 				f=fopen(_T("NoFrame.txt"),"w");
// 				fprintf(f,"%d\n",dlg->CntImg);
// 				fclose(f);
// 
// 			}
// 
// 
// 		}
// 
// 	}

	return TRUE;
}

void CQCCalDaily::ReadCoeffAB()
{

	char* str1=new char[1000];
	FILE *f;	
	f=fopen(_T("coef_ab_energycalibration.txt"),"r");
	int cnt=0;

	CString tmp;

	while(fgets(str1,1000,f))
	{

		cnt=cnt+1;
		tmp=CString(str1);	
		if (cnt==1)
		{
			coef_a=atof(tmp);
		}
		if (cnt==2)
		{
			coef_b=atof(tmp);
		}
		if (cnt==3)
		{
			coef_c=atof(tmp);
		}


	}	
	fclose(f);
	delete []str1;
}
void CQCCalDaily::Processing_Uniformity()
{
	double **pDatatmp;

	pDatatmp=Initial_Array(pDatatmp,MAGSIZEY,MAGSIZEX);


	outimg=Flt_Smooth(outimg,m_CtrlData.m_Data.PosInCnt);

	LUTU=ReadTaFile_Binary("LUTU.bin",LUTU,MAGSIZEX,MAGSIZEY);	

	//aply to table LUTU
	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{		
			pDatatmp[i][j]=outimg[i][j]-double(outimg[i][j])*double(LUTU[i][j]);
		}

	}		



	double **dataEC2=0;
	double **dataEC5=0;
	double **dataEC6=0;
	double **dataUC_Cut4=0;
	double **data6=0;
	double **data8=0;

	dataEC2=Initial_Array(dataEC2,OrginY,OrginX);

	dataEC2=imgresize3(dataEC2,pDatatmp,160,260,480,780);

	dataEC5=Initial_Array(dataEC5,53,87);

	dataEC5=imgresize3(dataEC5,dataEC2,53,87,160,260);

	dataEC6=Initial_Array(dataEC6,23,40);

	dataEC6=imgresize3(dataEC6,dataEC5,23,40,53,87);

	dataUC_Cut4=Initial_Array(dataUC_Cut4,23,40);

	dataUC_Cut4=Flt_Smooth2(dataUC_Cut4,dataEC6,23,40);

	data6=Initial_Array(data6,23,40);	

	data6=ReturnImage1(data6,dataUC_Cut4,23,40,4,19,4,36);

	data8=Initial_Array(data8,23,40);	

	data8=ReturnImage1(data8,dataUC_Cut4,23,40,3,21,2,38);


	///////////////////////////////////////update results///////////////////////////////////

	m_result_wnd.IU_UFOV=InterUni(data8,23,40);

	m_result_wnd.IU_CFOV=InterUni(data6,23,40);

	////////////////////////////////////////////////////////

	m_result_wnd.DU_UFOV=DU(data8,3,21,2,34,3,17,2,38);

	m_result_wnd.DU_CFOV=DU(data6,4,19,4,32,4,15,4,36);	



	Release_Array(data8,23,40);
	Release_Array(data6,23,40);
	Release_Array(dataUC_Cut4,23,40);
	Release_Array(dataEC6,23,40);
	Release_Array(dataEC5,53,87);
	Release_Array(dataEC2,OrginY,OrginX);
	Release_Array(pDatatmp,MAGSIZEY,MAGSIZEX);

}
double **CQCCalDaily::Initial_Array(double **d,int ysize,int xsize)
{
	d=new double *[ysize];

	for (int i=0;i<ysize;i++)		
		d[i]=new double[xsize];

	for (int i=0;i<ysize;i++)
	{
		for (int j=0;j<xsize;j++)
		{
			d[i][j]=0;
		}
	}

	return d;
}
void CQCCalDaily::Release_Array(double **d,int ysize,int xsize)
{
	if (d) 
	{
		for (int i=0;i<ysize;i++) 
		{
			delete [] d[i];
		}

		delete [] d;

	}
}

double CQCCalDaily::InterUni(double **data, int ysize,int xsize)
{

	double cmin=10000000;

	for (int i=0;i<ysize;i++)
	{
		for (int j=0;j<xsize;j++)
		{
			if (data[i][j]>0)
			{
				if (data[i][j]<cmin)
				{
					cmin=data[i][j];			
				}
			}			
		}
	}

	double cmax=0;

	for (int i=0;i<ysize;i++)
	{
		for (int j=0;j<xsize;j++)
		{
			if (data[i][j]>cmax)
			{
				cmax=data[i][j];

			}
		}
	}

	double IU=0;
	IU=(cmax-cmin)/(cmax+cmin)*100;


	return IU;

}

double **CQCCalDaily::ReturnImage1(double **out1,double **in1,int magsizey,int magsizex,int start_y,int end_y,int start_x,int end_x)
{
	for (int i=0;i<magsizey;i++)
	{
		for (int j=0;j<magsizex;j++)
		{
			out1[i][j]=0;
		}
	}

	for(int i=start_y;i<end_y;i++)
	{
		for (int j=start_x;j<end_x;j++)
		{
			out1[i][j]=in1[i][j];

		}
	}

	return out1;

}
double CQCCalDaily::DU(double **data,int ay0,int ay1,int ax0,int ax1,int ay2,int ay3,int ax2,int ax3)
{
	int cnt=0;
	int cnt1=0;
	double a1,a2,a3,a4,a5,a6,a7,a8,a9,a10;

	double *high_max;
	high_max=new double[3000];

	for (int i=0;i<3000;i++)
	{
		high_max[i]=0;
	}

	double *m_a;
	m_a=new double[10];
	for (int i=0;i<10;i++)
	{
		m_a[i]=0;
	}

	for (int i=ay0;i<ay1;i++)
	{
		for (int j=ax0;j<ax1;j++)
		{
			m_a[0]=abs(data[i][j]-data[i][j+1]);
			m_a[1]=abs(data[i][j]-data[i][j+2]);
			m_a[2]=abs(data[i][j]-data[i][j+3]);
			m_a[3]=abs(data[i][j]-data[i][j+4]);

			m_a[4]=abs(data[i][j+1]-data[i][j+2]);
			m_a[5]=abs(data[i][j+1]-data[i][j+3]);
			m_a[6]=abs(data[i][j+1]-data[i][j+4]);

			m_a[7]=abs(data[i][j+2]-data[i][j+3]);
			m_a[8]=abs(data[i][j+2]-data[i][j+4]);

			m_a[9]=abs(data[i][j+3]-data[i][j+4]);

			cnt=cnt+1;
			cnt1=cnt1+1;

			high_max[cnt]=MaxValue(m_a,10);			

		}
	}

	//% for i=5:15 %cfov d=data6
	//%    for j=5:36%cfov d=data6

	for (int i=ay2;i<ay3;i++)
	{
		for (int j=ax2;j<ax3;j++)
		{
			m_a[0]=abs(data[i][j]-data[i+1][j]);
			m_a[1]=abs(data[i][j]-data[i+2][j]);
			m_a[2]=abs(data[i][j]-data[i+3][j]);
			m_a[3]=abs(data[i][j]-data[i+4][j]);

			m_a[4]=abs(data[i+1][j]-data[i+2][j]);
			m_a[5]=abs(data[i+1][j]-data[i+3][j]);
			m_a[6]=abs(data[i+1][j]-data[i+4][j]);

			m_a[7]=abs(data[i+2][j]-data[i+3][j]);
			m_a[8]=abs(data[i+2][j]-data[i+4][j]);

			m_a[9]=abs(data[i+3][j]-data[i+4][j]);

			cnt=cnt+1;	

			high_max[cnt]=MaxValue(m_a,10);			

		}
	}


	double high;
	high=MaxValue(high_max,cnt);
	double index;

	double h1=0,l1=0;

	for (int i=0;i<cnt;i++)
	{
		if (high==high_max[i])
		{
			index=i;
		}
	}


	cnt=0;

	if (index<=cnt1)
	{
		for (int i=ay0;i<ay1;i++)
		{
			for (int j=ax0;j<ax1;j++)
			{
				m_a[0]=abs(data[i][j]-data[i][j+1]);
				m_a[1]=abs(data[i][j]-data[i][j+2]);
				m_a[2]=abs(data[i][j]-data[i][j+3]);
				m_a[3]=abs(data[i][j]-data[i][j+4]);

				m_a[4]=abs(data[i][j+1]-data[i][j+2]);
				m_a[5]=abs(data[i][j+1]-data[i][j+3]);
				m_a[6]=abs(data[i][j+1]-data[i][j+4]);

				m_a[7]=abs(data[i][j+2]-data[i][j+3]);
				m_a[8]=abs(data[i][j+2]-data[i][j+4]);

				m_a[9]=abs(data[i][j+3]-data[i][j+4]);

				cnt=cnt+1;		

				double m11=MaxValue(m_a,10);

				double n1;

				if (cnt==index)
				{
					for (int m=0;m<10;m++)
					{
						if (m11==m_a[m])
						{
							n1=m;
						}
					}

					if (n1==0)
					{
						h1=data[i][j];
						l1=data[i][j+1];
					}

					if (n1==1)
					{
						h1=data[i][j];
						l1=data[i][j+2];
					}

					if (n1==2)
					{
						h1=data[i][j];
						l1=data[i][j+3];
					}

					if (n1==3)
					{
						h1=data[i][j];
						l1=data[i][j+4];
					}


					if (n1==4)
					{
						h1=data[i][j+1];
						l1=data[i][j+2];
					}

					if (n1==5)
					{
						h1=data[i][j+1];
						l1=data[i][j+3];
					}

					if (n1==6)
					{
						h1=data[i][j+1];
						l1=data[i][j+4];
					}

					if (n1==7)
					{
						h1=data[i][j+2];
						l1=data[i][j+3];
					}

					if (n1==8)
					{
						h1=data[i][j+2];
						l1=data[i][j+4];
					}


					if (n1==9)
					{
						h1=data[i][j+3];
						l1=data[i][j+4];
					}

				}
			}
		}
	}

	cnt=0;

	if (index>cnt1)
	{
		for (int i=ay0;i<ay1;i++)
		{
			for (int j=ax0;j<ax1;j++)
			{
				m_a[0]=abs(data[i][j]-data[i][j+1]);
				m_a[1]=abs(data[i][j]-data[i][j+2]);
				m_a[2]=abs(data[i][j]-data[i][j+3]);
				m_a[3]=abs(data[i][j]-data[i][j+4]);

				m_a[4]=abs(data[i][j+1]-data[i][j+2]);
				m_a[5]=abs(data[i][j+1]-data[i][j+3]);
				m_a[6]=abs(data[i][j+1]-data[i][j+4]);

				m_a[7]=abs(data[i][j+2]-data[i][j+3]);
				m_a[8]=abs(data[i][j+2]-data[i][j+4]);

				m_a[9]=abs(data[i][j+3]-data[i][j+4]);

				cnt=cnt+1;		
			}
		}

		for (int i=ay2;i<ay3;i++)
		{
			for (int j=ax2;j<ax3;j++)
			{
				m_a[0]=abs(data[i][j]-data[i+1][j]);
				m_a[1]=abs(data[i][j]-data[i+2][j]);
				m_a[2]=abs(data[i][j]-data[i+3][j]);
				m_a[3]=abs(data[i][j]-data[i+4][j]);

				m_a[4]=abs(data[i+1][j]-data[i+2][j]);
				m_a[5]=abs(data[i+1][j]-data[i+3][j]);
				m_a[6]=abs(data[i+1][j]-data[i+4][j]);

				m_a[7]=abs(data[i+2][j]-data[i+3][j]);
				m_a[8]=abs(data[i+2][j]-data[i+4][j]);

				m_a[9]=abs(data[i+3][j]-data[i+4][j]);

				cnt=cnt+1;	

				double m11=MaxValue(m_a,10);

				double n1;

				if (cnt==index)
				{
					for (int m=0;m<10;m++)
					{
						if (m11==m_a[m])
						{
							n1=m;
						}
					}


					if (n1==0)
					{
						h1=data[i][j];
						l1=data[i+1][j];
					}

					if (n1==1)
					{
						h1=data[i][j];
						l1=data[i+2][j];
					}
					if (n1==2)
					{
						h1=data[i][j];
						l1=data[i+3][j];
					}
					if (n1==3)
					{
						h1=data[i][j];
						l1=data[i+4][j];
					}
					if (n1==4)
					{
						h1=data[i+1][j];
						l1=data[i+2][j];
					}
					if (n1==5)
					{
						h1=data[i+1][j];
						l1=data[i+3][j];;
					}
					if (n1==6)
					{
						h1=data[i+1][j];
						l1=data[i+4][j];
					}
					if (n1==7)
					{
						h1=data[i+2][j];
						l1=data[i+3][j];
					}
					if (n1==8)
					{
						h1=data[i+2][j];
						l1=data[i+4][j];
					}
					if (n1==9)
					{
						h1=data[i+3][j];
						l1=data[i+4][j];
					}
				}	

			}
		}

	}


	double DU_val=abs(h1-l1)/abs(h1+l1)*100;

	delete [] high_max;
	delete [] m_a;

	return DU_val;
}
double CQCCalDaily::MaxValue(double *a1,int xsize)
{
	double max_val=0;
	for (int i=0;i<xsize;i++)
	{
		if (a1[i]>max_val)
		{
			max_val=a1[i];
		}
	}

	return max_val;
}
void CQCCalDaily::CalCulate_EnergyResolution()
{
	double *a1,*a2;
	a1=new double[4096];
	a2=new double[4096];
	for(int i=0;i<4096;i++)
	{
		a1[i]=0;
		a2[i]=0;
	}

	for(int i=0;i<4096;i++)
	{
		a2[i]=drawROI1.m_SpcData.m_ChCnt[i];
	}

	a1=SmooHist(a2,a1);
	int xsize=4096;

	double peaken=0;

	double max_val=0;
	max_val=MaxValue(a1,xsize);

	double half_max=max_val/2;

	int max_ind=0;
	max_ind=ReIndexMax(a1,xsize);

	double low_ind=0;
	double high_ind=0;


	int count=0;
	for (int i=max_ind;i>0;i--)
	{
		if (a1[i]==half_max&&count==0)
		{
			low_ind=i;
			count=1;
		}

		else if (a1[i]<half_max&&count==0)
		{
			low_ind=i-((half_max - a1[i])/(a1[i+1] - a1[i]))*(i - (i+1));
			count=1;
		}

	}

	count=0;
	for (int i=max_ind;i<xsize;i++)
	{
		if (a1[i]==half_max&&count==0)
		{
			half_max=i;
			count=1;
		}
		else if (a1[i]<half_max&&count==0)
		{
			high_ind = (i-1)-((half_max - a1[i-1])/(a1[i] - a1[i-1]))*((i-1) - i);
			count=1;
		}
	}

	peaken=(high_ind - low_ind)/(max_ind+1)*100;

	m_result_wnd.energy_res_cfov=peaken;

	delete [] a1;

// 	FILE *f;
// 	f=fopen("Refen_C++.txt","w");
// 	fprintf(f,"%d\n",max_ind); //box check Det1 condition 
// 	fclose(f);

	drawROI1.m_SpcData.Peak_Chanel=max_ind;
	drawROI1.m_SpcData.Value_Peak=max_val;


}
double *CQCCalDaily::SmooHist(double *histin,double* histout)
{
	for (int i=11;i<4082;i++)
	{
		histout[i]=double(histin[i-10]+histin[i-9]+histin[i-8]+histin[i-7]+histin[i-6]+histin[i-5]+histin[i-4]+histin[i-3]+histin[i-2]+histin[i-1]+histin[i-0]+histin[i+1]+histin[i+1]+histin[i+3]+histin[i+4]+histin[i+5]+histin[i+6]+histin[i+7]+histin[i+8]+histin[i+9]+histin[i+10])/(double(21));

	}

	return histout;
}
int CQCCalDaily::ReIndexMax(double *a1,int xsize)
{
	int index=0;
	double max_val=0;
	for (int i=0;i<xsize;i++)
	{
		if (a1[i]>max_val)
		{
			max_val=a1[i];
			index=i;
		}
	}

	return index;
}
void CQCCalDaily::GenerateUC()
{
	outimg=Flt_Smooth(outimg,m_CtrlData.m_Data.PosInCnt);	

	int cnt=0;
	double sum1=0;
	double avg1;

	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{
			if (outimg[i][j]>0)
			{
				cnt=cnt+1;
				sum1=sum1+outimg[i][j];
			}
		}
	}

	avg1=double(sum1)/double(cnt);

	//memset LUTU
	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{
			LUTU[i][j]=0;		
		}
	}


	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{
			if (outimg[i][j]>0)
			{
				LUTU[i][j]=double(outimg[i][j]-avg1)/double(outimg[i][j]);

			}
		}
	}


	//write table 
	FILE *raw11;
	raw11=fopen("LUTU.bin","wb");
	for (int i=0;i<MAGSIZEY;i++)
	{
		for (int j=0;j<MAGSIZEX;j++)
		{
			float tmp=LUTU[i][j];			
			fwrite(&tmp,1,sizeof(float),raw11);	
		}
	}

	fclose(raw11);




}
