// ThyroidAna1.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidAna1.h"
/*#include "IntenGraphDetail.h"*/
// CThyroidAna1

IMPLEMENT_DYNAMIC(CThyroidAna1, CWnd)

CThyroidAna1::CThyroidAna1()
{
	m_img_TopLine = GetPngResource(IDB_STUDY_TOP_LINE);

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


	m_btn_rotate.IsMouse_on= false;
	m_btn_rotate.IsMouse_Clicked= false;
	m_btn_rotate.Img_bg = GetPngResource(IDB_BTN_ROTATE);
	m_btn_rotate.Img_Mouse_On = GetPngResource(IDB_BTN_ROTATE_ON);
	m_btn_rotate.Img_now = m_btn_rotate.Img_bg;

	m_zoom_in.IsMouse_on= false;
	m_zoom_in.IsMouse_Clicked= false;
	m_zoom_in.Img_bg = GetPngResource(IDB_ZOOM_IN);
	m_zoom_in.Img_now = m_zoom_in.Img_bg;

	m_zoom_out.IsMouse_on= false;
	m_zoom_out.IsMouse_Clicked= false;
	m_zoom_out.Img_bg = GetPngResource(IDB_ZOOM_OUT);
	m_zoom_out.Img_now = m_zoom_out.Img_bg;

	m_zoom_ctrl.IsMouse_on= false;
	m_zoom_ctrl.IsMouse_Clicked= false;
	m_zoom_ctrl.Img_bg = GetPngResource(IDB_ZOOM_CTRL);
	m_zoom_ctrl.Img_now = m_zoom_ctrl.Img_bg;

// 	m_gray_in.IsMouse_on= false;
// 	m_gray_in.IsMouse_Clicked= false;
// 	m_gray_in.Img_bg = GetPngResource(IDB_GRAY_IN);
// 	m_gray_in.Img_now = m_gray_in.Img_bg;
// 
// 	m_gray_out.IsMouse_on= false;
// 	m_gray_out.IsMouse_Clicked= false;
// 	m_gray_out.Img_bg = GetPngResource(IDB_GRAY_OUT);
// 	m_gray_out.Img_now = m_gray_out.Img_bg;
// 
// 	m_gray_ctrl.IsMouse_on= false;
// 	m_gray_ctrl.IsMouse_Clicked= false;
// 	m_gray_ctrl.Img_bg = GetPngResource(IDB_ZOOM_CTRL);
// 	m_gray_ctrl.Img_now = m_gray_ctrl.Img_bg;

	m_img_ZoomIcon = GetPngResource(IDB_ICON_ZOOM);
	m_img_GrayIcon = GetPngResource(IDB_ICON_GRAY);

	m_btn_rect.IsMouse_on= false;
	m_btn_rect.IsMouse_Clicked= false;
	m_btn_rect.Img_bg = GetPngResource(IDB_BTN_RECT);
	m_btn_rect.Img_Mouse_On = GetPngResource(IDB_BTN_RECT_ON);
	m_btn_rect.Img_now = m_btn_rect.Img_bg;

	m_btn_cir.IsMouse_on= false;
	m_btn_cir.IsMouse_Clicked= false;
	m_btn_cir.Img_bg = GetPngResource(IDB_BTN_CIRCLE);
	m_btn_cir.Img_Mouse_On = GetPngResource(IDB_BTN_CIRCLE_ON);
	m_btn_cir.Img_now = m_btn_cir.Img_bg;


	m_btn_polystart.IsMouse_on= false;
	m_btn_polystart.IsMouse_Clicked= false;
	m_btn_polystart.Img_bg = GetPngResource(IDB_BTN_POLY);
	m_btn_polystart.Img_Mouse_On = GetPngResource(IDB_BTN_POLY_ON);
	m_btn_polystart.Img_now = m_btn_polystart.Img_bg;

	m_btn_reset.IsMouse_on= false;
	m_btn_reset.IsMouse_Clicked= false;
	m_btn_reset.Img_bg = GetPngResource(IDB_BTN_DAILY_RESET);
	m_btn_reset.Img_Mouse_On = GetPngResource(IDB_BTN_DAILY_RESET_ON);
	m_btn_reset.Img_now = m_btn_reset.Img_bg;

	m_btn_saveimg.IsMouse_on= false;
	m_btn_saveimg.IsMouse_Clicked= false;
	m_btn_saveimg.Img_bg = GetPngResource(IDB_BTN_SAVEIMAG);
	m_btn_saveimg.Img_Mouse_On = GetPngResource(IDB_BTN_SAVEIMAG_ON);
	m_btn_saveimg.Img_now = m_btn_saveimg.Img_bg;
	
	
	m_btn_saveimg_jpg.IsMouse_on= false;
	m_btn_saveimg_jpg.IsMouse_Clicked= false;
	m_btn_saveimg_jpg.Img_bg = GetPngResource(IDB_BTN_SAVE_JPEG);
	m_btn_saveimg_jpg.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_JPEG_ON);
	m_btn_saveimg_jpg.Img_now = m_btn_saveimg_jpg.Img_bg;


	m_btn_clr_map.IsMouse_on= false;
	m_btn_clr_map.IsMouse_Clicked= false;
	m_btn_clr_map.Img_bg = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map.Img_Mouse_On = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map.Img_now = m_btn_clr_map.Img_bg;
	//m_btn_clr_map.rect = CRect(110, 10 , Image(m_btn_clr_map.Img_now).GetWidth()+110, Image(m_btn_Add.Img_now).GetHeight()+10);
	
	m_btn_filters.IsMouse_on= false;
	m_btn_filters.IsMouse_Clicked= false;
	m_btn_filters.Img_bg = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters.Img_Mouse_On = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters.Img_now = m_btn_filters.Img_bg;

	m_btn_graph_detail.IsMouse_on= false;
	m_btn_graph_detail.IsMouse_Clicked= false;
	m_btn_graph_detail.Img_bg = GetPngResource(IDB_DETAIL_INTEN);
	m_btn_graph_detail.Img_Mouse_On = GetPngResource(IDB_DETAIL_INTEN_ON);
	m_btn_graph_detail.Img_now = m_btn_graph_detail.Img_bg;

	m_btn_img_comparison.IsMouse_on= false;
	m_btn_img_comparison.IsMouse_Clicked= false;
	m_btn_img_comparison.Img_bg = GetPngResource(IDB_BTN_FRAME_COMPARE);
	m_btn_img_comparison.Img_Mouse_On = GetPngResource(IDB_BTN_FRAME_COMPARE_ON);
	m_btn_img_comparison.Img_now = m_btn_img_comparison.Img_bg;


	START_FLG=FALSE;
	STOP_FLG=FALSE;
	RESET_FLG=FALSE;
	
	m_RectDicom=CRect(0,0,0,0);
	AngRota=0;
	CurrFrame=0;
	PerCap="100%";
	Percnt=100;

	MaxZoo=500;//maximum and minimum size=500%
	MinZoo=10;

	Mou_Drag_Zoo_Ctrl=FALSE;

	GrayIndx=0;
	Contrst_ratio=0;

	Pre_Clrmap=IDR_MN_BW;
	Curr_Clrmap=IDR_MN_BW;

	Pre_Filter=0;
	Curr_Filter=0;

	Rect_Original=CRect(0,0,0,0);

	first1=FALSE;

	Tab_stt=0;


	m_pmodeless=NULL;


}


CThyroidAna1::~CThyroidAna1()
{
	if (m_pmodeless)
	{
		delete [] m_pmodeless;
	}

}
void CThyroidAna1::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CThyroidAna1, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(IDR_MN_GAUSS,&CThyroidAna1::Gauss_Filter)	
	ON_COMMAND(IDR_MN_MEDIAN,&CThyroidAna1::Median_Filter)
	ON_COMMAND(IDR_MN_MEAN,&CThyroidAna1::Mean_Filter)
	ON_COMMAND(IDR_MN_MAXIMUM,&CThyroidAna1::Max_Filter)
	ON_COMMAND(ID_MN_MINIMUM,&CThyroidAna1::Min_Filter)
	ON_COMMAND(IDR_MENU_FILTER_NONE,&CThyroidAna1::None_Filter)
END_MESSAGE_MAP()



// CThyroidAna1 message handlers

void CThyroidAna1::OnPaint()
{
	USES_CONVERSION;
	CBufferDC dc(this);

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 

	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	_G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱

	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	//--------------	-----------------------------------------------------------------------
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	CString text_infor;

	Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);

	text_infor.Format(_T("%s"),_T("Analysis"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.right-100, m_MainRect.top+10),&SolidBrush(Color(220,220,220))); text_infor.ReleaseBuffer();

	_G->DrawImage(&Image(m_img_TopLine),-100,23,m_MainRect.Width()+100,Image(m_img_TopLine).GetHeight());

	
	text_infor.Format(_T("Image Analysis"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.3+(m_MainRect.Width()*0.8-m_MainRect.Width()*0.35)/2-text_infor.GetLength(),m_MainRect.bottom*0.4+15),&SolidBrush(Color(220,220,220))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("ROI Intensity Graph"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(10+(m_MainRect.Width()*0.3-10)/2-text_infor.GetLength()*3,m_MainRect.bottom*0.4+15),&SolidBrush(Color(220,220,220))); text_infor.ReleaseBuffer();



	//button
 	_G->DrawImage(&Image(m_btn_start.Img_now),m_btn_start.rect.left,m_btn_start.rect.top,m_btn_start.rect.Width(),m_btn_start.rect.Height());
 
 	_G->DrawImage(&Image(m_btn_pause.Img_now),m_btn_pause.rect.left,m_btn_pause.rect.top,m_btn_pause.rect.Width(),m_btn_pause.rect.Height());
 
 	_G->DrawImage(&Image(m_btn_done.Img_now),m_btn_done.rect.left,m_btn_done.rect.top,m_btn_done.rect.Width(),m_btn_done.rect.Height());
 
 	_G->DrawImage(&Image(m_btn_rotate.Img_now),m_btn_rotate.rect.left,m_btn_rotate.rect.top,m_btn_rotate.rect.Width(),m_btn_rotate.rect.Height());

	_G->DrawImage(&Image(m_btn_rect.Img_now),m_btn_rect.rect.left,m_btn_rect.rect.top,m_btn_rect.rect.Width(),m_btn_rect.rect.Height());

	_G->DrawImage(&Image(m_btn_cir.Img_now),m_btn_cir.rect.left,m_btn_cir.rect.top,m_btn_cir.rect.Width(),m_btn_cir.rect.Height());

	_G->DrawImage(&Image(m_btn_polystart.Img_now),m_btn_polystart.rect.left,m_btn_polystart.rect.top,m_btn_polystart.rect.Width(),m_btn_polystart.rect.Height());

	//_G->DrawImage(&Image(m_btn_polyend.Img_now),m_btn_polyend.rect.left,m_btn_polyend.rect.top,m_btn_polyend.rect.Width(),m_btn_polyend.rect.Height());


	//zoom button
	_G->DrawImage(&Image(m_img_ZoomIcon), m_zoom_in.rect.left+5, m_zoom_in.rect.top-20, 20, 20);
	_G->DrawLine(&Pen(Color(40,40,40)),m_zoom_in.rect.right,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2),m_zoom_out.rect.left,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2));
	_G->DrawImage(&Image(m_zoom_in.Img_now),m_zoom_in.rect.left,m_zoom_in.rect.top,m_zoom_in.rect.Width(),m_zoom_in.rect.Height());
	_G->DrawImage(&Image(m_zoom_out.Img_now),m_zoom_out.rect.left,m_zoom_out.rect.top,m_zoom_out.rect.Width(),m_zoom_out.rect.Height());
	_G->DrawImage(&Image(m_zoom_ctrl.Img_now),m_zoom_ctrl.rect.left,m_zoom_ctrl.rect.top,m_zoom_ctrl.rect.Width(),m_zoom_ctrl.rect.Height());



	_G->DrawImage(&Image(m_btn_reset.Img_now),m_btn_reset.rect.left,m_btn_reset.rect.top,m_btn_reset.rect.Width(),m_btn_reset.rect.Height());	 
	
	//reset button
	_G->DrawImage(&Image(m_btn_saveimg.Img_now),m_btn_saveimg.rect.left,m_btn_saveimg.rect.top,m_btn_saveimg.rect.Width(),m_btn_saveimg.rect.Height());	 
	
	_G->DrawImage(&Image(m_btn_saveimg_jpg.Img_now),m_btn_saveimg_jpg.rect.left,m_btn_saveimg_jpg.rect.top,m_btn_saveimg_jpg.rect.Width(),m_btn_saveimg_jpg.rect.Height());	 


	//color map button
	_G->DrawImage(&Image(m_btn_clr_map.Img_now),m_btn_clr_map.rect.left,m_btn_clr_map.rect.top,m_btn_clr_map.rect.Width(),m_btn_clr_map.rect.Height());	 

	//filters button
	_G->DrawImage(&Image(m_btn_filters.Img_now),m_btn_filters.rect.left,m_btn_filters.rect.top,m_btn_filters.rect.Width(),m_btn_filters.rect.Height());	 


	//graph detail button
	_G->DrawImage(&Image(m_btn_graph_detail.Img_now),m_btn_graph_detail.rect.left,m_btn_graph_detail.rect.top,m_btn_graph_detail.rect.Width(),m_btn_graph_detail.rect.Height());	 

	//m_btn_img_comparison detail button
	_G->DrawImage(&Image(m_btn_img_comparison.Img_now),m_btn_img_comparison.rect.left,m_btn_img_comparison.rect.top,m_btn_img_comparison.rect.Width(),m_btn_img_comparison.rect.Height());	 


	/////////////////////////////////////// plan
	text_infor.Format(_T("Plane : %d/%d"),CurrFrame,DisGraph.nFrame);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.35+5,m_MainRect.bottom*0.4+15),&SolidBrush(Color(220,220,220))); 
	text_infor.ReleaseBuffer();


//	degree
	/////////////////////////////////////// plan
	text_infor.Format(_T("%d"),AngRota);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.75,m_MainRect.bottom*0.4+15),&SolidBrush(Color(220,220,220)));
	text_infor.ReleaseBuffer();

	text_infor.Format(_T("degree"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.77,m_MainRect.bottom*0.4+15),&SolidBrush(Color(220,220,220)));
	text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),PerCap);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_zoom_out.rect.left-15,m_zoom_out.rect.top-18),&SolidBrush(Color(220,220,220))); text_infor.ReleaseBuffer();
	

	//-------------------------------------------------------------------------------------
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
	delete _G;

}

void CThyroidAna1::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here

	//resize display image
 	if (DisGraph)
 	{
		DisGraph.MoveWindow(CRect(m_MainRect.left,m_MainRect.top+35,m_MainRect.right,m_MainRect.bottom*0.4));
	}
	//DisGraph.RedrawWindow();

	CRect rect1;

	rect1.top=m_MainRect.bottom*0.4+40;
	rect1.bottom=m_MainRect.bottom-40;
	rect1.left=m_MainRect.Width()*0.35;
	rect1.right=m_MainRect.Width()*0.8;


	if (ROIAna)
	{
		ROIAna.MoveWindow(rect1);	

	}

	rect1.top=m_MainRect.bottom*0.4+40;
	rect1.bottom=m_MainRect.bottom-40;
	rect1.left=10;
	rect1.right=m_MainRect.Width()*0.3;

	if (ROIGrph)
	{
		ROIGrph.MoveWindow(rect1);	
	}


	//RedrawWindow();

	int btnWidth = Image(m_btn_start.Img_now).GetWidth();

 	m_btn_start.rect = CRect(m_MainRect.Width()*0.45,  m_MainRect.bottom-40, m_MainRect.Width()*0.45+btnWidth,m_MainRect.bottom-40+35);
 	m_btn_pause.rect = CRect(m_MainRect.Width()*0.55,  m_MainRect.bottom-40, m_MainRect.Width()*0.55+btnWidth,m_MainRect.bottom-40+35);	
 	m_btn_done.rect =CRect(m_MainRect.Width()*0.65,  m_MainRect.bottom-40, m_MainRect.Width()*0.65+btnWidth,m_MainRect.bottom-40+35);	
 	
	m_btn_rotate.rect=CRect(m_MainRect.Width()*0.75-28,m_MainRect.bottom*0.4+15,m_MainRect.Width()*0.75-3,m_MainRect.bottom*0.4+15+25);

	m_btn_rect.rect=CRect(m_MainRect.Width()*0.35-5-35,
							m_MainRect.bottom*0.4+35,
							m_MainRect.Width()*0.35-5,
							m_MainRect.bottom*0.4+35+35);

	m_btn_cir.rect=CRect(m_MainRect.Width()*0.35-5-35,
						m_MainRect.bottom*0.4+35+35,
						m_MainRect.Width()*0.35-5,
						m_MainRect.bottom*0.4+35+35+35);

	m_btn_polystart.rect=CRect(m_MainRect.Width()*0.35-5-35,
						m_MainRect.bottom*0.4+35+35+35,
						m_MainRect.Width()*0.35-5,
						m_MainRect.bottom*0.4+35+35+35+35);

	
	//color map button
	m_btn_clr_map.rect=CRect(m_MainRect.Width()*0.35-5-35,
							m_MainRect.bottom*0.4+35+35+35+50,
							m_MainRect.Width()*0.35-5-35+Image(m_btn_clr_map.Img_now).GetWidth(),
							m_MainRect.bottom*0.4+35+35+35+50+Image(m_btn_clr_map.Img_now).GetHeight());

	//filter button
	m_btn_filters.rect=CRect(m_MainRect.Width()*0.35-5-35,
		m_btn_clr_map.rect.bottom+15,
		m_MainRect.Width()*0.35-5-35+Image(m_btn_clr_map.Img_now).GetWidth(),
		m_btn_clr_map.rect.bottom+15+Image(m_btn_clr_map.Img_now).GetHeight());
		



	m_rect_plan =CRect(m_MainRect.Width()*0.35+5, m_MainRect.bottom*0.4+15,m_MainRect.Width()*0.35+50, m_MainRect.bottom*0.4+15+25);

	//zoom
	btnWidth = Image(m_zoom_in.Img_now).GetWidth();
	m_zoom_in.rect = CRect( m_MainRect.Width()*0.8+20,
		m_MainRect.bottom*0.4+15+25+10,
		m_MainRect.Width()*0.8+20+btnWidth,	
		m_MainRect.bottom*0.4+15+25+10+btnWidth);

	m_zoom_out.rect = CRect( m_MainRect.Width()-20-btnWidth,
		m_MainRect.bottom*0.4+15+25+10,
		m_MainRect.Width()-20,	
		m_MainRect.bottom*0.4+15+25+10+btnWidth);


	m_zoom_ctrl.rect=CRect(	(m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2,		
		m_zoom_in.rect.top,
		(m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2+20,
		m_zoom_in.rect.bottom);

	m_rect_percnt=CRect(m_zoom_out.rect.left-15,m_zoom_out.rect.top-18,m_zoom_out.rect.left,m_zoom_out.rect.top);


	//resize for histogram 
	if (HistGrwnd)
	{
		HistGrwnd.MoveWindow(CRect(m_MainRect.Width()*0.8+20,
			m_MainRect.bottom*0.4+90,
			m_MainRect.Width()-20,
			m_MainRect.bottom*0.4+90+(m_MainRect.Width()*0.2-40)));				
	}




	CRect rect2;

	rect2.left=(m_zoom_in.rect.left+m_zoom_out.rect.right)/2-45;
	
	rect2.right=rect2.left+90;
	rect2.bottom=m_MainRect.bottom*0.4+90+(m_MainRect.Width()*0.2-40)+60;
	rect2.top=rect2.bottom-30;
	m_btn_reset.rect=CRect(rect2);

	//save button
	rect2.bottom=m_MainRect.bottom*0.4+90+(m_MainRect.Width()*0.2-40)+110;
	rect2.top=rect2.bottom-30;
	m_btn_saveimg.rect=CRect(rect2);

	rect2.bottom=m_MainRect.bottom*0.4+90+(m_MainRect.Width()*0.2-40)+160;
	rect2.top=rect2.bottom-30;
	m_btn_saveimg_jpg.rect=CRect(rect2);



	//button  graph detail
	rect1.top=m_MainRect.bottom*0.4+40;
	rect1.bottom=m_MainRect.bottom-40;
	rect1.left=10;
	rect1.right=m_MainRect.Width()*0.3;

	if (ROIGrph)
	{
		ROIGrph.MoveWindow(rect1);	
	}

	rect2.left=10+(m_MainRect.Width()*0.3-10)/2-45;
	rect2.top=m_MainRect.bottom-35;
	rect2.right=rect2.left+90;
	rect2.bottom=rect2.top+30;

	m_btn_graph_detail.rect=CRect(rect2);

	rect2.left=10;
	rect2.right=rect2.left+90;
	rect2.top=m_MainRect.bottom*0.4+5;
	rect2.bottom=rect2.top+30;
	m_btn_img_comparison.rect=CRect(rect2);


 	Percnt=100;
 	PerCap="100%";

	//RedrawWindow();
	//ROIAna.RedrawWindow();
	if (DisGraph.pDataTemp)
	{
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);
		ROIAna.Chck_Redraw_Wnd=TRUE;	

		ROIAna.Check_Contrast=TRUE;

		if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
		{
			if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
			{
				ROIAna.Check_Contrast=FALSE;
			}

		}

		//LoadDICOM(0);
		//ROIAna.RedrawWindow();
	}
	//ROIAna.RedrawWindow();
}
void CThyroidAna1::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
void CThyroidAna1::Draw_box(Graphics *G, CRect Rect)
{

	G->FillRectangle(&SolidBrush(Color(255*0.35,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}

int CThyroidAna1::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	//display series images
	DisGraph.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1001);	

	ROIAna.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1002);

	ROIGrph.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1003);

	HistGrwnd.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1004);

	//Barwnd.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1005);

	return 0;
}

void CThyroidAna1::LoadDICOM(int index)
{

	CRect rect=ROIAna.rcWindow;	
	
	m_RectDicom=rect;
	int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
	if (rect.Width()>=tmp)
	{
		m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
		m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
	}
	else 
	{
		m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
		m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

	}

	//ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,0,DisGraph.nBytesP,m_RectDicom,AngRota);


	int max1=0;
	for (int i=0;i<DisGraph.nCols*DisGraph.nRows;i++)
	{
		max1=max1 > DisGraph.pDataTemp[i] ? max1: DisGraph.pDataTemp[i] ;
	}

	
	//play frame with 3 color,now we dont care count
	//ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,0,1,m_RectDicom,AngRota);
	
	//colormode
	if(m_pmodeless)
	{	
		ROIAna.Clrmap_mode=m_pmodeless->clr_wnd.Color_mode;		
	}
	else
	{
		ROIAna.Clrmap_mode="NIH";	
	}



	ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

	if (first1==FALSE)
	{
		Rect_Original=CRect(rect.Width()/2-DisGraph.nCols/2,rect.Height()/2-DisGraph.nRows/2,rect.Width()/2+DisGraph.nCols/2,rect.Height()/2+DisGraph.nRows/2);	
		first1=TRUE;
	}

	
}

void CThyroidAna1::OnMouseMove(UINT nFlags, CPoint point)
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
 
 	//rotate
 
 	if(m_btn_rotate.rect.PtInRect(point)) 
 	{
 		if(m_btn_rotate.IsMouse_on == false)
 		{
 			m_btn_rotate.Img_now = m_btn_rotate.Img_Mouse_On;
 			m_btn_rotate.IsMouse_on = true;
 			RedrawWindow(m_btn_rotate.rect);
 		}
 	}
 	else if(m_btn_rotate.IsMouse_on == true)
 	{
 		m_btn_rotate.Img_now = m_btn_rotate.Img_bg;
 		m_btn_rotate.IsMouse_on = false;
 		RedrawWindow(m_btn_rotate.rect);
 	}



	//roi rectangle

	if(m_btn_rect.rect.PtInRect(point)) 
	{
		if(m_btn_rect.IsMouse_on == false)
		{
			m_btn_rect.Img_now = m_btn_rect.Img_Mouse_On;
			m_btn_rect.IsMouse_on = true;
			RedrawWindow(m_btn_rect.rect);
		}
	}
	else if(m_btn_rect.IsMouse_on == true)
	{
		m_btn_rect.Img_now = m_btn_rect.Img_bg;
		m_btn_rect.IsMouse_on = false;
		RedrawWindow(m_btn_rect.rect);
	}

	//circle ROI
	if(m_btn_cir.rect.PtInRect(point)) 
	{
		if(m_btn_cir.IsMouse_on == false)
		{
			m_btn_cir.Img_now = m_btn_cir.Img_Mouse_On;
			m_btn_cir.IsMouse_on = true;
			RedrawWindow(m_btn_cir.rect);
		}
	}
	else if(m_btn_cir.IsMouse_on == true)
	{
		m_btn_cir.Img_now = m_btn_cir.Img_bg;
		m_btn_cir.IsMouse_on = false;
		RedrawWindow(m_btn_cir.rect);
	}


	//btn poly start
	if(m_btn_polystart.rect.PtInRect(point)) 
	{
		if(m_btn_polystart.IsMouse_on == false)
		{
			m_btn_polystart.Img_now = m_btn_polystart.Img_Mouse_On;
			m_btn_polystart.IsMouse_on = true;
			RedrawWindow(m_btn_polystart.rect);
		}
	}
	else if(m_btn_polystart.IsMouse_on == true)
	{
		m_btn_polystart.Img_now = m_btn_polystart.Img_bg;
		m_btn_polystart.IsMouse_on = false;
		RedrawWindow(m_btn_polystart.rect);
	}

	//enable zoom control button
	ZoomUpdate_MouseMove(point);

	if (DisGraph.AnROIFLG)
	{
		//reset button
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


		//saveimg button

		//reset button
		if(m_btn_saveimg.rect.PtInRect(point)) 
		{
			if(m_btn_saveimg.IsMouse_on == false)
			{
				m_btn_saveimg.Img_now = m_btn_saveimg.Img_Mouse_On;
				m_btn_saveimg.IsMouse_on = true;
				RedrawWindow(m_btn_saveimg.rect);
			}
		}
		else if(m_btn_saveimg.IsMouse_on == true)
		{
			m_btn_saveimg.Img_now = m_btn_saveimg.Img_bg;
			m_btn_saveimg.IsMouse_on = false;
			RedrawWindow(m_btn_saveimg.rect);
		}

		if(m_btn_saveimg_jpg.rect.PtInRect(point)) 
		{
			if(m_btn_saveimg_jpg.IsMouse_on == false)
			{
				m_btn_saveimg_jpg.Img_now = m_btn_saveimg_jpg.Img_Mouse_On;
				m_btn_saveimg_jpg.IsMouse_on = true;
				RedrawWindow(m_btn_saveimg_jpg.rect);
			}
		}
		else if(m_btn_saveimg_jpg.IsMouse_on == true)
		{
			m_btn_saveimg_jpg.Img_now = m_btn_saveimg_jpg.Img_bg;
			m_btn_saveimg_jpg.IsMouse_on = false;
			RedrawWindow(m_btn_saveimg_jpg.rect);
		}

		//open graph detail
		
		if(m_btn_graph_detail.rect.PtInRect(point)) 
		{
			if(m_btn_graph_detail.IsMouse_on == false)
			{
				m_btn_graph_detail.Img_now = m_btn_graph_detail.Img_Mouse_On;
				m_btn_graph_detail.IsMouse_on = true;
				RedrawWindow(m_btn_graph_detail.rect);
			}
		}
		else if(m_btn_graph_detail.IsMouse_on == true)
		{
			m_btn_graph_detail.Img_now = m_btn_graph_detail.Img_bg;
			m_btn_graph_detail.IsMouse_on = false;
			RedrawWindow(m_btn_graph_detail.rect);
		}

		//comparison image button
		if(m_btn_img_comparison.rect.PtInRect(point)) 
		{
			if(m_btn_img_comparison.IsMouse_on == false)
			{
				m_btn_img_comparison.Img_now = m_btn_img_comparison.Img_Mouse_On;
				m_btn_img_comparison.IsMouse_on = true;
				RedrawWindow(m_btn_img_comparison.rect);
			}
			else if(m_btn_img_comparison.IsMouse_on == true)
			{
				m_btn_img_comparison.Img_now = m_btn_img_comparison.Img_bg;
				m_btn_img_comparison.IsMouse_on = false;
				RedrawWindow(m_btn_img_comparison.rect);
			}
		}
		


	}
	
	

	
	//color map button
	if(m_btn_clr_map.rect.PtInRect(point)) 
	{
		if(m_btn_clr_map.IsMouse_on == false)
		{
			m_btn_clr_map.Img_now = m_btn_clr_map.Img_Mouse_On;
			m_btn_clr_map.IsMouse_on = true;
			RedrawWindow(m_btn_clr_map.rect);
		}
	}
	else if(m_btn_clr_map.IsMouse_on == true)
	{
		m_btn_clr_map.Img_now = m_btn_clr_map.Img_bg;
		m_btn_clr_map.IsMouse_on = false;
		RedrawWindow(m_btn_clr_map.rect);
	}

	//filters button
	if(m_btn_filters.rect.PtInRect(point)) 
	{
		if(m_btn_filters.IsMouse_on == false)
		{
			m_btn_filters.Img_now = m_btn_filters.Img_Mouse_On;
			m_btn_filters.IsMouse_on = true;
			RedrawWindow(m_btn_filters.rect);
		}
	}
	else if(m_btn_filters.IsMouse_on == true)
	{
		m_btn_filters.Img_now = m_btn_filters.Img_bg;
		m_btn_filters.IsMouse_on = false;
		RedrawWindow(m_btn_filters.rect);
	}

	CWnd::OnMouseMove(nFlags, point);
}


void CThyroidAna1::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	
	if (DisGraph.AnROIFLG)
	{

		if (m_zoom_ctrl.rect.PtInRect(point))
		{
			Mou_Drag_Zoo_Ctrl=TRUE;			
		}



	}

	CWnd::OnLButtonDown(nFlags, point);
}


void CThyroidAna1::OnLButtonUp(UINT nFlags, CPoint point)
{

	BOOL ChkFlg=FALSE;
	if(Mou_Drag_Zoo_Ctrl) 
	{
		Mou_Drag_Zoo_Ctrl = false;
// 		ROIAna.RedrawWindow();
// 		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

		ChkFlg=TRUE;
	}	

	if (DisGraph.AnROIFLG)
	{
		if (m_btn_start.rect.PtInRect(point)&& START_FLG == FALSE)
		{
			START_FLG=TRUE;//start
			AfxBeginThread(PlayFrame,this);
		}

		if (m_btn_pause.rect.PtInRect(point))
		{
			STOP_FLG=TRUE;
			if (START_FLG==TRUE)
			{
				START_FLG=FALSE;
			}
			CurrFrame++;
			if (CurrFrame>DisGraph.nFrame-1)
			{
				CurrFrame=0;//reset
			}
			
			ROIAna.Vertex_Rect_Pre=-1;
			ROIAna.Vertex_Cir_Pre=-1;
			ROIAna.Vertex_Poly_Pre=-1;

			ROIAna.RedrawWindow();	
			ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);
						
			RedrawWindow(CRect(m_rect_plan.left-10,m_rect_plan.top-10,m_rect_plan.right+50,m_rect_plan.bottom));


		}

		if (m_btn_done.rect.PtInRect(point))
		{
			RESET_FLG=TRUE;
			STOP_FLG=FALSE;
			START_FLG=FALSE;
			CurrFrame=0;
			RedrawWindow(CRect(m_rect_plan.left-10,m_rect_plan.top-10,m_rect_plan.right+50,m_rect_plan.bottom));


		}

		//zoom control
		if(ZoomContrl(point))
		{
			ChkFlg=TRUE;
		}
	
		//rotation right 90 deg
		if (m_btn_rotate.rect.PtInRect(point))
		{


		
			AngRota=AngRota+90;
			if (AngRota==360)
			{
				AngRota=0;
			}
		
			ROIAna.Vertex_Rect_Pre=-1;
			ROIAna.Vertex_Cir_Pre=-1;
			ROIAna.Vertex_Poly_Pre=-1;

			ROIAna.RedrawWindow();	
			ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

			RedrawWindow(CRect(m_MainRect.Width()*0.75-10,m_MainRect.bottom*0.4+15-10,m_MainRect.Width()*0.8,m_MainRect.bottom*0.4+15+20));

		}

		//draw rectangle 
		if (m_btn_rect.rect.PtInRect(point))
		{		
			ROIAna.ROIRectFlg=TRUE;
			ROIAna.ROICirFlg=FALSE;
			ROIAna.ROIPolyStart=FALSE;
			ROIAna.vertex_FLg=FALSE;
			//ROIAna.ROIPolyEnd=FALSE;
		}

		if (m_btn_cir.rect.PtInRect(point))
		{		
			ROIAna.ROIRectFlg=FALSE;
			ROIAna.ROICirFlg=TRUE;
			ROIAna.ROIPolyStart=FALSE;
			ROIAna.vertex_FLg=FALSE;
			//ROIAna.ROIPolyEnd=FALSE;
		}

		//draw polygon
		if (m_btn_polystart.rect.PtInRect(point))
		{		
			ROIAna.ROIRectFlg=FALSE;
			ROIAna.ROICirFlg=FALSE;			
			ROIAna.ROIPolyStart=TRUE;
			ROIAna.vertex_FLg=FALSE;
			//ROIAna.ROIPolyEnd=FALSE;

		}

		//reset button
		if (m_btn_reset.rect.PtInRect(point))
		{
			int m=10;
		}

		//color map
		if (m_btn_clr_map.rect.PtInRect(point))
		{

			


// 			FILE *f;
// 			f=fopen("ParentofTheshold.txt","w");
// 
// 			//==0: CThyroidAna1
// 			//=1:CImgAnaDetailBG.CCompareROI
// 			//=2:CImgAnaDetailBG.CCompareROI1
// 			fprintf(f,"%d\n",0); //first by view check box
// 			fclose(f);
 		
			int ind_x=HistGrwnd.m_hist.nXMax;			

			for(int i=0;i<4096;i++)
			{
				if (HistGrwnd.m_hist.m_ChCnt[i]>0)
				{
					ind_x=i;
				}
			}


			if(m_pmodeless)
			{	
				m_pmodeless->SetForegroundWindow();
			}
			else
			{
				m_pmodeless = new CClrBk(this);
				m_pmodeless->Create(CClrBk::IDD,GetDesktopWindow());	

				//normalize distance
				double max1=0;

				int m_interv=float(ind_x)/float(255);				

				for(int i=0;i<255;i++)
				{
					double sum1=0;

					for (int j=0;j<m_interv;j++)
					{
						sum1=sum1+HistGrwnd.m_hist.m_ChCnt[i*m_interv+j];
					}

					m_pmodeless->clr_wnd.m_dis[i]=double(sum1)/double(m_interv);

					if (m_pmodeless->clr_wnd.m_dis[i]>max1)
					{
						max1=m_pmodeless->clr_wnd.m_dis[i];
					}

				}


				for(int i=0;i<255;i++)
				{
					if (max1>0)
					{
						m_pmodeless->clr_wnd.m_dis[i]=m_pmodeless->clr_wnd.m_dis[i]/max1;
					}
					else 	m_pmodeless->clr_wnd.m_dis[i]=0;
				}

				m_pmodeless->ShowWindow(SW_SHOW);
			}

		}

		//filter button

		if (m_btn_filters.rect.PtInRect(point))
		{
			CMenu menu1;
			menu1.LoadMenuA(IDR_MENU_FILTER);	

			ClientToScreen(&point);	
	
			if (Curr_Filter>0)
			{
				menu1.CheckMenuItem(Curr_Filter,MF_CHECKED);
			}			

			menu1.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN ,point.x,point.y,this);

			menu1.DestroyMenu();
		}


		//save dicom iamge

		if (m_btn_saveimg.rect.PtInRect(point))
		{
			int m_ck=MessageBox("Are you want save image?", "Confirmation", 
				MB_ICONWARNING|MB_OKCANCEL);

			if(m_ck==1)
			{


				CString DirImg;
				FILE *f;
				f=fopen(_T("ImageDir.txt"),"r");
				char* str1=new char[1000];
				fgets(str1,1000,f);
				DirImg=CString(str1);
				fclose(f);
				//	delete []str1;
				DirImg=DirImg.Left(DirImg.GetLength()-1);

				//	DirImg="D:\setup software\foobar2000_Darkone-v4_ZingMp3_colorMetro_Fix\foobar2000";


				//process with folder name
				//start*****************************************
				int m1=DirImg.GetLength();		

				int cntindx[30];
				for (int i=0;i<30;i++)
				{
					cntindx[i]=0;
				}

				//convert
				int ntime=0;

				for (int i=0;i<m1;i++)
				{
					char c1=str1[i];

					if(str1[i]==92) //"\"
					{		
						cntindx[ntime]=i;
						ntime=ntime+1;
					}
				}



				CString dirimg1=NULL;

				int idx0=0,idx1=0;
				CString str_tmp;

				for (int i=0;i<ntime;i++)
				{
					idx0=idx1;
					idx1=cntindx[i];

					str_tmp=DirImg.Mid(idx0,idx1-idx0);

					idx1=idx1+1;

					if (dirimg1.GetLength()>0)
					{
						dirimg1=dirimg1+"\\"+str_tmp;
					}
					else
					{
						dirimg1=str_tmp;
					}

				}

				int m2=dirimg1.GetLength();

				str_tmp=DirImg.Right(m1-m2-1);

				dirimg1=dirimg1+"\\"+str_tmp;


				//end******************************************


				CTime t=CTime::GetCurrentTime();
				CString m_strtime=t.Format(_T("%H:%M:%S"));

				CString hh=m_strtime.Left(2);
				CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
				CString minmin=tmp.Left(2);
				CString secs1=tmp.Right(2);

				CString time1=hh+minmin+secs1;

				COleDateTime m_date=COleDateTime::GetCurrentTime();;
				CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

				m_strdate=m_date.Format(_T("%Y/%m/%d"));

				CString date1=Time_Modify_str(m_strdate);


				CString name1=dirimg1+"\\"+date1+time1;

				//name1="K:\Thyroid SW\TB_2014.01.03(updated20140415)";


				TCHAR szFilters[]= _T("*.dcm");

				CFileDialog fileDlg(FALSE, "dcm", name1,	OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, szFilters);
				
				
				if(fileDlg.DoModal() == IDOK)
				{
					CString pathName = fileDlg.GetPathName();

					CString fileName = fileDlg.GetFileTitle();
					CString szName=fileName+".dcm";

					//save dicom file
					//save into file
					FILE *f;
					f=fopen(_T("NoFrame.txt"),"w");
					fprintf(f,"%d\n",DisGraph.nFrame);
					fclose(f);

					int m12=DisGraph.TimeFramArr[DisGraph.ImgSelect-1];
					f=fopen(_T("TimeFrame.txt"),"w");
					fprintf(f,"%d\n",m12);
					fclose(f);


					//convert 
					float *pData_Orig;

					pData_Orig=new float[DisGraph.nLength];

					for (int i=0;i<DisGraph.nLength;i++)
					{
						pData_Orig[i]=0;					
					}


					for (int i=0;i<DisGraph.nLength;i++)
					{
						int m1=Char2Int(DisGraph.pDataTemp[i]);

						float m2=float(m1)*float(65535)/float(255);

						m1=int(m2);				

						if (m1<0) m1=0;
						if (m1>65535) m1=65535;

						pData_Orig[i]=m1;
					}


					CDicomLib dicom;
					int nBytes=2;

					dicom.Save(pathName,pData_Orig,DisGraph.nCols,DisGraph.nRows,nBytes);

					if (pData_Orig) 
					{
						delete [] pData_Orig;
						pData_Orig=NULL;
					}

					DisGraph.CLearALL();
					DisGraph.nImg=DisGraph.SearchImgID();
					DisGraph.RedrawWindow();


				}

				
			}

		}


		//save jpeg
		if (m_btn_saveimg_jpg.rect.PtInRect(point))
		{
			//

			CString DirImg;
			FILE *f;
			f=fopen(_T("ImageDir.txt"),"r");
			char* str1=new char[1000];
			fgets(str1,1000,f);
			DirImg=CString(str1);
			fclose(f);
			//	delete []str1;
			DirImg=DirImg.Left(DirImg.GetLength()-1);

			//	DirImg="D:\setup software\foobar2000_Darkone-v4_ZingMp3_colorMetro_Fix\foobar2000";


			//process with folder name
			//start*****************************************
			int m1=DirImg.GetLength();		

			int cntindx[30];
			for (int i=0;i<30;i++)
			{
				cntindx[i]=0;
			}

			//convert
			int ntime=0;

			for (int i=0;i<m1;i++)
			{
				char c1=str1[i];

				if(str1[i]==92) //"\"
				{		
					cntindx[ntime]=i;
					ntime=ntime+1;
				}
			}



			CString dirimg1=NULL;

			int idx0=0,idx1=0;
			CString str_tmp;

			for (int i=0;i<ntime;i++)
			{
				idx0=idx1;
				idx1=cntindx[i];

				str_tmp=DirImg.Mid(idx0,idx1-idx0);

				idx1=idx1+1;

				if (dirimg1.GetLength()>0)
				{
					dirimg1=dirimg1+"\\"+str_tmp;
				}
				else
				{
					dirimg1=str_tmp;
				}

			}

			int m2=dirimg1.GetLength();

			str_tmp=DirImg.Right(m1-m2-1);

			dirimg1=dirimg1+"\\"+str_tmp;


			//end******************************************


			CTime t=CTime::GetCurrentTime();
			CString m_strtime=t.Format(_T("%H:%M:%S"));

			CString hh=m_strtime.Left(2);
			CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
			CString minmin=tmp.Left(2);
			CString secs1=tmp.Right(2);

			CString time1=hh+minmin+secs1;

			COleDateTime m_date=COleDateTime::GetCurrentTime();;
			CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

			m_strdate=m_date.Format(_T("%Y/%m/%d"));

			CString date1=Time_Modify_str(m_strdate);


			CString name1=dirimg1+"\\"+date1+time1;

			//name1="K:\Thyroid SW\TB_2014.01.03(updated20140415)";


			TCHAR szFilters[]= _T("*.jpg");

			CFileDialog fileDlg(FALSE, "jpg", name1,	OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, szFilters);


			//take capture image
			int CX = GetSystemMetrics( SM_CXSCREEN );
			int CY = GetSystemMetrics( SM_CYSCREEN );

			double cx_res=1;

			if(CX==1536)
			{
				cx_res=1.25; //=1536/1920
			}

			CRect rect1;
			rect1.top=m_MainRect.bottom*0.4+40;
			rect1.bottom=m_MainRect.bottom-40;
			rect1.left=m_MainRect.Width()*0.35;
			rect1.right=m_MainRect.Width()*0.8;


			CRect rect;
			::GetWindowRect(GetSafeHwnd(), &rect);
			//save AROI Image

			CRect rect2;
			rect2.left=rect.left+rect1.left;
			rect2.top=rect.top+rect1.top;

			rect2.left=rect2.left*cx_res;
			rect2.top=rect2.top*cx_res;	

			rect2.right=rect2.left+rect1.Width()*cx_res;
			rect2.bottom=rect2.top+rect1.Height()*cx_res;		

			screenCapturePart(rect2.left,rect2.top,rect2.Width(),rect2.Height(),"ROIana.jpg");

			if(fileDlg.DoModal() == IDOK)
			{
				CString pathName = fileDlg.GetPathName();

				CString fileName = fileDlg.GetFileTitle();
				CString szName=fileName+".jpg";

				BOOL ck=TRUE;
				CopyFile("ROIana.jpg",pathName,ck);
			}

		}
		// reset button
		if (m_btn_reset.rect.PtInRect(point))
		{
			//
			Reset_Zoom_Bright_Contrast();
			
			//
			
		
			//save
			ULONG Sum1=0;

// 			for (int i=0;i<DisGraph.nLength;i++)
// 			{
// 				if (DisGraph.ImgSelect>0)
// 				{
// 					DisGraph.pDataTemp[i]=DisGraph.pData[DisGraph.ImgSelect-1][i];				
// 					DisGraph.pDataTemp1[i]=DisGraph.pData[DisGraph.ImgSelect-1][i];	
// 				}			
// 
// 				//Sum1=Sum1+Char2Int(pDataTemp[i]);
// 			}

			DisGraph.pDataTemp=GaussFilt(DisGraph.pDataTemp,DisGraph.pData[DisGraph.ImgSelect-1],DisGraph.nRows,DisGraph.nCols,DisGraph.nLength,DisGraph.nFrame,GAUS_SIGMA);
			DisGraph.pDataTemp1=GaussFilt(DisGraph.pDataTemp1,DisGraph.pData[DisGraph.ImgSelect-1],DisGraph.nRows,DisGraph.nCols,DisGraph.nLength,DisGraph.nFrame,GAUS_SIGMA);

			DisGraph.avg_img=double(Sum1)/double(DisGraph.nLength+16);
	


			Percnt=100;
			CurrFrame=0;
			AngRota=0;

			RedrawWindow(CRect(m_rect_plan.left-10,m_rect_plan.top-10,m_rect_plan.right+50,m_rect_plan.bottom));

			RedrawWindow(CRect(m_MainRect.Width()*0.75-10,m_MainRect.bottom*0.4+15-10,m_MainRect.Width()*0.8,m_MainRect.bottom*0.4+15+20));

			ROIAna.Chck_Redraw_Wnd=TRUE;	

			ROIAna.Check_Contrast=TRUE;

			if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
			{
				if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
				{
					ROIAna.Check_Contrast=FALSE;
				}

			}
			

			ROIAna.RedrawWindow(); 

			LoadDICOM(DisGraph.ImgSelect-1); 				

			//HistGrwnd.RedrawWindow();
			// Update histogram		

			HistGrwnd.m_hist.Clear();			
			HistGrwnd.min_pt=CPoint(HistGrwnd.rcData.left,HistGrwnd.rcData.bottom);
			HistGrwnd.max_pt=CPoint(HistGrwnd.rcData.right,HistGrwnd.rcData.top);

			for (int i=0;i<DisGraph.nLength;i++)
			{

				if (HistGrwnd.m_hist.MaxValue<DisGraph.pDataTemp[i])
				{	
					HistGrwnd.m_hist.MaxValue=DisGraph.pDataTemp[i];
				}
			}

			DisGraph.MaxCnt_pDataTemp=HistGrwnd.m_hist.MaxValue;


			//show histogram
			for (int i=0;i<DisGraph.nLength;i++)
			{
				unsigned short m_ch1=DisGraph.pDataTemp[i];						

				m_ch1=int((double(m_ch1)/double(HistGrwnd.m_hist.MaxValue)*double(4096)));

				if (m_ch1>4095||m_ch1<=0) continue;

				HistGrwnd.m_hist.Add(m_ch1);

			}

			HistGrwnd.RedrawWindow();
			//reset
			Reset_Zoom_Bright_Contrast();



			GrayIndx=0;

			//ROIAna.Clear();
			//ROIAna.RedrawWindow();     			
			
		}


		//graph detail button
		if (m_btn_graph_detail.rect.PtInRect(point))
		{
			int CX = GetSystemMetrics( SM_CXSCREEN );
			int CY = GetSystemMetrics( SM_CYSCREEN );

			double cx_res=1;
		
			if(CX==1536)
			{
				cx_res=1.25; //=1536/1920
			}
			
			CRect rect1;
			rect1.top=m_MainRect.bottom*0.4+40;
			rect1.bottom=m_MainRect.bottom-40;
			rect1.left=m_MainRect.Width()*0.35;
			rect1.right=m_MainRect.Width()*0.8;


			CRect rect;
			::GetWindowRect(GetSafeHwnd(), &rect);
			//save AROI Image

			CRect rect2;
			rect2.left=rect.left+rect1.left;
			rect2.top=rect.top+rect1.top;

			rect2.left=rect2.left*cx_res;
			rect2.top=rect2.top*cx_res;	

			rect2.right=rect2.left+rect1.Width()*cx_res;
			rect2.bottom=rect2.top+rect1.Height()*cx_res;		
		
			screenCapturePart(rect2.left,rect2.top,rect2.Width(),rect2.Height(),"ImageAnaTmp.bmp");
			
			//save data
			//rect data

			FILE *f,*f1,*f2,*f3,*f4,*f5,*f6,*f7,*f8,*f9,*f10,*f11;

			float tmp=0;

			f=fopen("ROI_TotalCnt.bin","wb");
			f1=fopen("ROI_Totalpixel.bin","wb");
			f2=fopen("ROI_Max.bin","wb");
			f3=fopen("ROI_Min.bin","wb");
			f4=fopen("ROI_Avg.bin","wb");
			f5=fopen("ROI_Var.bin","wb");
			f6=fopen("ROI_Std.bin","wb");
			f7=fopen("ROI_Median.bin","wb");
			f8=fopen("ROI_Size.bin","wb");
			f9=fopen("ROI_Frame.bin","wb");
			f10=fopen("ROI_TimeFrame.bin","wb");
			f11=fopen("ROI_Type.bin","wb");

			for (int i=0;i<ROIGrph.nFrame;i++)
			{
				 tmp=ROIGrph.TotalCnt_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f);

				 tmp=ROIGrph.Totalpixel_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f1);

				 tmp=ROIGrph.Max_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f2);

				 tmp=ROIGrph.Min_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f3);

				 tmp=ROIGrph.Avg_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f4);

				 tmp=ROIGrph.Var_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f5);

				 tmp=ROIGrph.Std_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f6);

				 tmp=ROIGrph.Median_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f7);

				 tmp=ROIGrph.Size_roi[i];	
				 fwrite(&tmp,1,sizeof(float),f8);
			}


			tmp=ROIGrph.nFrame;	
			fwrite(&tmp,1,sizeof(float),f9);
				
			tmp=ROIGrph.TimeFrame;
			fwrite(&tmp,1,sizeof(float),f10);

			if (ROIGrph.RectROI_Select==TRUE) tmp=1;
			if (ROIGrph.CirROI_Select==TRUE) tmp=2;
			if (ROIGrph.PolyROI_Select==TRUE) tmp=3;
			
			if(ROIGrph.RectROI_Select==FALSE&&ROIGrph.CirROI_Select==FALSE&&ROIGrph.PolyROI_Select==FALSE)
			{
				tmp=4;
			}

			fwrite(&tmp,1,sizeof(float),f11);


			fclose(f);
			fclose(f1);
			fclose(f2);
			fclose(f3);
			fclose(f4);
			fclose(f5);
			fclose(f6);
			fclose(f7);
			fclose(f8);
			fclose(f9);
			fclose(f10);			

			fclose(f11);


			Inten_detail_grph.DoModal();


			int m=10;
		}	
	
	}

	//image comparison
	if (m_btn_img_comparison.rect.PtInRect(point))
	{
	
		ImgAnaDetail_grph.DoModal();
		int m=10;
	}

	if (ChkFlg)
	{
		ROIAna.RedrawWindow();
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

	}


	
	
	
	CWnd::OnLButtonUp(nFlags, point);
}
UINT CThyroidAna1::PlayFrame(LPVOID pParam)
{
	CThyroidAna1* dlg=(CThyroidAna1*)pParam;

	if (dlg->START_FLG==TRUE) //start
	{

		int temp=0;
		if (dlg->STOP_FLG==TRUE) //stop
		{
			temp=dlg->CurrFrame;
			dlg->STOP_FLG=FALSE;

			if (temp>dlg->DisGraph.nFrame)
			{
				temp=0;//reset
			}
		}
		for (int i=temp;i<dlg->DisGraph.nFrame;i=i+1)
		{
			Sleep(1000);

			if (dlg->STOP_FLG==TRUE||dlg->RESET_FLG==TRUE)
			{
				dlg->RESET_FLG=FALSE;
				AfxEndThread(0,1);
			}
			dlg->ROIAna.PlayFrame_Float(dlg->DisGraph.pDataTemp,dlg->DisGraph.nCols,dlg->DisGraph.nRows,i,dlg->DisGraph.nBytesP,dlg->m_RectDicom,dlg->AngRota);

			

			dlg->CurrFrame=i;				
			dlg->RedrawWindow(CRect(dlg->m_rect_plan.left-10,dlg->m_rect_plan.top-10,dlg->m_rect_plan.right+50,dlg->m_rect_plan.bottom));

			if (i==dlg->DisGraph.nFrame-1)
			{
				i=-1;//reset
			}
		}		
	}



	return TRUE;
}
BOOL CThyroidAna1::ZoomContrl(CPoint point)
{
	BOOL ChkFlg1=FALSE;

	//scale out:100 to 300%
	//scale it:100 to 10 %
	//percent tage:10%

	if(m_zoom_out.rect.PtInRect(point))
	{
		if(m_zoom_ctrl.rect.right>m_zoom_in.rect.left&&(m_zoom_ctrl.rect.right<m_zoom_out.rect.left))
		{
			if (Percnt>=MinZoo&&Percnt<=MaxZoo-10)
			{
				Percnt=Percnt+10;
				if (Percnt>=100&&Percnt<=MaxZoo)
				{
					int delx=double((Percnt-100)/double(MaxZoo-100))*double((m_zoom_out.rect.left-m_zoom_in.rect.right)/2);
				
					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx+20,
						m_zoom_in.rect.bottom);

					CRect rect=ROIAna.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}
				}


				if (Percnt<100&&Percnt>=MinZoo)
				{	
					int delx=double(-Percnt+100)*((m_zoom_out.rect.left-m_zoom_in.rect.right)/2)/(100-MinZoo);
					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)-delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20-delx,
						m_zoom_in.rect.bottom);

					CRect rect=ROIAna.rcWindow;
					
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}

				}

				char *intStr = new char[10];
				itoa(Percnt,intStr,10);
				PerCap=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
				RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

				if (Percnt==100)
				{
					CRect rect=ROIAna.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}
				}


				int ratex,ratey;
				ratex=(Percnt-100)*DisGraph.size_x/2/100;
				ratey=(Percnt-100)*DisGraph.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


// 				ROIAna.RedrawWindow();
// 				ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

				ChkFlg1=TRUE;

				ROIAna.Chck_Redraw_Wnd=TRUE;	

				ROIAna.Check_Contrast=TRUE;

				if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
				{
					if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
					{
						ROIAna.Check_Contrast=FALSE;
					}

				}

				//ROIAna.RedrawWindow();
			}

		}

	}


	//zoom in
	if(m_zoom_in.rect.PtInRect(point))
	{
		if(m_zoom_in.rect.right<m_zoom_ctrl.rect.left&&(m_zoom_ctrl.rect.right<m_zoom_out.rect.right))
		{
			if (Percnt>=MinZoo+10&&Percnt<MaxZoo)
			{
				Percnt=Percnt-10;
				if (Percnt>100&&Percnt<MaxZoo)
				{
					int delx=double(Percnt-100)/double(MaxZoo-100)*double((m_zoom_out.rect.left-m_zoom_in.rect.right)/2);
					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20+delx,
						m_zoom_in.rect.bottom);


					CRect rect=ROIAna.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}


				}

				if (Percnt<100&&Percnt>=10)
				{
					int delx=double(-Percnt+100)*((m_zoom_out.rect.left-m_zoom_in.rect.right)/2)/(100-MinZoo);

					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)-delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20-delx,
						m_zoom_in.rect.bottom);


					CRect rect=ROIAna.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}

				}

				if (Percnt==100)
				{
					CRect rect=ROIAna.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

					}
				}


				char *intStr = new char[10];
				itoa(Percnt,intStr,10);
				PerCap=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
				RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

				int ratex,ratey;

				ratex=(Percnt-100)*DisGraph.size_x/2/100;
				ratey=(Percnt-100)*DisGraph.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}

// 				ROIAna.RedrawWindow();
// 				ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

				ChkFlg1=TRUE;

				ROIAna.Chck_Redraw_Wnd=TRUE;	

				ROIAna.Check_Contrast=TRUE;

				if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
				{
					if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
					{
						ROIAna.Check_Contrast=FALSE;
					}

				}

			}
		}

	}

	return ChkFlg1;
}

void CThyroidAna1::ZoomUpdate_MouseMove(CPoint point)
{

	if (Mou_Drag_Zoo_Ctrl)
	{
		if(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom).PtInRect(point))
		{

			m_zoom_ctrl.rect = CRect(point.x-(m_zoom_ctrl.rect.Width()/2), 
				m_zoom_ctrl.rect.top,
				point.x+(m_zoom_ctrl.rect.Width()/2),
				m_zoom_ctrl.rect.bottom);

			float deltax=(m_zoom_ctrl.rect.left+m_zoom_ctrl.rect.left)/2-(m_zoom_in.rect.right+(m_zoom_out.rect.left-m_zoom_in.rect.right)/2);



			if (deltax>0) //zooming out
			{
				Percnt=deltax*(MaxZoo-100)/(m_zoom_out.rect.right/2-m_zoom_in.rect.left/2)+100;				

				CRect rect=ROIAna.rcWindow;

				m_RectDicom=rect;
				int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

				}
				
				
				int ratex,ratey;

				ratex=(Percnt-100)*DisGraph.size_x/2/100;
				ratey=(Percnt-100)*DisGraph.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


			}
			else if (deltax<0)
			{
				Percnt=deltax*(100-MinZoo)/(m_zoom_out.rect.right/2-m_zoom_in.rect.left/2)+100;

				CRect rect=ROIAna.rcWindow;
				m_RectDicom=rect;
				int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

				}

				int ratex,ratey;
				
				ratex=(Percnt-100)*DisGraph.size_x/2/100;
				ratey=(Percnt-100)*DisGraph.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);
				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


			}

			else if (deltax==0)
			{
				Percnt=100;
				CRect rect=ROIAna.rcWindow;
				m_RectDicom=rect;
				int tmp=rect.Height()*DisGraph.nCols/DisGraph.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*DisGraph.nCols/DisGraph.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*DisGraph.nCols/DisGraph.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*DisGraph.nRows/DisGraph.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*DisGraph.nRows/DisGraph.nCols/2;

				}

			}


			char *intStr = new char[10];
			itoa(Percnt,intStr,10);
			PerCap=CString(intStr)+"%";
			delete []intStr;


			RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
			RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

		//	ROIAna.RedrawWindow();
		//	ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

			ROIAna.Chck_Redraw_Wnd=TRUE;	

			ROIAna.Check_Contrast=TRUE;

			if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
			{
				if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
				{
					ROIAna.Check_Contrast=FALSE;
				}

			}

		//	ROIAna.RedrawWindow();

		}				
	}


}

void CThyroidAna1::Gauss_Filter()
{
	CGaussDlg dlg;
	if (dlg.DoModal()==IDOK&&dlg.m_sigma>0)
	{
		int sizek=0;
		int sigma_1=0;
		if(dlg.m_sigma%2==0)
		{
			sizek=dlg.m_sigma+1;
			sigma_1=double(dlg.m_sigma)/double(2);
		}
		else
		{
			sizek=dlg.m_sigma;
			sigma_1=double(dlg.m_sigma-1)/double(2);
		}

		if (sigma_1>0)
		{
			double **Gkernel;
			Gkernel=new double *[sizek];
			for (int i=0;i<sizek;i++)
			{
				Gkernel[i]=new double [sizek];
			}

			Gkernel=FunctGauss(Gkernel,dlg.m_sigma,sizek);
			
			for (int i=0;i<DisGraph.nLength;i++)
			{
				DisGraph.pDataTemp1[i]=0;	
				DisGraph.pDataTemp[i]=0;

			}

			double sum1=0;
			int FrmLength=DisGraph.nCols*DisGraph.nRows;

			for (int nFrm=0;nFrm<DisGraph.nFrame;nFrm++)
			{
				for (int i=int(sizek/2);i<DisGraph.nRows-int(sizek/2);i++)
				{
					for (int j=int(sizek/2);j<DisGraph.nCols-int(sizek/2);j++)
					{
						int temp=FrmLength*nFrm+i*DisGraph.nCols+j;
						int cnt=0;

						for (int k=0;k<sizek;k++)
						{
							for (int q=0;q<sizek;q++)
							{
								int temp2=FrmLength*nFrm+(i+int(sizek/2)-k)*DisGraph.nCols+j+int(sizek/2)-q;

								if (temp2<0||temp2>=DisGraph.nLength) continue;
								
								sum1=sum1+(DisGraph.pData[DisGraph.ImgSelect-1][temp2])*Gkernel[k][q];							
								cnt=cnt+1;
							}
						}						

						DisGraph.pDataTemp[temp]=(int(sum1));
						DisGraph.pDataTemp1[temp]=(int(sum1));					
						sum1=0;
					}
				}
			}


			//ROIAna.RedrawWindow();
			ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

			ROIAna.Chck_Redraw_Wnd=TRUE;	

			ROIAna.Check_Contrast=TRUE;

			if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
			{
				if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
				{
					ROIAna.Check_Contrast=FALSE;
				}

			}

			for (int i=0;i<sizek;i++) delete []Gkernel[i];
			delete []Gkernel;
			Gkernel=0;

			Pre_Filter=Curr_Filter;
			Curr_Filter=IDR_MN_GAUSS;

		}	
	}

	
}
void CThyroidAna1:: Median_Filter()
{

	
	CMedianFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];
		
 		for (int i=0;i<DisGraph.nLength;i++)
 		{
 			DisGraph.pDataTemp1[i]=0;	
 			DisGraph.pDataTemp[i]=0;
 
 		}
	

		int FrmLength=DisGraph.nCols*DisGraph.nRows*DisGraph.nBytesP;

		for (int nFrm=0;nFrm<DisGraph.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<DisGraph.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<DisGraph.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*DisGraph.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*DisGraph.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=DisGraph.nLength) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(DisGraph.pData[DisGraph.ImgSelect-1][temp2]);
							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					DisGraph.pDataTemp[temp]=(int(Median_Sort(Gkernel,sizew)));		
					DisGraph.pDataTemp1[temp]=(int(Median_Sort(Gkernel,sizew)));	
					
				}
			}
		}

		//ROIAna.RedrawWindow();
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

		ROIAna.Chck_Redraw_Wnd=TRUE;	

		ROIAna.Check_Contrast=TRUE;

		if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
		{
			if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
			{
				ROIAna.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDR_MN_MEDIAN;
		
	}
	

}
void CThyroidAna1::Mean_Filter()
{
	
	CMeanFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<DisGraph.nLength;i++)
		{
			DisGraph.pDataTemp1[i]=0;	
			DisGraph.pDataTemp[i]=0;

		}

		int FrmLength=DisGraph.nCols*DisGraph.nRows*DisGraph.nBytesP;

		for (int nFrm=0;nFrm<DisGraph.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<DisGraph.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<DisGraph.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*DisGraph.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*DisGraph.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=DisGraph.nLength) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(DisGraph.pData[DisGraph.ImgSelect-1][temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					DisGraph.pDataTemp[temp]=(int(Mean_Avg(Gkernel,sizew)));
					DisGraph.pDataTemp1[temp]=(int(Mean_Avg(Gkernel,sizew)));

				}
			}
		}

		//ROIAna.RedrawWindow();
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

		ROIAna.Chck_Redraw_Wnd=TRUE;	

		ROIAna.Check_Contrast=TRUE;

		if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
		{
			if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
			{
				ROIAna.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDR_MN_MEAN;

	}

}
void CThyroidAna1::Max_Filter()
{
	
	CMaxFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<DisGraph.nLength;i++)
		{
			DisGraph.pDataTemp1[i]=0;	
			DisGraph.pDataTemp[i]=0;

		}

		int FrmLength=DisGraph.nCols*DisGraph.nRows*DisGraph.nBytesP;

		for (int nFrm=0;nFrm<DisGraph.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<DisGraph.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<DisGraph.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*DisGraph.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*DisGraph.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=DisGraph.nLength) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(DisGraph.pData[DisGraph.ImgSelect-1][temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					DisGraph.pDataTemp[temp]=(int(Max_Arr(Gkernel,sizew)));	
					DisGraph.pDataTemp1[temp]=(int(Max_Arr(Gkernel,sizew)));	

				}
			}
		}

		//ROIAna.RedrawWindow();
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

		ROIAna.Chck_Redraw_Wnd=TRUE;	

		ROIAna.Check_Contrast=TRUE;

		if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
		{
			if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
			{
				ROIAna.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDR_MN_MAXIMUM;

	}


}
void CThyroidAna1::Min_Filter()
{
	
	CMinFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<DisGraph.nLength;i++)
		{
			DisGraph.pDataTemp1[i]=0;	
			DisGraph.pDataTemp[i]=0;

		}

		int FrmLength=DisGraph.nCols*DisGraph.nRows*DisGraph.nBytesP;

		for (int nFrm=0;nFrm<DisGraph.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<DisGraph.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<DisGraph.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*DisGraph.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*DisGraph.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=DisGraph.nLength) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(DisGraph.pData[DisGraph.ImgSelect-1][temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					DisGraph.pDataTemp[temp]=(int(Min_Arr(Gkernel,sizew)));	
					DisGraph.pDataTemp1[temp]=(int(Min_Arr(Gkernel,sizew)));		

				}
			}
		}

		//ROIAna.RedrawWindow();
		ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

		ROIAna.Chck_Redraw_Wnd=TRUE;	

		ROIAna.Check_Contrast=TRUE;

		if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
		{
			if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
			{
				ROIAna.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=ID_MN_MINIMUM;
	}


}
void CThyroidAna1::None_Filter()
{

	for (int i=0;i<DisGraph.nLength;i++)
	{
		DisGraph.pDataTemp1[i]=DisGraph.pData[DisGraph.ImgSelect-1][i];
		DisGraph.pDataTemp[i]=DisGraph.pData[DisGraph.ImgSelect-1][i];
	}

	ROIAna.PlayFrame_Float(DisGraph.pDataTemp,DisGraph.nCols,DisGraph.nRows,CurrFrame,DisGraph.nBytesP,m_RectDicom,AngRota);

	ROIAna.Chck_Redraw_Wnd=TRUE;	

	ROIAna.Check_Contrast=TRUE;

	if (ROIAna.NoPoly>0||ROIAna.NoRoiCir>0||ROIAna.NoRoiRect>0)
	{
		if (ROIAna.Vertex_Rect_Pre>=0||ROIAna.Vertex_Cir_Pre>=0||ROIAna.Vertex_Poly_Pre>=0)
		{
			ROIAna.Check_Contrast=FALSE;
		}

	}
}
void CThyroidAna1::Reset_Zoom_Bright_Contrast()
{
	//UPDATE number frame

	first1=FALSE;
	RedrawWindow(CRect(m_rect_plan.left-10,m_rect_plan.top-10,m_rect_plan.right+50,m_rect_plan.bottom));


	m_zoom_ctrl.rect=CRect((m_zoom_in.rect.right+m_zoom_out.rect.left)/2,
		m_zoom_in.rect.top,
		(m_zoom_in.rect.right+m_zoom_out.rect.left)/2+20,
		m_zoom_in.rect.bottom);


	PerCap="100 %";
	


	RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
	RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));





}
