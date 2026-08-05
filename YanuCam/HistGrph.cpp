// HistGrph.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "HistGrph.h"


// CHistGrph

IMPLEMENT_DYNAMIC(CHistGrph, CWnd)

CHistGrph::CHistGrph()
{
	crBG = RGB(0,0,0);
	m_hMemDC=NULL;
	m_hMemBitmap=NULL;
	szFormat = "%d";	
	Totaltime=0;


	crDot3=RGB(255,0,0);

	dblYMax=255;
	dblYMin=0;
}

CHistGrph::~CHistGrph()
{
}


BEGIN_MESSAGE_MAP(CHistGrph, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CHistGrph message handlers
void CHistGrph::OnPaint()
{
	//CreateMemResouce();
	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	pDC=GetDC();
	hDC=dc.m_hDC;
	GetClientRect(rcWindow);
	DrawGraph(m_hMemDC);
	BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
	ReleaseDC(pDC);	
}


void CHistGrph::DrawGraph(HDC hDC)
{
	
		DrawBG(hDC);
		DataRect();
		DataAxis();
		DrawAxisX(hDC);
		DrawAxisY(hDC);
		DrawData(hDC);

		//tan_anpha=float(rcData.bottom-rcData.top)/float(rcData.right-rcData.left);
	
// 		HPEN hDotPen = CreatePen(PS_SOLID, 1, RGB(255,255,0));	
// 		HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
// 
// 		DrawLine(hDC, min_pt.x,max_pt.x,min_pt.y,max_pt.y);	
// 		SelectObject(hDC,hOldPen);
// 		DeleteObject(hDotPen);
			

}


void CHistGrph::DataAxis(void)
{
//	CAnaROI *pDlg=(CAnaROI*)GetParent();    

	//Totaltime=pDlg->timeFrm*pDlg->nFrame;
	Totaltime=50*10;
	
	//nXDataSize=Totaltime;
	nXDataSize=4096;
	m_RangeStart=0;
	dblXIntv=double(rcData.Width())/double(nXDataSize);

// 
// 	dblYMax=300.000;
// 
// 	dblYDataSize = 300.00;
// 
// 	dblYCenter = 150.00;
// 
// 	dblYPixelSize = rcData.Height() / dblYDataSize;
// 
// 	dblYMin=0;


	dblYMax=(double)m_hist.nYMax*m_hist.m_vScale;

	dblYDataSize = dblYMax - dblYMin;

	dblYCenter = (dblYMax + dblYMin) / 2;

	dblYPixelSize = rcData.Height() / dblYDataSize;


}

void CHistGrph::DataRect(void)
{

	rcData.left=rcWindow.left+45;//+60;
	rcData.top=rcWindow.top+20;//+30;
	rcData.bottom=rcWindow.bottom-30;//+50;
	rcData.right=rcWindow.right-15;//+30;
}

void CHistGrph::DrawBG(HDC hDC)
{
	HBRUSH hBrush = CreateSolidBrush(crBG);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	FillRect(hDC, rcWindow, hBrush);  

	DeleteObject(hOldBrush);
	DeleteObject(hBrush);

}

void CHistGrph::DrawAxisX(HDC hDC)
{
	SetBkMode(hDC, TRANSPARENT);

	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 12;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	HPEN hAxisLine; 
	HPEN hOldPen; 

	hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
	SetTextColor(hDC,RGB(255,255,255));	

	CAnaROI *pDlg=(CAnaROI*)GetParent();    

	Totaltime=pDlg->timeFrm*pDlg->nFrame;

	int nAxisRight = rcData.left;

	CString szText;

	double ScaleInterv=0.03125;
	if (rcData.Width()<1000) ScaleInterv=0.0625;
	//if (rcData.Width()<500) ScaleInterv=0.125;
	if (rcData.Width()<500) ScaleInterv=0.0965;
	if (rcData.Width()<300) ScaleInterv=0.25;
	

	for(int i=0; i<(int)(nXDataSize*1.0+1); i+=(int)(ScaleInterv*nXDataSize))  
	{

		MoveToEx(hDC, (int)(rcData.left + dblXIntv*i), rcData.bottom, NULL);
		LineTo(hDC, int(rcData.left + dblXIntv*i), rcData.bottom+5);
		int m=(m_RangeStart+i);		
		
		double ratio1=double(4096)/double(m_hist.MaxValue);


		szText.Format(_T("%d"),int(double(m)/double(ratio1)));

		SIZE size;
		GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
		TextOut(hDC, int(rcData.left + dblXIntv*i -size.cx/2), rcData.bottom +5, szText, szText.GetLength());
		nAxisRight = (int)(rcData.left + dblXIntv*i + size.cx);
	}

	CString XAxisName;


	SIZE sizeText;

	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());
	//CString a;
	
	//XAxisName.Format("time(second)",a);	


	//GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	//TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);



}
void CHistGrph::DrawAxisY(HDC hDC)
{
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 12;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);//2011.1/6

	HPEN hAxisLine;
	HPEN hOldPen;

	hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
	SetTextColor(hDC,RGB(255,255,255));	
	
	CString szText;
	SIZE size;
	
	
	char Pref=0;
	int ConversionFactor=1;
	//if(dblYMax > 100000) {ConversionFactor=1000; Pref='K';}					// count가 많아질 경우 SI Prefix사용
	//if(dblYMax > 100000000) {ConversionFactor=1000000; Pref='M';}
	MoveToEx(hDC,rcData.left-4,rcData.bottom,NULL);
	LineTo(hDC,rcData.left-4,rcData.top);
	MoveToEx(hDC, rcData.left - 4, rcData.top, NULL);
	LineTo(hDC, rcData.right, rcData.top);
	MoveToEx(hDC,rcData.right,rcData.bottom,NULL);
	LineTo(hDC,rcData.right,rcData.top);

	szText.Format(szFormat, (int)(dblYMax/ConversionFactor),Pref);
	GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
	TextOut(hDC, rcData.left - 6 - size.cx, rcData.top - size.cy/2, szText, szText.GetLength());

	MoveToEx(hDC, rcData.left - 4, rcData.CenterPoint().y, NULL);
	LineTo(hDC, rcData.left - 4+5, rcData.CenterPoint().y);
	szText.Format(szFormat,  (int)(dblYCenter/ConversionFactor),Pref);
	GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
	int m=szText.GetLength();
	TextOut(hDC, rcData.left - 6 - size.cx, rcData.CenterPoint().y - size.cy/2, szText, szText.GetLength());

	MoveToEx(hDC, rcData.left - 4, rcData.bottom, NULL);
	LineTo(hDC, rcData.right, rcData.bottom);
	szText.Format(szFormat,  (int)(dblYMin/ConversionFactor),Pref);
	GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
	TextOut(hDC, rcData.left - 6 - size.cx, rcData.bottom - size.cy/2, szText, szText.GetLength());


	//25%, 75%
	if(rcData.Height() > 200)

	{
		MoveToEx(hDC, rcData.left - 4, (rcData.CenterPoint().y+rcData.top)/2, NULL);
		LineTo(hDC, rcData.right, (rcData.CenterPoint().y+rcData.top)/2);
		szText.Format(szFormat,  (int)((dblYMax+dblYCenter)/2/ConversionFactor),Pref);
		GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
		TextOut(hDC, rcData.left - 6 - size.cx, (rcData.top+rcData.CenterPoint().y)/2 - size.cy/2, szText, szText.GetLength());

		MoveToEx(hDC, rcData.left - 4, (rcData.CenterPoint().y+rcData.bottom)/2, NULL);
		LineTo(hDC, rcData.right, (rcData.CenterPoint().y+rcData.bottom)/2);
		szText.Format(szFormat,  (int)((dblYMin+dblYCenter)/2/ConversionFactor),Pref);
		GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
		TextOut(hDC, rcData.left - 6 - size.cx, (rcData.bottom+rcData.CenterPoint().y)/2 - size.cy/2, szText, szText.GetLength());
	}

	szAxisYNM.Format("Histogram");

	lf.lfHeight = 14;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);//2011.1/6


	TextOut(hDC, rcData.Width()/2-szAxisYNM.GetLength()/2, rcData.top-20,szAxisYNM, szAxisYNM.GetLength());

	//SelectObject(hDC, hOldPen);.
	DeleteObject(hOldPen);
	DeleteObject(hOldFont);
	DeleteObject(hAxisLine);
	DeleteObject(hFont);

}
void CHistGrph::DrawData(HDC hDC)
{

 	double x, y;
 
 	CString szText;
 	for (unsigned int i2=1; i2<(unsigned int)(4096); i2++)				
 	{
 		x = (int)(rcData.left +  dblXIntv * i2);		
 
 		y = (double)(rcData.bottom - (m_hist.m_ChCnt[i2] * dblYPixelSize)); 		
 
 		if(m_hist.m_ChCnt[i2+m_RangeStart]!=0) 	
 		{
 			
 				HPEN hDotPen = CreatePen(PS_SOLID, 1, crDot3);
 				HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
 				DrawLine(hDC, x,y);	
 				SelectObject(hDC,hOldPen);
 				DeleteObject(hDotPen);			
 
 		}
 
 	}

	

}



void CHistGrph::DrawLine(HDC hDC, double x,double x2, int y, int y2)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x2, y2);
}
void CHistGrph::DrawLine(HDC hDC, int x, int y)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x, rcData.bottom-1);
}



void CHistGrph::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();

	// TODO: Add your message handler code here
}

void CHistGrph::CreateMemResouce(void)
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
