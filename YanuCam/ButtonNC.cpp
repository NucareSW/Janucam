// ButtonNC.cpp : implementation file
//

#include "stdafx.h"
/*#include "Husky.h"*/
#include "ButtonNC.h"


// cpp file   
VOID CLayoutMgr::DrawBitmapTrans(IN OUT CDC* pDC, IN CBitmap* pcBitmap, IN int x, IN int y, IN COLORREF crMask)   
{   
	CBitmap     *pOldBitmapImage    = NULL;   
	CBitmap     *pOldBitmapTrans    = NULL;   
	COLORREF    clrOldBack          = 0;   
	COLORREF    clrOldText          = 0;   
	BITMAP      bm                  = {0,};   
	CDC         dcImage;   
	CDC         dcTrans;   
	CBitmap     bitmapTrans;   

	if ((NULL == pcBitmap) || (NULL == pDC))   
	{   
		return;   
	}   

	pcBitmap->GetBitmap(&bm);   
	dcImage.CreateCompatibleDC( pDC );   
	pOldBitmapImage = dcImage.SelectObject( pcBitmap );   
	clrOldBack = pDC->SetBkColor( RGB( 255, 255, 255 ) );   
	clrOldText = pDC->SetTextColor( RGB( 0, 0, 0 ) );   
	dcTrans.CreateCompatibleDC( pDC );   
	bitmapTrans.CreateBitmap( bm.bmWidth, bm.bmHeight, 1, 1, NULL );   
	pOldBitmapTrans = dcTrans.SelectObject( &bitmapTrans );   
	dcImage.SetBkColor( crMask );   
	dcTrans.BitBlt( 0, 0, bm.bmWidth, bm.bmHeight, &dcImage, 0, 0, SRCCOPY );   
	pDC->BitBlt( x, y, bm.bmWidth, bm.bmHeight, &dcImage, 0, 0, SRCINVERT );   
	pDC->BitBlt( x, y, bm.bmWidth, bm.bmHeight, &dcTrans, 0, 0, SRCAND );   
	pDC->BitBlt( x, y, bm.bmWidth, bm.bmHeight, &dcImage, 0, 0, SRCINVERT );   
	dcTrans.SelectObject( pOldBitmapTrans );   
	pDC->SetBkColor( clrOldBack );   
	pDC->SetTextColor( clrOldText );   
	bitmapTrans.DeleteObject();   
	dcTrans.DeleteDC();   
	dcImage.SelectObject( pOldBitmapImage );   
	dcImage.DeleteDC();       
}  

#include <GdiPlus.h>
#pragma comment (lib,"gdiplus")
using namespace Gdiplus;

Bitmap* PngFromResource(IN HINSTANCE hInst, IN const LPTSTR pName, IN const LPTSTR pType );

// CButtonNC

IMPLEMENT_DYNAMIC(CButtonNC, CBitmapButton)

CButtonNC::CButtonNC()
{
// 	m_pBitmap1=NULL;
// 	m_pBitmap2=NULL;
// 	m_pBitmap3=NULL;

	Up=false;
	firstUp=true;

	m_clrTrans              = RGB(255,0,255);   
	m_bMouseHover           = FALSE;   
	m_nIDBitmapResourceHover= 0;   
	ZeroMemory(&m_stTrackMouse, sizeof(m_stTrackMouse));  


	m_IsPNG = false;

	Parent_bg_res = 0;
}

CButtonNC::~CButtonNC()
{
}


BEGIN_MESSAGE_MAP(CButtonNC, CBitmapButton)
	//	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	//	ON_WM_LBUTTONDOWN()
	//	ON_WM_LBUTTONUP()
	//	ON_WM_MOUSEHOVER()
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
END_MESSAGE_MAP()



// CButtonNC message handlers



BOOL CButtonNC::Create(int ResourceID, int x , int y, CWnd* pParentWnd, UINT nID)
{
	// TODO: Add your specialized code here and/or call the base class
	//m_pBitmap1 = PngFromResource( AfxGetInstanceHandle( ), MAKEINTRESOURCE(ResourceID), _T("BMP") );
	BITMAP asd;

	CBitmap BG;
	BG.LoadBitmap(ResourceID);
	BG.GetBitmap(&asd);

	//m_bg = GetPngResource(321);


	return CBitmapButton::Create(NULL, WS_CHILD | WS_VISIBLE | BS_BITMAP | BS_OWNERDRAW , CRect(x,y,(x+asd.bmWidth),(y+asd.bmHeight)), pParentWnd, nID);
}

BOOL CButtonNC::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}


void CButtonNC::SetHoverImage(int ResourceID)
{
	//m_cBitmapHover.DeleteObject();   
	//m_cBitmapHover.LoadBitmap(ResourceID);   

	return;
}
void CButtonNC::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (FALSE == m_bMouseHover)   
	{   
		::_TrackMouseEvent(&m_stTrackMouse);   
		m_bMouseHover = TRUE;

		Invalidate(FALSE);   
	}   


	CBitmapButton::OnMouseMove(nFlags, point);
}

void CButtonNC::OnMouseLeave()
{
	// TODO: Add your message handler code here and/or call default
	m_bMouseHover = FALSE;   
	Invalidate(FALSE);   

	CBitmapButton::OnMouseLeave();   


}



void CButtonNC::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	if(m_IsPNG == true) return;
	//if(m_IsPNG == true) return;
	ASSERT(lpDIS != NULL);   
	// must have at least the first bitmap loaded before calling DrawItem   
	ASSERT(m_bitmap.m_hObject != NULL);     // required   

	// use the main bitmap for up, the selected bitmap for down   
	CBitmap* pBitmap = &m_bitmap;   
	UINT state = lpDIS->itemState;   
	if ((state & ODS_SELECTED) && m_bitmapSel.m_hObject != NULL)   
		pBitmap = &m_bitmapSel;   
	else if ((state & ODS_FOCUS) && m_bitmapFocus.m_hObject != NULL)   
		pBitmap = &m_bitmapFocus;   // third image for focused   
	else if ((state & ODS_DISABLED) && m_bitmapDisabled.m_hObject != NULL)   
		pBitmap = &m_bitmapDisabled;   // last image for disabled   
	if ((TRUE == m_bMouseHover) && NULL != m_cBitmapHover.GetSafeHandle())   
	{ 
		pBitmap = &m_cBitmapHover;
	}   

	// draw the whole button   
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);   

	CRect rect;   
	rect.CopyRect(&lpDIS->rcItem);   

	CLayoutMgr::DrawBitmapTrans(pDC, pBitmap, rect.left, rect.top, m_clrTrans);   
}


int CButtonNC::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CBitmapButton::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_stTrackMouse.cbSize       = sizeof(TRACKMOUSEEVENT);   
	m_stTrackMouse.dwFlags      = TME_LEAVE;   
	m_stTrackMouse.dwHoverTime  = HOVER_DEFAULT;   
	m_stTrackMouse.hwndTrack    = GetSafeHwnd();  

	return 0;
}

void CButtonNC::OnPaint()
{
	if(m_IsPNG){

		CBufferDC dc(this);

		Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
		Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
		//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
		//_G->SetTextRenderingHint((TextRenderingHint)4); //안티알리아싱
		//SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);
			
		if(Parent_bg_res != 0){
		//	SH_Apply_Transparent_BackGround(GetParent(),&dc,Parent_bg_res,m_MainRect,tempRect);
		}
		//-------------------------------------------------------------------------------------
		if(TRUE == m_bMouseHover ) _G->DrawImage(&Image(m_img_Hover),0,0,m_MainRect.Width(),m_MainRect.Height());
		else _G->DrawImage(&Image(m_bg),0,0,m_MainRect.Width(),m_MainRect.Height());

		//-------------------------------------------------------------------------------------
		Graphics G(dc.GetSafeHdc()); //진짜 Draw
		G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

		delete _G;

	} 
	else 
	{
		CButton::OnPaint();
	}
}



void CButtonNC::OnSize(UINT nType, int cx, int cy)
{
	CBitmapButton::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here
}

void CButtonNC::SetPNG(LPSTREAM BG, LPSTREAM Hover, LPSTREAM Click)
{
	if(BG != 0) m_bg = BG;
	if(Hover != 0) m_img_Hover = Hover;
	if(Click != 0) m_img_Click = Click;
}

void CButtonNC::OnMove(int x, int y)
{
	CBitmapButton::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
