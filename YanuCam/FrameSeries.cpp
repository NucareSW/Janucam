// FrameSeries.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "FrameSeries.h"



// CFrameSeries

IMPLEMENT_DYNAMIC(CFrameSeries, CWnd)

CFrameSeries::CFrameSeries()
{	
		yoffset=0;
		ImgSelect=0;
		nFrame=0;
		NoColmn=2;

		size_x=0;//initialize size image,automatic resize
		size_y=255;//defaults

		nCols=260;
		nRows=160;


		distane=30;

		pData=0;

		PosImg=0;

		TimeFrame=0;
		LBtnFlg=FALSE;
		FrmSelect=0;

}

CFrameSeries::~CFrameSeries()
{
	if (pData>0)
	{
		
		delete pData;
		pData=0;
		//	memset(pDataTemp,0,Length);
		free(pData);

	
	}

}


BEGIN_MESSAGE_MAP(CFrameSeries, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_VSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()



// CFrameSeries message handlers


void CFrameSeries::OnPaint()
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

	text_infor.Format(_T("%s"),"Selected Frame Series");
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF( m_MainRect.Width()*0.35,m_MainRect.top+5),&SolidBrush(Color(220,220,220))); 
	text_infor.ReleaseBuffer();

	//initialize


	//show image


	int ThumnBoxCountX = NoColmn;
	int ThumnBoxCountY=nFrame/4+1;
	if (nFrame==0) ThumnBoxCountY=4; //initialize

	size_x=(m_MainRect.Width()-35-5*10)/(NoColmn);
	//size_y=255;
	size_y=double(size_x)/double(double(nCols)/double(nRows));

	for(int i=0;i<ThumnBoxCountY;i++)
	{
		for (int j=0;j<ThumnBoxCountX;j++)
		{

			CRect rect1;
			rect1=CRect(size_x*j+(j+1)*10,size_y*i+(i+1)*10+yoffset+distane,size_x*(j+1)+(j+1)*10,size_y*(i+1)+(i+1)*10+yoffset+distane);
		//	Draw_box(_G,rect1);
		}
	}

	//show image
 	if (ImgSelect>0)
 	{
		for (int i=0;i<nFrame;i++)
		{
			int temrow,temcol;
			temrow=i/NoColmn;
			temcol=i-temrow*NoColmn;

			int nBytesP=1;



			CRect rect1=CRect(size_x*temcol+(temcol+1)*10,size_y*temrow+(temrow+1)*10+yoffset+distane,size_x*(temcol+1)+(temcol+1)*10,size_y*(temrow+1)+(temrow+1)*10+yoffset+distane);
			PlayFrame1_Float(&dc,pData,nCols,nRows,i,nBytesP,rect1,0,"NULL");

			PosImg[i]=CPoint(rect1.left,rect1.top);	


			int m_time1=i*TimeFrame;
			int m_time2=(i+1)*TimeFrame;
			CString str_time1,str_time2;
			str_time1.Format("%d",m_time1);
			str_time2.Format("%d",m_time2);

			CString nCurentFrm;
			nCurentFrm.Format("%d",i+1);
			nCurentFrm="Frame: "+nCurentFrm;


			CString m_str="Time:  "+str_time1+" : "+str_time2+ "second";

			text_infor.Format(_T("%s"),nCurentFrm);
			_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF(rect1.left+5, rect1.bottom-45),&SolidBrush(Color(220,220,220))); 
			text_infor.ReleaseBuffer();

			text_infor.Format(_T("%s"),m_str);
			_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF(rect1.left+5, rect1.bottom-15),&SolidBrush(Color(220,220,220))); 
			text_infor.ReleaseBuffer();	




		}
		
 
 	}


	//draw rectangle
	if (FrmSelect>0&&LBtnFlg==TRUE)
	{
		int index=FrmSelect-1;
		int lengh1=nCols*nRows;
		CRect rect1=CRect(PosImg[index].x,PosImg[index].y,PosImg[index].x+size_x,PosImg[index].y+size_y);

		int nBytesP=1;

		PlayFrameBMP(&dc,pData,nCols,nRows,index,nBytesP,rect1,"NULL");

		int m_time1=index*TimeFrame;
		int m_time2=(index+1)*TimeFrame;

		CString str_time1,str_time2;
		str_time1.Format("%d",m_time1);
		str_time2.Format("%d",m_time2);

		CString nCurentFrm;
		nCurentFrm.Format("%d",index+1);

		nCurentFrm="Frame: "+nCurentFrm;
		//str_time1="0";

		CString m_str="Time:  "+str_time1+" : "+str_time2+ "second";

		FILE *f;
		f=fopen("ImgSign.txt","w");
		fprintf(f,"%d\n",FrmSelect);
		fprintf(f,"%s\n",m_str);

		fclose(f);

		//save binary file
		f=fopen("ImgSign_Data.bin","wb");
		//save one frame
		for (int i=0;i<41600;i++)
		{
			ULONG index1=(FrmSelect-1)*41600;
			float tmp=pData[index1+i];
		
			fwrite(&tmp,1,sizeof(float),f);
		}

		fclose(f);

		_G->DrawRectangle(&Pen(Color(255*0.75,255,0,0)),rect1.left,rect1.top,rect1.Width()+1,rect1.Height()+1);			
		
	}



	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
	delete _G;

}

void CFrameSeries::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here
	if (m_sb)
	{
		m_sb.MoveWindow(CRect(m_MainRect.right-35,m_MainRect.top,m_MainRect.right-20,m_MainRect.bottom));
	}
	m_sb.RedrawWindow();



}

void CFrameSeries::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
int CFrameSeries::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CString m_inforpatient[7];
	FILE *f;
	f=fopen(_T("PatientInfor.txt"),"r");

	int count=0;
	char* str1=new char[1000];

	while(fgets(str1,1000,f))
	{
		m_inforpatient[count]=str1;
		m_inforpatient[count]=m_inforpatient[count].Left(m_inforpatient[count].GetLength()-1);
		count=count+1;
	}

	fclose(f);
	delete []str1;

	


	m_sb.Create(WS_VISIBLE|WS_CHILD|SBS_VERT,CRect(0,0,0,0),this,1001);

	memset (&m_siVert, '\0', sizeof (SCROLLINFO));


	//int nRows= nImg/NoColmn;
	//if (nImg%NoColmn>0)	nRows=nRows+1;
	int nRows=10;

	m_siVert.nMin = 0;
	m_siVert.nMax = (nRows)*255; //set size of sreen
	m_siVert.nPage = (nRows)*255*0.05; //size of scroll	
	m_siVert.nPos = 100;
	m_siVert.cbSize = (nRows)*255;
	m_siVert.fMask = SIF_ALL;

	return 0;
}

void CFrameSeries::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	switch (nSBCode)
	{
	case SB_TOP:			//	Scroll to far left/top.
		m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_ENDSCROLL:		//	End scroll.
		return;
	case SB_LINEUP:		//	Scroll left/up.
		m_siVert.nPos -= 1;
		if (m_siVert.nPos < m_siVert.nMin)
			m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_LINEDOWN:		//	Scroll right/down.
		m_siVert.nPos += 1;
		if (m_siVert.nPos > m_siVert.nMax)
			m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_PAGEUP:		//	Scroll one page left/up.
		m_siVert.nPos -= m_siVert.nPage;
		if (m_siVert.nPos < m_siVert.nMin)
			m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_PAGEDOWN:		//	Scroll one page right/down.
		m_siVert.nPos += m_siVert.nPage;
		if (m_siVert.nPos > m_siVert.nMax)
			m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_BOTTOM:			//	Scroll to far right/bottom.
		m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_THUMBPOSITION:	//	Scroll to absolute position. The current position is specified by the nPos parameter.
		m_siVert.nPos = nPos;
		break;
	case SB_THUMBTRACK:		//	Drag scroll box to specified position. The current position is specified by the nPos parameter
		m_siVert.nPos = nPos;
		break;
	}
	m_siVert.fMask = SIF_ALL;
	m_sb.SetScrollInfo (&m_siVert, TRUE);
	yoffset=-m_siVert.nPos;
	RedrawWindow();
}
void CFrameSeries::Draw_box(Graphics *G, CRect Rect)
{

	G->FillRectangle(&SolidBrush(Color(255*0.35,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}
void CFrameSeries::CLearALL()
{

	ImgSelect=0;
	

	if (PosImg)	delete [] PosImg;
	PosImg=0;


	if (pData>0)
 	{
		delete pData;
 		pData=0;

		free(pData);

	}


	nCols=260;
	nRows=160;
	nFrame=0;

	PosImg=0;
	TimeFrame=0;
	FrmSelect=0;

	size_x=0;//initialize size image,automatic resize
	size_y=255;//defaults

	pData=0;

	
	PreImg=0;
	// 	pDataTemp=0;
	// 	pDataTemp1=0;


}
void CFrameSeries::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (nFrame>0)
	{

		FrmSelect=ReIndexImg(point);

		if (FrmSelect>0)

		{	
			if (FrmSelect!=PreImg)
			{
				LBtnFlg=FALSE;
				RedrawWindow();

			}

			PreImg=FrmSelect;
			if (FrmSelect>0)
			{
				LBtnFlg=TRUE; 	
			}

					

			RedrawWindow();	
		}

	}


	CWnd::OnLButtonDown(nFlags, point);
}
int CFrameSeries::ReIndexImg(CPoint p1)
{
	int index=-1;
	float rate;
	rate =1;

	for (int i=0;i<nFrame;i++)
	{
		//rectangle, it's image boundary 
		CPoint PointImg[4];
		PointImg[0]=PosImg[i];
		PointImg[1].x=PosImg[i].x+size_x;
		PointImg[1].y=PosImg[i].y+distane;
		PointImg[2].x=PosImg[i].x+size_x;
		PointImg[2].y=PosImg[i].y+size_y*rate+distane;
		PointImg[3].x=PosImg[i].x;
		PointImg[3].y=PosImg[i].y+size_y*rate+distane;


		if (PointInPoly(PointImg,p1,4)==TRUE)
		{
			index=i+1;
		}

	}

	return index;

}

void CFrameSeries::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	

	CWnd::OnLButtonDblClk(nFlags, point);
	
}