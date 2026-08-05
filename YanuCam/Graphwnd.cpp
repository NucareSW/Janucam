// DrawCube.cpp : implementation file
//

#include "stdafx.h"
#include "Graphwnd.h"


IMPLEMENT_DYNAMIC(CGraphwnd, CWnd)

CGraphwnd::CGraphwnd()
:m_DragStart(0)
, m_DragStartTemp(0)
, m_DragEnd(0)
, m_RangeStart(0)
{
	m_RangeEnd=4096;
	zoom=FALSE;
	
	
	maina=0;
	crBG = RGB(0, 0, 0);
	crGuideLine=RGB(255,255,255);
	crDot2=RGB(0,255,0);
	crDot3=RGB(255,0,0);
	m_hMemDC=NULL;
	m_hMemBitmap=NULL;
	szAxisXNM = "Channels";
	szAxisYNM = "CPS";
	szFormat = "%d";
	textCali="Channel";
	
	dblYMax=500;
	dblYMin=0;
	FirstStart=TRUE;
	maina=0;
	ROI=FALSE;
	//m_LineList1=FALSE;
	IsCalibrated=FALSE;
	

	PRINTMODE = FALSE;

	for(int i=0;i<6;i++)
	{
		m_DragStartChan[i]=0;
		m_DragEndChan[i]=0;
		m_DragStart1[i]=0;
		m_DragEnd1[i]=0;
	}

	//setting peak energy
	EnWnd=0;
	PeakEn=1153;
	coef_c=0;

	delta_chn=0;

	

}

CGraphwnd::~CGraphwnd()
{
}


BEGIN_MESSAGE_MAP(CGraphwnd, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()



// CDrawCube message handlers

void CGraphwnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	pDC = GetDC();
	hDC = dc.m_hDC;
	GetClientRect(rcWindow);
	DrawSpc(m_hMemDC);
	BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
	ReleaseDC(pDC);

}


void CGraphwnd::DrawSpc(HDC hDC)
{	

	FILE *f ;
	f=fopen(_T("dz_moving.txt"),"r");
	fscanf(f,"%d",&delta_chn);
	fclose(f);
	
	delta_chn=0;


	ReadCoeffAB();
	DataRect();
	DataAxis();
	DrawBG(hDC);
	DrawAxisX(hDC);
	DrawAxisY(hDC);
	//DrawInfo(hDC);	
	DrawData(hDC);

	if (m_SpcData.Peak_Chanel>0)
	{
		
		DrawPeak(hDC);
	}

}
void CGraphwnd::DrawPeak(HDC hDC)
{

	FILE *f1 ;
	int Ref_en1=0;
	f1=fopen(_T("Ref_en1.txt"),"r");
	fscanf(f1,"%d",&Ref_en1);
	fclose(f1);


	HPEN hDotPen = CreatePen(PS_SOLID, 1, crDot3);
	HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);


	int x_peak=(int)(rcData.left +  dblXIntv * (Ref_en1-delta_chn));	
	int  x = (int)(rcData.left +  dblXIntv * m_SpcData.Peak_Chanel);		

	int y = (double)(rcData.bottom - (m_SpcData.m_ChCnt[m_SpcData.Peak_Chanel+m_RangeStart] * dblYPixelSize)); 	

	int i=m_SpcData.Peak_Chanel;
	float y_e1=coef_a*(m_RangeStart+i)*(m_RangeStart+i)+coef_b*(m_RangeStart+i)+coef_c;

	DrawLine(hDC, x-1,x-1,rcData.top,rcData.bottom);
	DrawLine(hDC, x,x,rcData.top,rcData.bottom);	
	DrawLine(hDC, x+1,x+1,rcData.top,rcData.bottom);

	SetBkMode(hDC, TRANSPARENT);	
	// CREATE FONT
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 13;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);


	HPEN hAxisLine; 
	
	if(PRINTMODE==FALSE)
	{

		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
		SetTextColor(hDC,RGB(255,255,255));	

	}else{
		SetTextColor(hDC,RGB(0,0,0));	
		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(0,0,0));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);

	}

	FILE *f;
	f=fopen(_T("Peak_center.txt"),"r");	
	char* str1=new char[1000];
	fgets(str1,1000,f);
	fclose(f);


	CString tmp=CString(str1);
	//CString isotope=tmp.Left(tmp.GetLength()-1);

	//CString iso1=isotope.Left(2);
	int m_peaken=atoi(tmp);



	CString szText;
	if (abs(x_peak-x)<2)
	{
		szText.Format("%d",m_peaken);

	}
	else 	szText.Format("%.2f",y_e1);

	szText="Peak: "+szText+" keV";
	SIZE size;
	GetTextExtentPoint32(hDC, szText, szText.GetLength(), &size);
	TextOut(hDC, x-size.cx/2, rcData.top-size.cy, szText, szText.GetLength());

	SelectObject(hDC,hOldPen);
	DeleteObject(hDotPen);

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

}
void CGraphwnd::CreateMemResouce(void)
{
	CRect r;
	pDC = GetDC();

	GetClientRect(r);

	if(m_hMemDC == NULL)
		m_hMemDC = CreateCompatibleDC(pDC->m_hDC);

	if(m_hMemBitmap != NULL)
		DeleteObject(m_hMemBitmap);

	m_hMemBitmap = CreateCompatibleBitmap(pDC->m_hDC, r.Width(), r.Height());
	SelectObject(m_hMemDC, m_hMemBitmap);

	ReleaseDC(pDC);
	DeleteObject(m_hMemBitmap);
}
void CGraphwnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();
}


void CGraphwnd::DataRect(void)
{
	
	rcData.left=rcWindow.left+60;//+60;
	rcData.top=rcWindow.top+30;//+30;
	rcData.bottom=rcWindow.bottom-50;//+50;
	rcData.right=rcWindow.right-30;//+30;
}
void CGraphwnd::DataAxis(void)
{
		nXDataSize = m_RangeEnd - m_RangeStart+1;

		dblXIntv=rcData.Width()/(double)nXDataSize;
		{
		dblYMin = (double)m_SpcData.nYMin *m_SpcData.m_vScale;

		//dblYMax = (double)3000; // * 1.2 ;

		dblYMax=(double)m_SpcData.nYMax*m_SpcData.m_vScale;

		dblYDataSize = dblYMax - dblYMin;

		dblYCenter = (dblYMax + dblYMin) / 2;

		dblYPixelSize = rcData.Height() / dblYDataSize;
	
	}
}
void CGraphwnd::DrawBG(HDC hDC)
{
	
	HBRUSH hBrush;
	HBRUSH hOldBrush ;
	if(PRINTMODE==TRUE)
	{
		hBrush= CreateSolidBrush(RGB(255,255,255));
		hOldBrush= (HBRUSH)SelectObject(hDC, hBrush);
	}else{
		hBrush= CreateSolidBrush(RGB(0,0,0));
		hOldBrush= (HBRUSH)SelectObject(hDC, hBrush);

	}
	FillRect(hDC, rcWindow, hBrush);  

	
	DeleteObject(hOldBrush);
	DeleteObject(hBrush);

}
void CGraphwnd::DrawAxisX(HDC hDC)
{
	SetBkMode(hDC, TRANSPARENT);	
	// CREATE FONT
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 13;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	HPEN hAxisLine; 
	HPEN hOldPen; 


	if(PRINTMODE==FALSE)
	{

		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
		SetTextColor(hDC,RGB(255,255,255));	

	}else{
		SetTextColor(hDC,RGB(0,0,0));	
		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(0,0,0));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);

	}
	//SetTextColor(hDC,RGB(255,255,255));	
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
// 		int m=(m_RangeStart+i)/1;
// 		szText.Format(_T("%d"),m);

		//coef_a,coef_b,coef_c
// 		coef_a=0.000001929;
// 		coef_b=0.11760721390555301;
// 		double coef_c=-17.020006362504354;
		//convert channel to energy based on coef_a,coef_b
		float y_e1=coef_a*(m_RangeStart+i-delta_chn)*(m_RangeStart+i-delta_chn)+coef_b*(m_RangeStart+i-delta_chn)+coef_c;

		int m=y_e1;
		if(m<0) continue;

		szText.Format(_T("%d"),m);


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
	
			if (IsCalibrated==TRUE)
			{
				XAxisName.Format("KeV",a);
			}
			else XAxisName.Format("KeV",a);
	
	
	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);

	TextOut(hDC, rcData.right-sizeText.cx/2-20, rcData.bottom + 2*sizeText.cy, XAxisName, XAxisName.GetLength());
	
	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);
}

void CGraphwnd::DrawAxisY(HDC hDC)
{

	if(m_RangeEnd!=0){					  
		
		
		LOGFONT lf;
		memset(&lf, 0, sizeof(lf));
		strcpy_s(lf.lfFaceName, _T("Verdana"));
		lf.lfHeight = 13;
		hFont = CreateFontIndirect(&lf);
		hOldFont = (HFONT)SelectObject(hDC, hFont);//2011.1/6

		HPEN hAxisLine;
		HPEN hOldPen;
		if(PRINTMODE==FALSE)
		{

		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(255,255,255));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);
		SetTextColor(hDC,RGB(255,255,255));	
		}else{
		SetTextColor(hDC,RGB(0,0,0));	
		hAxisLine	= CreatePen(PS_SOLID, 1, RGB(0,0,0));
		hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);

		}
		
		CString szText;
		SIZE size;
			
		// MAX, CENTER, MIN
					
		char Pref=0;
		int ConversionFactor=1;
		CString nameunit="Counts";

		if(dblYMax > 100000)
		{
			ConversionFactor=1000; 
			Pref='K';
			nameunit="KCounts";
		}					// count가 많아질 경우 SI Prefix사용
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
		
		
		TextOut(hDC, rcData.left-40, rcData.top-20,szAxisYNM, szAxisYNM.GetLength());

		//SelectObject(hDC, hOldPen);.
		DeleteObject(hOldPen);
		DeleteObject(hOldFont);
		DeleteObject(hAxisLine);
		DeleteObject(hFont);
	}

}
void CGraphwnd::DrawData(HDC hDC)
{
	float peak1=PeakEn-PeakEn*EnWnd/(2*100);
	float peak2=PeakEn+PeakEn*EnWnd/(2*100);
	
	double x, y;

	CString szText;
	for (unsigned int i2=1; i2<(unsigned int)(m_RangeEnd-m_RangeStart); i2++)				
	{
		x = (int)(rcData.left +  dblXIntv * i2);		
	
		y = (double)(rcData.bottom - (m_SpcData.m_ChCnt[i2+m_RangeStart] * dblYPixelSize)); 		
		
	if(m_SpcData.m_ChCnt[i2+m_RangeStart]!=0) 	
	{
		if ((i2+m_RangeStart)>peak1&&(i2+m_RangeStart)<peak2)
		{
			HPEN hDotPen = CreatePen(PS_SOLID, 1, crDot3);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
			DrawLine(hDC, x,y);	
			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);
		}
		else 
		{
			HPEN hDotPen = CreatePen(PS_SOLID, 1, crDot2);
			HPEN hOldPen = (HPEN)SelectObject(hDC, hDotPen);
			DrawLine(hDC, x,y);	
			SelectObject(hDC,hOldPen);
			DeleteObject(hDotPen);
		}
		
		//int m=1;
	}

	}
	
	//SelectObject(hDC, hOldPen);
	
	
	
/*	
	HPEN hSmPen = CreatePen(PS_SOLID, 1, RGB(255,0,0));
	hOldPen = (HPEN)SelectObject(hDC, hSmPen);
	
	for (int i2=1; i2<m_RangeEnd-m_RangeStart; i2++)			//여기는 smoothening line
	{
		x1 = (int)(rcData.left +  dblXIntv * (i2-1));
		//y1 = (double)(rcData.bottom - (m_SpcData.m_SmoCnt[i2-1+m_RangeStart]) * dblYPixelSize);	 
		
		y1 = (double)(rcData.bottom - (m_SpcData.m_SmoCnt[i2-1+m_RangeStart] * dblYPixelSize));  // linear scale
	
		
		
		x2 = (int)(rcData.left +  dblXIntv * (i2));
		//y2 = (double)(rcData.bottom - (m_SpcData.m_SmoCnt[i2+m_RangeStart]) * dblYPixelSize);
		
	
		y2 = (double)(rcData.bottom - (m_SpcData.m_SmoCnt[i2+m_RangeStart] * dblYPixelSize));  // linear scale
	


		if(m_SpcData.m_Smooth)
		{
			MoveToEx(hDC, x1,y1,NULL);
			LineTo(hDC, x2, y2);
		}
	}
	DeleteObject(hOldPen);	
	*/

}

void CGraphwnd::DrawLine(HDC hDC, double x,double x2, int y, int y2)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x2, y2);
}
void CGraphwnd::DrawLine(HDC hDC, int x, int y)
{
	MoveToEx(hDC, x,y,NULL);
	LineTo(hDC, x, rcData.bottom-1);
}

BOOL CGraphwnd::DestroyWindow()
{
	// TODO: Add your specialized code here and/or call the base class
	//m_LineList.clear();
	return CWnd::DestroyWindow();
}

void CGraphwnd::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	//m_LineList.clear();
	CWnd::OnClose();
}

BOOL CGraphwnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{

	if(zDelta>0)
	{
		if(m_SpcData.m_vScale>5) return 0;
		m_SpcData.m_vScale *= 1.01;
		RedrawWindow();
	}
	
	else
	{
		//if(m_SpcCtrl2.m_SpcData.m_vScale==1) return 0;
		//else
		//{
			if(m_SpcData.m_vScale<0.2) return 0;
			m_SpcData.m_vScale /=1.01;
			RedrawWindow();
		//}
	}

	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}
void CGraphwnd::ReadCoeffAB()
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