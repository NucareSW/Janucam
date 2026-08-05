// ButtonPNG.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ButtonPNG.h"

#include <GdiPlus.h>
#pragma comment (lib,"gdiplus")
using namespace Gdiplus;

Bitmap* PngFromResource(IN HINSTANCE hInst, IN const LPTSTR pName, IN const LPTSTR pType );

// CButtonPNG

IMPLEMENT_DYNAMIC(CButtonPNG, CButton)

CButtonPNG::CButtonPNG()
{
	Up=FALSE;
	m_bMouseHover           = FALSE;   
	pStream_Hover=NULL;
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

}

CButtonPNG::~CButtonPNG()
{
	Gdiplus::GdiplusShutdown(m_gdiplusToken);
}


BEGIN_MESSAGE_MAP(CButtonPNG, CButton)
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_MOUSEHOVER()
	//ON_WM_CREATE()
	ON_CONTROL_REFLECT(BN_CLICKED, &CButtonPNG::OnBnClicked)
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()



// CButtonPNG message handlers

BOOL CButtonPNG::Create(int BgResourceID, LPCTSTR lpszWindowName, DWORD dwStyle, CRect rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
	// TODO: Add your specialized code here and/or call the base class

	HRSRC hResource = FindResource(AfxGetApp()->m_hInstance, MAKEINTRESOURCE(BgResourceID), TEXT("PNG"));
	if(!hResource) return 1;      

	DWORD imageSize = SizeofResource(AfxGetApp()->m_hInstance, hResource);    
	HGLOBAL hGlobal = LoadResource(AfxGetApp()->m_hInstance, hResource);    
	LPVOID pData = LockResource(hGlobal);    

	HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, imageSize);
	LPVOID pBuffer = GlobalLock(hBuffer);

	CopyMemory(pBuffer,pData,imageSize);    
	GlobalUnlock(hBuffer);   


	HRESULT hr = CreateStreamOnHGlobal(hBuffer, TRUE, &pStream);

	Image BgSize(pStream);

	m_MainRect = rect;
	//CRect(x,y,x+(BgSize.GetWidth()*0.85),y+(BgSize.GetHeight())*0.85)

	return CWnd::Create(NULL, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

BOOL CButtonPNG::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Image imagePNG(pStream);
	Image HoverimagePNG(pStream_Hover);

	Graphics G(pDC->GetSafeHdc());
	G.SetInterpolationMode(InterpolationModeHighQuality ); 
	if(Up == false){
	G.DrawImage(&imagePNG,0,0,m_MainRect.Width(),m_MainRect.Height());
	}
	else{
		G.DrawImage(&HoverimagePNG,0,0,m_MainRect.Width(),m_MainRect.Height());
	}
	return true;
}

void CButtonPNG::SetHoverImage(int Png_Resource_ID)
{
	HRSRC hResource = FindResource(AfxGetApp()->m_hInstance, MAKEINTRESOURCE(Png_Resource_ID), TEXT("PNG"));
	if(!hResource) return;      

	DWORD imageSize = SizeofResource(AfxGetApp()->m_hInstance, hResource);    
	HGLOBAL hGlobal = LoadResource(AfxGetApp()->m_hInstance, hResource);    
	LPVOID pData = LockResource(hGlobal);    

	HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, imageSize);
	LPVOID pBuffer = GlobalLock(hBuffer);

	CopyMemory(pBuffer,pData,imageSize);    
	GlobalUnlock(hBuffer);   

	
	HRESULT hr = CreateStreamOnHGlobal(hBuffer, TRUE, &pStream_Hover);
	
	 //Image BgSize(pStream);

}

void CButtonPNG::OnMouseHover(UINT nFlags, CPoint point)
{

	// TODO: Add your message handler code here and/or call default
	if(Up==false)

	{ 

		//if(!(Caption==""))
		//{
			Up=true;
			RedrawWindow(false);
		//}



	}
	CBitmapButton::OnMouseHover(nFlags, point);
}


void CButtonPNG::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	TRACKMOUSEEVENT trackMouseEvent;

	trackMouseEvent.cbSize = sizeof( trackMouseEvent );

	trackMouseEvent.dwFlags = TME_HOVER | TME_LEAVE;
	trackMouseEvent.hwndTrack = GetSafeHwnd();

	trackMouseEvent.dwHoverTime = 0x00000001;
	_TrackMouseEvent( &trackMouseEvent );


	//CStatic::OnMouseMove(nFlags, point);


	CBitmapButton::OnMouseMove(nFlags, point);
}



void CButtonPNG::OnMouseLeave()
{

	if(Up==true)
	{
		//if(!(Caption==""))
		//{
			Up=false;
			RedrawWindow(false);
		//}	  

	}

	CBitmapButton::OnMouseLeave();

}


int CButtonPNG::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CBitmapButton::OnCreate(lpCreateStruct) == -1)
		return -1;

	m_stTrackMouse.cbSize       = sizeof(TRACKMOUSEEVENT);   
	m_stTrackMouse.dwFlags      = TME_LEAVE;   
	m_stTrackMouse.dwHoverTime  = HOVER_DEFAULT;   
	m_stTrackMouse.hwndTrack    = GetSafeHwnd();  

	return 0;
}

void CButtonPNG::OnBnClicked()
{
   // TODO: Add your control notification handler code here

	this->GetParent()->SendMessage(this->GetDlgCtrlID(),this->GetDlgCtrlID(),123);
}

void CButtonPNG::OnLButtonUp(UINT nFlags, CPoint point)
{
	//int asd = this->GetDlgCtrlID();

	// TODO: Add your message handler code here and/or call default
	this->GetParent()->SendMessage(this->GetDlgCtrlID(),this->GetDlgCtrlID(),123);
	CBitmapButton::OnLButtonUp(nFlags, point);
}
