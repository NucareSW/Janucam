// SeriesImgBG.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "SeriesImgBG.h"


// CSeriesImgBG

IMPLEMENT_DYNAMIC(CSeriesImgBG, CWnd)

CSeriesImgBG::CSeriesImgBG()
{

}

CSeriesImgBG::~CSeriesImgBG()
{
		
}
void CSeriesImgBG::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CSeriesImgBG, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
END_MESSAGE_MAP()



// CSeriesImgBG message handlers

void CSeriesImgBG::OnPaint()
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

	Gdiplus::Font smallTitle1(&fontFamily,11,FontStyleBold,UnitPixel);

	//selected image
// 
// 	text_infor.Format(_T("%s"),"Patient Image Series");
// 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF( m_MainRect.Width()*0.35,m_MainRect.top+5),&SolidBrush(Color(220,220,220))); 
// 	text_infor.ReleaseBuffer();	
// 



	//show image
	//show first frame of image
	//show first frame of image



	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
	delete _G;

}

void CSeriesImgBG::OnSize(UINT nType, int cx, int cy)
{
	
	CWnd::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here	

 	CRect rect1;
 	rect1.top=m_MainRect.top;
 	rect1.right=m_MainRect.right/2;
 	rect1.bottom=m_MainRect.bottom;
 	rect1.left=m_MainRect.left;
 	// TODO:  Add your specialized creation code here
 	m_select_cwnd.MoveWindow(rect1); //size max of image is 256*256
 
 
	CRect rect2;	

  	rect2.top=m_MainRect.top;
  	rect2.right=m_MainRect.right;
  	rect2.bottom=m_MainRect.bottom;
  	rect2.left=m_MainRect.right/2;	
  
	m_Frm_series_wnd.MoveWindow(rect2); //size max of image is 256*256



}



void CSeriesImgBG::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}

int CSeriesImgBG::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

 
 	m_select_cwnd.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1001); //size max of image is 256*256

   	m_Frm_series_wnd.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1002); //size max of image is 256*256


	return 0;
}
