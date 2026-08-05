// ColorBar.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ColorBar.h"


// CColorBar

IMPLEMENT_DYNAMIC(CColorBar, CWnd)

CColorBar::CColorBar()
{
	m_hMemDC=NULL;
	ClrMode="NULL";

}

CColorBar::~CColorBar()
{
}


BEGIN_MESSAGE_MAP(CColorBar, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CColorBar message handlers
void CColorBar::OnPaint()
{

// 	CreateMemResouce();
// 	CBufferDC dc(this); // device context for painting
// 	// TODO: Add your message handler code here
// 
// 	// Do not call CWnd::OnPaint() for painting messages
// 	pDC=GetDC();
// 	hDC=dc.m_hDC;
// 	GetClientRect(rcWindow);	
// 	BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
// 	ReleaseDC(pDC);	


 	CreateMemResouce();
 	CBufferDC dc(this); // device context for painting 
 	pDC=GetDC(); 	
	hDC=dc.m_hDC;
 	GetClientRect(rcWindow);	

	
	//Insert image
	CBitmap bmp;
	int wi,hi;
	BITMAP bi;
	HBITMAP hbitmap;
	HDC hdcTemp;

	if(ClrMode=="NULL")//no imgae
	{
		BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
	}

	else
	{
		if(ClrMode=="GRAY")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("graybar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="HOT")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("hotbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="COOL")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("coolbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		
		else if(ClrMode=="SPRING")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("springbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="SUMMER")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("summerbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="AUTUMN")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("autumnbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="WINTER")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("winterbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="BONE")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("bonebar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="COPPER")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("copperbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}
		else if(ClrMode=="PINK")
		{
			hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("pinkbar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		}






		hdcTemp = CreateCompatibleDC(hDC);
		SelectObject(hdcTemp,hbitmap);						

		bmp.Attach(hbitmap);		
		bmp.GetBitmap(&bi);	
		wi=bi.bmWidth;
		hi=bi.bmHeight;	
		bmp.DeleteObject();

		StretchBlt(hDC,rcWindow.left,rcWindow.top,rcWindow.Width(),rcWindow.Height(),hdcTemp,0,0,wi,hi,SRCCOPY);		

		DeleteDC(hdcTemp);
		DeleteObject(hbitmap);
		
	}
	
		

	
	ReleaseDC(pDC);	


}

void CColorBar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();

	//TODO: Add your message handler code here
}

void CColorBar::CreateMemResouce(void)
{
	CRect r;
	pDC = GetDC();

	GetClientRect(r);

	if(m_hMemDC == NULL)
	{	m_hMemDC = CreateCompatibleDC(pDC->m_hDC);
	}
	if(m_hMemBitmap != NULL)
	{	DeleteObject(m_hMemBitmap);
	}
	m_hMemBitmap = CreateCompatibleBitmap(pDC->m_hDC, r.Width(), r.Height());
	SelectObject(m_hMemDC, m_hMemBitmap);

	ReleaseDC(pDC);

}

/*void CAnaROI::PlayColorBar(float **Red,float **Green,float **Blue,int nCols,int nRows,CRect rect,int AngRota)*/
void CColorBar::PlayColorBar(CString str)
{

	CreateMemResouce();
	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here

	// Do not call CWnd::OnPaint() for painting messages
	pDC=GetDC();
	hDC=dc.m_hDC;

	CBitmap bmp;
	int wi,hi;
	BITMAP bi;	

	if (str=="NULL")
	{
		HBITMAP hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("graybar.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
		HDC hdcTemp = CreateCompatibleDC(hDC);
		SelectObject(hdcTemp,hbitmap);						

		bmp.Attach(hbitmap);		
		bmp.GetBitmap(&bi);	
		wi=bi.bmWidth;
		hi=bi.bmHeight;	
		bmp.DeleteObject();

		StretchBlt(hDC,rcWindow.left,rcWindow.top,rcWindow.Width(),rcWindow.Height(),hdcTemp,0,0,wi,hi,SRCCOPY);

		DeleteDC(hdcTemp);
		DeleteObject(hbitmap);
		
	}


	ReleaseDC(pDC);	

}