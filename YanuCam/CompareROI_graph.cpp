// ROIGrph.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "CompareROI_graph.h"

// CCompareROI_graph

IMPLEMENT_DYNAMIC(CCompareROI_graph, CWnd)

CCompareROI_graph::CCompareROI_graph()
{
	crBG = RGB(255,255,255);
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


	RectROI_Cnt=new int [16];
	RectROI_Pixel=new int [16];

	CirROI_Cnt=new int [16];
	CirROI_Pixel=new int [16];

	PolyROI_Cnt=new int [16];
	PolyROI_Pixel=new int [16];


	RectROI_chck=new int[16];

	CirROI_chck=new int [16];

	PolyROI_chck=new int[16];

	Rect_Color=new double[16];

	Cir_Color=new double [16];

	Poly_Color=new double[16];

	for (int i=0;i<16;i++)
	{
		RectROI_Cnt[i]=0;
		RectROI_Pixel[i]=0;

		CirROI_Cnt[i]=0;
		CirROI_Pixel[i]=0;	

		PolyROI_Cnt[i]=0;
		PolyROI_Pixel[i]=0;	

		
		RectROI_chck[i]=0;
		CirROI_chck[i]=0;
		PolyROI_chck[i]=0;


		Rect_Color[i]=0;
		Cir_Color[i]=0;
		Poly_Color[i]=0;


	}


	//graph2

	RectROI_Cnt2=new int [16];
	RectROI_Pixel2=new int [16];

	CirROI_Cnt2=new int [16];
	CirROI_Pixel2=new int [16];

	PolyROI_Cnt2=new int [16];
	PolyROI_Pixel2=new int [16];


	RectROI_chck2=new int[16];

	CirROI_chck2=new int [16];

	PolyROI_chck2=new int[16];

	Rect_Color2=new double[16];

	Cir_Color2=new double [16];

	Poly_Color2=new double[16];

	for (int i=0;i<16;i++)
	{
		RectROI_Cnt2[i]=0;
		RectROI_Pixel2[i]=0;

		CirROI_Cnt2[i]=0;
		CirROI_Pixel2[i]=0;	

		PolyROI_Cnt2[i]=0;
		PolyROI_Pixel2[i]=0;	


		RectROI_chck2[i]=0;
		CirROI_chck2[i]=0;
		PolyROI_chck2[i]=0;


		Rect_Color2[i]=0;
		Cir_Color2[i]=0;
		Poly_Color2[i]=0;


	}


	nFrame=0;
	TimeFrame=0;
	RectROI_Select=0;
	CirROI_Select=0;	
	PolyROI_Select=0;
	textclr=RGB(0,0,0);

	RectROI_Select2=0;
	CirROI_Select2=0;	
	PolyROI_Select2=0;


	Totaltime=41600;//total pixel

	ck1=0;
	//=1:when double click get data from graph 1
	//=2:when double click get data from graph 1
	Mode_Frm=0;
}

CCompareROI_graph::~CCompareROI_graph()
{
	delete [] RectROI_chck;
	delete [] CirROI_chck;
	delete [] PolyROI_chck;

	delete [] Rect_Color;
	delete [] Cir_Color;
	delete [] Poly_Color;

	delete []RectROI_Cnt;		
	delete []RectROI_Pixel;		
	delete []CirROI_Cnt;		
	delete []CirROI_Pixel;		
	delete []PolyROI_Cnt;		
	delete []PolyROI_Pixel;	


	delete [] RectROI_chck2;
	delete [] CirROI_chck2;
	delete [] PolyROI_chck2;

	delete [] Rect_Color2;
	delete [] Cir_Color2;
	delete [] Poly_Color2;

	delete []RectROI_Cnt2;		
	delete []RectROI_Pixel2;		
	delete []CirROI_Cnt2;		
	delete []CirROI_Pixel2;		
	delete []PolyROI_Cnt2;		
	delete []PolyROI_Pixel2;	


}


BEGIN_MESSAGE_MAP(CCompareROI_graph, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CCompareROI_graph message handlers
void CCompareROI_graph::OnPaint()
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


void CCompareROI_graph::DrawGraph(HDC hDC)
{

	DrawBG(hDC);

	DataRect();
	DataAxis();
	DrawAxisX(hDC);
	DrawAxisY(hDC);	
	DrawData(hDC);
	DrawData2(hDC);
}

void CCompareROI_graph::DataAxis(void)
{
	CAnaROI *pDlg=(CAnaROI*)GetParent();  

	nXDataSize=4096;
	m_RangeStart=0;
	dblXIntv=double(rcData.Width())/double(nXDataSize);	

	dblYDataSize = dblYMax - dblYMin;

	dblYCenter = (dblYMax + dblYMin) / 2;

	dblYPixelSize = rcData.Height() / dblYDataSize;


}

void CCompareROI_graph::DataRect(void)
{

	rcData.left=rcWindow.left+60;//+60;
	rcData.top=rcWindow.top+30;//+30;
	rcData.bottom=rcWindow.bottom-50;//+50;
	rcData.right=rcWindow.right-30;//+30;
}

void CCompareROI_graph::DrawBG(HDC hDC)
{
	HBRUSH hBrush = CreateSolidBrush(crBG);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	FillRect(hDC, rcWindow, hBrush);  

	DeleteObject(hOldBrush);
	DeleteObject(hBrush);

}

void CCompareROI_graph::DrawAxisX(HDC hDC)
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

	hAxisLine	= CreatePen(PS_SOLID, 1,textclr);
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
	SetTextColor(hDC,textclr);	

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

	XAxisName.Format("Pixels",a);	

	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);



}
void CCompareROI_graph::DrawAxisY(HDC hDC)
{
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 13;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);//2011.1/6

	HPEN hAxisLine;
	HPEN hOldPen;

	hAxisLine	= CreatePen(PS_SOLID, 1, textclr);
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
	SetTextColor(hDC,textclr);	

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

	//Draw total count
/*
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





	szText.Format(_T("%d"),int(sumcnt));
	szText="Avg. Counts: " + szText;
	CString str1;
	str1.Format(_T("%d"),int(sumpixel));
	szText=szText+ "  Avg. Pixels: " + str1;	

	TextOut(hDC, rcData.left+10, rcData.top-20,szText, szText.GetLength());

	*/
	//SelectObject(hDC, hOldPen);.
	DeleteObject(hOldPen);
	DeleteObject(hOldFont);
	DeleteObject(hAxisLine);
	DeleteObject(hFont);

}
void CCompareROI_graph::DrawData(HDC hDC)
{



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

			//convert sum of pixel to channel(1:4096)			
			
			int index=RectROI_Pixel[i]/double(160*260)*4096;

			if(index<0||index>4096) continue;
				
			double totalcnt=RectROI_Cnt[i];
			double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());
	
			CPoint ROI_pt;
			ROI_pt.x=rcData.left + dblXIntv*index;
			ROI_pt.y=totalcnt_pixel;

			COLORREF crdot=crDot3;
			crdot=Rect_Color[i];

			HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
	

			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);
	
				
			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Rect. Frame 1:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",RectROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		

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

			int index=CirROI_Pixel[i]/double(160*260)*4096;
			
			if(index<0||index>4096) continue;

			double totalcnt=CirROI_Cnt[i];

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


			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);


			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Cir. Frame 1:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",CirROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		
			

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

			int index=PolyROI_Pixel[i]/double(160*260)*4096;

			if(index<0||index>4096) continue;

			double totalcnt=PolyROI_Cnt[i];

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

			crdot=Poly_Color[i];

			HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);


			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);


			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Poly. Frame 1:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",PolyROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		


		}

		
	}
}

void CCompareROI_graph::DrawData2(HDC hDC)
{



	//draw rect
	for (int i=0;i<16;i++)
	{
		CPoint ROI_pt_Next;

		ROI_pt_Next.x=0;
		ROI_pt_Next.y=0;

		CPoint ROI_pt_Pre;

		ROI_pt_Pre.x=0;
		ROI_pt_Pre.y=0;

		if (RectROI_chck2[i]>0)
		{
			int cnt=0;

			//convert sum of pixel to channel(1:4096)			

			int index=RectROI_Pixel2[i]/double(160*260)*4096;

			if(index<0||index>4096) continue;

			double totalcnt=RectROI_Cnt2[i];
			double totalcnt_pixel=rcData.bottom-double(totalcnt)/double(dblYMax)*double(rcData.Height());

			CPoint ROI_pt;
			ROI_pt.x=rcData.left + dblXIntv*index;
			ROI_pt.y=totalcnt_pixel;

			COLORREF crdot=crDot3;
			crdot=Rect_Color2[i];

			HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);


			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);


			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Rect. Frame 2:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",RectROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		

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

		if (CirROI_chck2[i]>0)
		{
			int cnt=0;

			int index=CirROI_Pixel2[i]/double(160*260)*4096;

			if(index<0||index>4096) continue;

			double totalcnt=CirROI_Cnt2[i];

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

			crdot=Cir_Color2[i];

			HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);


			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);


			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Cir. Frame 2:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",CirROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		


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

		if (PolyROI_chck2[i]>0)
		{

			int cnt=0;

			int index=PolyROI_Pixel2[i]/double(160*260)*4096;

			if(index<0||index>4096) continue;

			double totalcnt=PolyROI_Cnt2[i];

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

			crdot=Poly_Color2[i];

			HPEN hDotPen = CreatePen(PS_SOLID, 1, crdot);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);


			CBrush cbrush;
			cbrush.CreateSolidBrush(crdot);

			FillRect(hDC,CRect(ROI_pt.x-5,ROI_pt.y-5,ROI_pt.x+5,ROI_pt.y+5),cbrush);


			//draw text
			CString szText;
			szText.Format("%d",i+1);		
			szText="Poly. Frame 2:"+szText;			
			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y-23,szText, szText.GetLength());

			CString szText1;
			szText1.Format("%d",PolyROI_Pixel[i]);	

			CString szText2;
			szText2.Format("%d",int(totalcnt));	

			szText="("+szText1+","+szText2+")";

			TextOut(hDC,ROI_pt.x-szText.GetLength()*2,ROI_pt.y+10,szText, szText.GetLength());

			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);

			SelectObject(hDC,cbrush);
			DeleteObject(cbrush);		


		}


	}
}

void CCompareROI_graph::DrawLine(HDC hDC, double x,double x2, int y, int y2)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x2, y2);
}
void CCompareROI_graph::DrawLine(HDC hDC, int x, int y)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x, rcData.bottom-1);
}



void CCompareROI_graph::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();

	// TODO: Add your message handler code here
}

void CCompareROI_graph::CreateMemResouce(void)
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

void CCompareROI_graph::ClearAll()
{
	crBG = RGB(255,255,255);
//	m_hMemDC=NULL;
	//m_hMemBitmap=NULL;
	szFormat = "%d";	
	Totaltime=0;


	crDot3=RGB(255,0,0);
	crDot4=RGB(0,255,0);


	dblYMax=100;
	dblYMin=0;

	nMaxCnt=0;

	Count_ROI=0;


	for (int i=0;i<16;i++)
	{
		RectROI_Cnt[i]=0;
		RectROI_Pixel[i]=0;

		CirROI_Cnt[i]=0;
		CirROI_Pixel[i]=0;	

		PolyROI_Cnt[i]=0;
		PolyROI_Pixel[i]=0;	


		RectROI_chck[i]=0;
		CirROI_chck[i]=0;
		PolyROI_chck[i]=0;


		Rect_Color[i]=0;
		Cir_Color[i]=0;
		Poly_Color[i]=0;
	}

	nFrame=0;
	TimeFrame=0;
	RectROI_Select=0;
	CirROI_Select=0;	
	PolyROI_Select=0;
	textclr=RGB(0,0,0);


	Totaltime=41600;//total pixel

	ck1=0;

	Mode_Frm=0;

	//graph 2
	

	for (int i=0;i<16;i++)
	{
		RectROI_Cnt2[i]=0;
		RectROI_Pixel2[i]=0;

		CirROI_Cnt2[i]=0;
		CirROI_Pixel2[i]=0;	

		PolyROI_Cnt2[i]=0;
		PolyROI_Pixel2[i]=0;	


		RectROI_chck2[i]=0;
		CirROI_chck2[i]=0;
		PolyROI_chck2[i]=0;


		Rect_Color2[i]=0;
		Cir_Color2[i]=0;
		Poly_Color2[i]=0;

	}
	RectROI_Select2=0;
	CirROI_Select2=0;	
	PolyROI_Select2=0;


}