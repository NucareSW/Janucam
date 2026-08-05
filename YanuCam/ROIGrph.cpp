// ROIGrph.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ROIGrph.h"

// CROIGrph

IMPLEMENT_DYNAMIC(CROIGrph, CWnd)

CROIGrph::CROIGrph()
{
	crBG = RGB(0,0,0);
	m_hMemDC=NULL;
	m_hMemBitmap=NULL;
	szFormat = "%d";	
	Totaltime=0;


	crDot3=RGB(255,0,0);
	crDot4=RGB(0,255,0);


	dblYMax=100;
	dblYMin=0;

	nMaxCnt=0;

	Count_ROI=0;

	
/*
	for (int i=0;i<16;i++)
	{
		for (int j=0;j<4096;j++)
		{
			RectROI_Cnt[i][j]=0;
			RectROI_Pixel[i][j]=0;

			CirROI_Cnt[i][j]=0;
			CirROI_Pixel[i][j]=0;	

			PolyROI_Cnt[i][j]=0;
			PolyROI_Pixel[i][j]=0;	

		}
		RectROI_chck[i]=0;
		CirROI_chck[i]=0;
		PolyROI_chck[i]=0;


		Rect_Color[i]=0;
		Cir_Color[i]=0;
		Poly_Color[i]=0;	
	}

	*/
	nFrame=0;
	TimeFrame=0;
// 	RectROI_Select=0;
// 	CirROI_Select=0;	
// 	PolyROI_Select=0;

	 TotalCnt_roi=0;
	 Totalpixel_roi=0;
	 Max_roi=0;
	 Min_roi=0;
	 Avg_roi=0;
	 Var_roi=0;
	 Std_roi=0;
	 Median_roi=0;
	 Size_roi=0;

	RectROI_Select=FALSE;
	CirROI_Select=FALSE;
	PolyROI_Select=FALSE;

	

}

CROIGrph::~CROIGrph()
{
	if(TotalCnt_roi) delete [] TotalCnt_roi;
	if(Totalpixel_roi) delete [] Totalpixel_roi;
	if(Max_roi) delete [] Max_roi;
	if(Min_roi) delete [] Min_roi;
	if(Avg_roi) delete [] Avg_roi;
	if(Var_roi) delete [] Var_roi;
	if(Std_roi) delete [] Std_roi;
	if(Median_roi) delete [] Median_roi;
	if(Size_roi) delete [] Size_roi;
}


BEGIN_MESSAGE_MAP(CROIGrph, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CROIGrph message handlers
void CROIGrph::OnPaint()
{
	//CreateMemResouce();
	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	pDC=GetDC();
	hDC=dc.m_hDC;
	GetClientRect(rcWindow);
	DrawGraph(m_hMemDC);
	BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
	ReleaseDC(pDC);	
}


void CROIGrph::DrawGraph(HDC hDC)
{
	DrawBG(hDC);
	DataRect();
	DataAxis();
	DrawAxisX(hDC);
	DrawAxisY(hDC);

	if (RectROI_Select==TRUE||CirROI_Select==TRUE||PolyROI_Select==TRUE)
	{
		DrawData(hDC);
	}
	
}

void CROIGrph::DataAxis(void)
{
	CAnaROI *pDlg=(CAnaROI*)GetParent();  

	nXDataSize=4096;
	m_RangeStart=0;
	dblXIntv=double(rcData.Width())/double(nXDataSize);	

	dblYDataSize = dblYMax - dblYMin;

	dblYCenter = (dblYMax + dblYMin) / 2;

	dblYPixelSize = rcData.Height() / dblYDataSize;


}

void CROIGrph::DataRect(void)
{

	rcData.left=rcWindow.left+60;//+60;
	rcData.top=rcWindow.top+30;//+30;
	rcData.bottom=rcWindow.bottom-50;//+50;
	rcData.right=rcWindow.right-30;//+30;
}

void CROIGrph::DrawBG(HDC hDC)
{
	HBRUSH hBrush = CreateSolidBrush(crBG);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	FillRect(hDC, rcWindow, hBrush);  

	DeleteObject(hOldBrush);
	DeleteObject(hBrush);

}

void CROIGrph::DrawAxisX(HDC hDC)
{
	
	SetBkMode(hDC, TRANSPARENT);

	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 13;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	HPEN hAxisLine; 
	HPEN hOldPen; 

	hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
	SetTextColor(hDC,RGB(255,255,255));	

	CAnaROI *pDlg=(CAnaROI*)GetParent();    

	int nAxisRight = rcData.left;

	CString szText;

	double ScaleInterv=0.03125;
	if (rcData.Width()<1000) ScaleInterv=0.0625;
	if (rcData.Width()<500) ScaleInterv=0.0965;
	if (rcData.Width()<300) ScaleInterv=0.25;	

	for(int i=0; i<(int)(nXDataSize*1.0+1); i+=(int)(ScaleInterv*nXDataSize))  
	{

		MoveToEx(hDC, (int)(rcData.left + dblXIntv*i), rcData.bottom, NULL);
		LineTo(hDC, int(rcData.left + dblXIntv*i), rcData.bottom+5);
		int m=(m_RangeStart+i);

		double m1;

		if(Totaltime==0)
		{
			m1=double(4096)/double(500);
		}
		else
		{
			int time1=Totaltime/10;
			time1=time1*10+10;
			if (time1<Totaltime)
			{
				time1=Totaltime+10;
			}
			m1=double(4096)/double(time1);
		}

		
		szText.Format(_T("%d"),int(double(m)/double(m1)));

		SIZE size;
		GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
		TextOut(hDC, int(rcData.left + dblXIntv*i -size.cx/2), rcData.bottom +5, szText, szText.GetLength());
		nAxisRight = (int)(rcData.left + dblXIntv*i + size.cx);
	}

	CString XAxisName;


	SIZE sizeText;

	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());
	CString a;
	
	XAxisName.Format("time(second)",a);	

	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);



}
void CROIGrph::DrawAxisY(HDC hDC)
{
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 13;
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
	CString nameunit="Counts";

	if(dblYMax > 100000)
	{
		ConversionFactor=1000; 
		Pref='K';
		nameunit="KCounts";
	}					
	if(dblYMax > 100000000)
	{
		ConversionFactor=1000000;
		Pref='M';
		nameunit="MCounts";
	}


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
	LineTo(hDC, rcData.right, rcData.CenterPoint().y);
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

	szAxisYNM.Format(nameunit);

	TextOut(hDC, rcData.left-50, rcData.top-20,szAxisYNM, szAxisYNM.GetLength());

	double sumcnt=0;
	double sumpixel=0;

	/*
	//Draw total count
	if (RectROI_Select>0)
	{
		//SetTextColor(hDC,RGB(0,255,0));	
		int cnt=0;

		if (RectROI_chck[RectROI_Select-1]>0)
		{
			while(RectROI_Cnt[RectROI_Select-1][cnt]>0)
			{
				sumcnt=sumcnt+RectROI_Cnt[RectROI_Select-1][cnt];
				sumpixel=sumpixel+RectROI_Pixel[RectROI_Select-1][cnt];
				cnt=cnt+1;
			}
		}

		if(cnt>0)
		{
			sumcnt=sumcnt/(double(cnt));

			sumpixel=sumpixel/(double(cnt));
		}		

	}

	//Draw total count
	if (CirROI_Select>0)
	{
		//SetTextColor(hDC,RGB(0,255,0));	
		int cnt=0;

		if (CirROI_chck[CirROI_Select-1]>0)
		{
			while(CirROI_Cnt[CirROI_Select-1][cnt]>0)
			{
				sumcnt=sumcnt+CirROI_Cnt[CirROI_Select-1][cnt];
				sumpixel=sumpixel+CirROI_Pixel[CirROI_Select-1][cnt];
				cnt=cnt+1;
			}
		}

		if(cnt>0)
		{
			sumcnt=sumcnt/(double(cnt));

			sumpixel=sumpixel/(double(cnt));
		}		

	}

	//Draw Poly count
	if (PolyROI_Select>0)
	{	
		//SetTextColor(hDC,RGB(0,255,0));	

		int cnt=0;

		if (PolyROI_chck[PolyROI_Select-1]>0)
		{
			while(PolyROI_Cnt[PolyROI_Select-1][cnt]>0)
			{
				sumcnt=sumcnt+PolyROI_Cnt[PolyROI_Select-1][cnt];
				sumpixel=sumpixel+PolyROI_Pixel[PolyROI_Select-1][cnt];
				cnt=cnt+1;
			}
		}

		if(cnt>0)
		{
			sumcnt=sumcnt/(double(cnt));

			sumpixel=sumpixel/(double(cnt));
		}		

	}
*/




	//szText.Format(_T("%d"),int(sumcnt));
	szText="Total Counts Graph ";
	CString str1;
	//str1.Format(_T("%d"),int(sumpixel));
	//szText=szText+ "  Avg. Pixels: " + str1;	

	TextOut(hDC, rcData.left+rcData.Width()/4, rcData.top-20,szText, szText.GetLength());

	//SelectObject(hDC, hOldPen);.
	DeleteObject(hOldPen);
	DeleteObject(hOldFont);
	DeleteObject(hAxisLine);
	DeleteObject(hFont);

}
void CROIGrph::DrawData(HDC hDC)
{
	//alway draw maxcnt
	CPoint ROI_pt_Next;

	ROI_pt_Next.x=0;
	ROI_pt_Next.y=0;

	CPoint ROI_pt_Pre;

	ROI_pt_Pre.x=0;
	ROI_pt_Pre.y=0;

	int time1=Totaltime/10;
	time1=time1*10+10;
	if (time1<Totaltime)
	{
		time1=Totaltime+10;
	}


	for (int i=0;i<nFrame;i++)
	{
		int cnt=i;		


		int index=(cnt+1)*TimeFrame*double(4095)/double(time1);

		if(index<0||index>4096) continue;

		double totalcnt=TotalCnt_roi[cnt];

		double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());

		totalcnt_pixel=int(totalcnt_pixel);
		CPoint ROI_pt;
		ROI_pt.x=rcData.left + dblXIntv*index;
		ROI_pt.y=totalcnt_pixel;


		COLORREF crdot=crDot3;

		if(RectROI_Select==TRUE)		crdot=RGB(255,0,0);		
		if(CirROI_Select==TRUE) crdot=RGB(138,43,226);
		if(PolyROI_Select==TRUE) crdot=RGB(100,149,237);

		//crdot=Rect_Color[i];

		HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
		HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
		//	SetROP2(hDC,R2_NOTXORPEN);

		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y-2);	

		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-1,ROI_pt.y-1);	

		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-0,ROI_pt.y-0);		

		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+1,ROI_pt.y+1);	

		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+2,ROI_pt.y+2);	


		DrawLine(hDC, ROI_pt.x-2,ROI_pt.x-2,ROI_pt.y-2,ROI_pt.y+2);	

		DrawLine(hDC, ROI_pt.x-1,ROI_pt.x-1,ROI_pt.y-2,ROI_pt.y+2);	

		DrawLine(hDC, ROI_pt.x,ROI_pt.x,ROI_pt.y-2,ROI_pt.y+2);	

		DrawLine(hDC, ROI_pt.x+1,ROI_pt.x+1,ROI_pt.y-2,ROI_pt.y+2);	

		DrawLine(hDC, ROI_pt.x+2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y+2);	

		ROI_pt_Next=ROI_pt;

		if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
		{
			DrawLine(hDC, ROI_pt_Pre.x,ROI_pt_Next.x, ROI_pt_Pre.y,ROI_pt_Next.y);	
		}

		ROI_pt_Pre=ROI_pt;

		SelectObject(hDC,hOldPen);
		DeleteObject(hDotPen);
	}



	if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
	{
		CString szText;
		//szText.Format("%d",i+1);		
		if(RectROI_Select==TRUE)	szText="Rect. ROI:"+szText;		
		if(CirROI_Select==TRUE)	szText="Cir. ROI:"+szText;		
		if(PolyROI_Select==TRUE)	szText="Poly. ROI:"+szText;		

		TextOut(hDC,ROI_pt_Next.x-szText.GetLength()*3,ROI_pt_Next.y-20,szText, szText.GetLength());
	}

	

	/*

	//draw rect
	for (int i=0;i<16;i++)
	{
		CPoint ROI_pt_Next;

		ROI_pt_Next.x=0;
		ROI_pt_Next.y=0;

		CPoint ROI_pt_Pre;

		ROI_pt_Pre.x=0;
		ROI_pt_Pre.y=0;

		if (RectROI_chck[i]>0)
		{
			int cnt=0;

			int time1=Totaltime/10;
			time1=time1*10+10;
			if (time1<Totaltime)
			{
				time1=Totaltime+10;
			}

			//draw point

			while(RectROI_Cnt[i][cnt]>0)
			{
				
				int index=(cnt+1)*TimeFrame*double(4095)/double(time1);

				if(index<0||index>4096) continue;

				double totalcnt=RectROI_Cnt[i][cnt];

				double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());

				totalcnt_pixel=int(totalcnt_pixel);
				CPoint ROI_pt;
				ROI_pt.x=rcData.left + dblXIntv*index;
				ROI_pt.y=totalcnt_pixel;
				
				COLORREF crdot=crDot3;
				
// 				if(i==RectROI_Select-1)
// 				{	
// 					crdot=crDot4;
// 
// 				}

				crdot=Rect_Color[i];

				HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
				HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
			//	SetROP2(hDC,R2_NOTXORPEN);

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y-2);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-1,ROI_pt.y-1);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-0,ROI_pt.y-0);		

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+1,ROI_pt.y+1);	
				
				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+2,ROI_pt.y+2);	


				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x-2,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x-1,ROI_pt.x-1,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x,ROI_pt.x,ROI_pt.y-2,ROI_pt.y+2);	
	
				DrawLine(hDC, ROI_pt.x+1,ROI_pt.x+1,ROI_pt.y-2,ROI_pt.y+2);	
	
				DrawLine(hDC, ROI_pt.x+2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y+2);	

				ROI_pt_Next=ROI_pt;

				if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
				{
					DrawLine(hDC, ROI_pt_Pre.x,ROI_pt_Next.x, ROI_pt_Pre.y,ROI_pt_Next.y);	
				}
				
				ROI_pt_Pre=ROI_pt;

				SelectObject(hDC,hOldPen);
				DeleteObject(hDotPen);
								
				cnt=cnt+1;		

			}

			if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
			{
// 				if(RectROI_Select>0)
// 				{
// 					SetTextColor(hDC,RGB(0,255,0));	
// 				}
// 				else SetTextColor(hDC,RGB(255,255,255));	

				CString szText;
				szText.Format("%d",i+1);		
				szText="Rect. ROI:"+szText;			
				TextOut(hDC,ROI_pt_Next.x-szText.GetLength()*3,ROI_pt_Next.y-20,szText, szText.GetLength());
			}


		}
	}

	//draw circle
	for (int i=0;i<16;i++)
	{
		CPoint ROI_pt_Next;

		ROI_pt_Next.x=0;
		ROI_pt_Next.y=0;

		CPoint ROI_pt_Pre;

		ROI_pt_Pre.x=0;
		ROI_pt_Pre.y=0;

		if (CirROI_chck[i]>0)
		{
			int cnt=0;

			int time1=Totaltime/10;
			time1=time1*10+10;
			if (time1<Totaltime)
			{
				time1=Totaltime+10;
			}

			//draw point

			while(CirROI_Cnt[i][cnt]>0)
			{

				int index=(cnt+1)*TimeFrame*double(4095)/double(time1);

				if(index<0||index>4096) continue;

				double totalcnt=CirROI_Cnt[i][cnt];

				double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());

				totalcnt_pixel=int(totalcnt_pixel);
				CPoint ROI_pt;
				ROI_pt.x=rcData.left + dblXIntv*index;
				ROI_pt.y=totalcnt_pixel;

				COLORREF crdot=crDot3;
				if(i==CirROI_Select-1)
				{	
					crdot=crDot4;

				}

				crdot=Cir_Color[i];

				HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
				HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y-2);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-1,ROI_pt.y-1);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-0,ROI_pt.y-0);		

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+1,ROI_pt.y+1);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+2,ROI_pt.y+2);	


				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x-2,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x-1,ROI_pt.x-1,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x,ROI_pt.x,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x+1,ROI_pt.x+1,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x+2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y+2);	

				ROI_pt_Next=ROI_pt;

				if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
				{
					DrawLine(hDC, ROI_pt_Pre.x,ROI_pt_Next.x, ROI_pt_Pre.y,ROI_pt_Next.y);	
				}

				ROI_pt_Pre=ROI_pt;

				SelectObject(hDC,hOldPen);
				DeleteObject(hDotPen);

				cnt=cnt+1;		

			}

			if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
			{
// 				if(CirROI_Select>0)
// 				{
// 					SetTextColor(hDC,RGB(0,255,0));	
// 				}	
				//else SetTextColor(hDC,RGB(0,255,0));	
				CString szText;
				szText.Format("%d",i+1);		
				szText="Cir. ROI:"+szText;			
				TextOut(hDC,ROI_pt_Next.x-szText.GetLength()*3,ROI_pt_Next.y-20,szText, szText.GetLength());
			}


		}
	}


	//draw poly
	for (int i=0;i<16;i++)
	{
		CPoint ROI_pt_Next;

		ROI_pt_Next.x=0;
		ROI_pt_Next.y=0;

		CPoint ROI_pt_Pre;

		ROI_pt_Pre.x=0;
		ROI_pt_Pre.y=0;

		if (PolyROI_chck[i]>0)
		{
			int cnt=0;

			int time1=Totaltime/10;
			time1=time1*10+10;
			if (time1<Totaltime)
			{
				time1=Totaltime+10;
			}

			//draw point

			while(PolyROI_Cnt[i][cnt]>0)
			{

				int index=(cnt+1)*TimeFrame*double(4095)/double(time1);

				if(index<0||index>4096) continue;

				double totalcnt=PolyROI_Cnt[i][cnt];

				double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());

				totalcnt_pixel=int(totalcnt_pixel);
				CPoint ROI_pt;
				ROI_pt.x=rcData.left + dblXIntv*index;
				ROI_pt.y=totalcnt_pixel;

				COLORREF crdot=crDot3;
				if(i==PolyROI_Select-1)
				{	
					crdot=crDot4;

				}


				crdot=Poly_Color[i];

				HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
				HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y-2);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-1,ROI_pt.y-1);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y-0,ROI_pt.y-0);		

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+1,ROI_pt.y+1);	

				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x+2,ROI_pt.y+2,ROI_pt.y+2);	


				DrawLine(hDC, ROI_pt.x-2,ROI_pt.x-2,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x-1,ROI_pt.x-1,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x,ROI_pt.x,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x+1,ROI_pt.x+1,ROI_pt.y-2,ROI_pt.y+2);	

				DrawLine(hDC, ROI_pt.x+2,ROI_pt.x+2,ROI_pt.y-2,ROI_pt.y+2);	

				ROI_pt_Next=ROI_pt;

				if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
				{
					DrawLine(hDC, ROI_pt_Pre.x,ROI_pt_Next.x, ROI_pt_Pre.y,ROI_pt_Next.y);	
				}

				ROI_pt_Pre=ROI_pt;

				SelectObject(hDC,hOldPen);
				DeleteObject(hDotPen);

				cnt=cnt+1;		

			}

			if(ROI_pt_Next.x>0&&ROI_pt_Pre.x>0)
			{
// 				if(PolyROI_Select>0)
// 				{
// 					SetTextColor(hDC,RGB(0,255,0));	
// 				}	
// 					else SetTextColor(hDC,RGB(0,255,0));	

				CString szText;
				szText.Format("%d",i+1);		
				szText="Poly. ROI:"+szText;			
				TextOut(hDC,ROI_pt_Next.x-szText.GetLength()*3,ROI_pt_Next.y-20,szText, szText.GetLength());
			}


		}
	}

	*/

}

void CROIGrph::DrawLine(HDC hDC, double x,double x2, int y, int y2)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x2, y2);
}
void CROIGrph::DrawLine(HDC hDC, int x, int y)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x, rcData.bottom-1);
}



void CROIGrph::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();

	// TODO: Add your message handler code here
}

void CROIGrph::CreateMemResouce(void)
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

void CROIGrph::ClearAll()
{
 	crBG = RGB(0,0,0);
 	//m_hMemDC=NULL;
 	//m_hMemBitmap=NULL;
 	szFormat = "%d";	
 	
 	
 	Totaltime=0;
 
 
 	crDot3=RGB(255,0,0);
 	crDot4=RGB(0,255,0);
 
 
 	dblYMax=100;
 	dblYMin=0;
 
 	nMaxCnt=0;
 
 	Count_ROI=0;
 
 
	RectROI_Select=FALSE;
	CirROI_Select=FALSE;
	PolyROI_Select=FALSE;

/*
	for (int i=0;i<16;i++)
	{
		for (int j=0;j<4096;j++)
		{
			RectROI_Cnt[i][j]=0;
			RectROI_Pixel[i][j]=0;

			CirROI_Cnt[i][j]=0;
			CirROI_Pixel[i][j]=0;	

			PolyROI_Cnt[i][j]=0;
			PolyROI_Pixel[i][j]=0;	

		}
		RectROI_chck[i]=0;
		CirROI_chck[i]=0;
		PolyROI_chck[i]=0;

		Rect_Color[i]=0;
		Cir_Color[i]=0;	
		Poly_Color[i]=0;	
		

	}

	*/

	nFrame=0;
	TimeFrame=0;
// 	RectROI_Select=0;
// 	CirROI_Select=0;	
// 	PolyROI_Select=0;

 	
}