// ThyroidSumTab.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidSumTab.h"


// CThyroidSumTab dialog

IMPLEMENT_DYNAMIC(CThyroidSumTab, CWnd)

CThyroidSumTab::CThyroidSumTab()
{
	m_img_bg = GetPngResource(IDB_BG_STUDY);
	m_img_bg_bottom = GetPngResource(IDB_BG_STD_ACQ);
	m_img_bg_bottomL = GetPngResource(IDB_BG_STD_ACQ_L);
	m_img_bg_bottomR = GetPngResource(IDB_BG_STD_ACQ_R);
	SgnInfor=TRUE;
	SgnPara=TRUE;
	SgnStop=TRUE;

	m_btn_update.IsMouse_on= false;
	m_btn_update.IsMouse_Clicked= false;
	m_btn_update.Img_bg = GetPngResource(IDB_BITMAP_UPDATE1);
	m_btn_update.Img_Mouse_On = GetPngResource(IDB_BITMAP_UPDATE2);
	m_btn_update.Img_now = m_btn_update.Img_bg;


// 
// 	OpenFileName("InforSign.txt");
// 	OpenFileName("ParaSign.txt");
// 	OpenFileName("StopSign.txt");

}

CThyroidSumTab::~CThyroidSumTab()
{
	DestroyWindow();
}

void CThyroidSumTab::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CThyroidSumTab, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


// CThyroidSumTab message handlers

void CThyroidSumTab::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here



	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	 _G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱
	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);
	//-------------------------------------------------------------------------------------
	
	_G->DrawImage(&Image(m_img_bg_bottomL),0,0,Image(m_img_bg_bottomL).GetWidth(),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_bg_bottom),Image(m_img_bg_bottomL).GetWidth(),0,m_MainRect.Width()-(Image(m_img_bg_bottomL).GetWidth()*2),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_bg_bottomR),m_MainRect.Width()-Image(m_img_bg_bottomR).GetWidth(),0,Image(m_img_bg_bottomR).GetWidth(),m_MainRect.Height());
	
	//_G->DrawImage(&Image(m_img_top_line),-100,33,m_MainRect.Width()+100,Image(m_img_top_line).GetHeight());


	//draw text in here
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleRegular,UnitPixel);
	CString text_infor;

	text_infor.Format(_T("%s"),_T("Patient Name"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.04)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Patient ID"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.16)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Study Name"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.28)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Series"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.40)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Study Date"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.52)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Series"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.64)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Technologist"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.76)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Reading Physician"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	//column 2
	text_infor.Format(_T("%s"),_T("Refering Physician"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.04)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Organ"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.16)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Matrix Size"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.28)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Zoom"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.40)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Camera Preset"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.52)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Detector"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.64)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Orientation"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.76)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Stop Condition"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.6), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	//writing information
	ReadFileInput();
	text_infor.Format(_T("%s"),m_inforpatient[1]);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.04)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),m_inforpatient[0]);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.16)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),m_inforpatient[2]);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.28)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),m_inforpatient[4]);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.40)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),m_inforpatient[3]);
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.52)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	SgnInfor=FirstSign("InforSign.txt");
	SgnPara=FirstSign("ParaSign.txt");
	SgnStop=FirstSign("StopSign.txt");

	SgnInfor=FALSE;

	if (SgnInfor==FALSE)
	{
		text_infor.Format(_T("%s"),m_stringInfor[0]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.64)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),m_stringInfor[1]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.76)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),m_stringInfor[2]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


		//column 2
		text_infor.Format(_T("%s"),m_stringInfor[3]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.04)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


		text_infor.Format(_T("%s"),m_stringInfor[4]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.16)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	}

	SgnPara=FALSE;
	if (SgnPara==FALSE)
	{
		text_infor.Format(_T("%s"),m_StringCamPara[0]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.28)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),m_StringCamPara[1]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.40)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),m_StringCamPara[2]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.52)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),m_StringCamPara[3]);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.64)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

		CString str_tmp=m_StringCamPara[4];
		text_infor.Format(_T("%3s"),str_tmp);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.76)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
		
		text_infor.Format(_T("%3s"),"degree");
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.8), (m_MainRect.Height()*0.76)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	}

	SgnStop=FALSE;
	if (SgnStop==FALSE)
	{
		CString stocd="View No." + m_stringstop1[0]+" : "+m_stringstop1[1]+"   "+m_stringstop1[2];
		text_infor.Format(_T("%s"),stocd);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//	text_infor.Format(_T("%s"),m_stringstop1[1]);
		//_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.82), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
//
// 		text_infor.Format(_T("%s"),m_stringstop1[2]);
// 		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.85), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

// 		text_infor.Format(_T("%s"),m_stringstop1[3]);
// 		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.9), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
// 	
// // 
// 		text_infor.Format(_T("%s"),m_stringstop1[4]);
// 		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.95), (m_MainRect.Height()*0.88)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	

	
	}
	//insert button
	_G->DrawImage(&Image(m_btn_update.Img_now),m_btn_update.rect.left,m_btn_update.rect.top,35,35);


	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}

void CThyroidSumTab::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here

	m_btn_update.rect = CRect(m_MainRect.Width()*0.96,
								m_MainRect.Height()*0.5, 
								m_MainRect.Width()*0.96+Image(m_btn_update.Img_now).GetWidth(), 
								m_MainRect.Height()*0.5+Image(m_btn_update.Img_now).GetHeight());
}

BOOL CThyroidSumTab::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return true;
}

void CThyroidSumTab::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
void CThyroidSumTab::ReadFileInput()
{
	FILE *f;
	f=fopen(_T("PatientInfor.txt"),"r");

	char* str1=new char[1000];
	int count=0;

	while(fgets(str1,1000,f))
	{
		m_inforpatient[count]=str1;
		m_inforpatient[count]=m_inforpatient[count].Left(m_inforpatient[count].GetLength()-1);
		count=count+1;
	}

	fclose(f);


	FILE *f1;
	f1=fopen(_T("SeriesInforTabStt.txt"),"r");
	count=0;

	while(fgets(str1,1000,f1))
	{
		m_stringInfor[count]=str1;
		m_stringInfor[count]=m_stringInfor[count].Left(m_stringInfor[count].GetLength()-1);
		count=count+1;
	}

	fclose(f1);



	FILE *f2;
	f2=fopen(_T("CamParaStt.txt"),"r");

	count=0;

	while(fgets(str1,1000,f2))
	{
		m_StringCamPara[count]=str1;
		m_StringCamPara[count]=m_StringCamPara[count].Left(m_StringCamPara[count].GetLength()-1);
		count=count+1;
	}
	fclose(f2);



	//FILE *f;
	f=fopen(_T("SelectedRow.txt"),"r");
	fseek(f,0,SEEK_SET);	
	int cnt=0;
	while(fgets(str1,1000,f))
	{
		m_stringstop1[cnt]=str1;
		m_stringstop1[cnt]=m_stringstop1[cnt].Left(m_stringstop1[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);


	delete []str1;

}

BOOL CThyroidSumTab::FirstSign(CString FileName)
{
	char* str=new char[100];
	BOOL check;
	CString str1;
	FILE *f;
	f=fopen(FileName,"r");
	fscanf(f,"%s",str);
	str1=CString(str);
	fclose(f);

	if (str1=="TRUE") check=TRUE;
	else check=FALSE;
	delete []str;
	return check;
}

void CThyroidSumTab::OpenFileName(CString FileName)
{
	FILE *f;
	f=fopen(FileName,"w");
	fprintf(f,"%s\n","TRUE");
	fclose(f);
}
int CThyroidSumTab::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	
	
	return 0;

}
void CThyroidSumTab::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	//update button
	if(m_btn_update.rect.PtInRect(point)) 
	{
		if(m_btn_update.IsMouse_on == false)
		{
			m_btn_update.Img_now = m_btn_update.Img_Mouse_On;
			m_btn_update.IsMouse_on = true;
			RedrawWindow(m_btn_update.rect);
		}
	}

	else if(m_btn_update.IsMouse_on == true)
	{
		m_btn_update.Img_now = m_btn_update.Img_bg;
		m_btn_update.IsMouse_on = false;
		RedrawWindow(m_btn_update.rect);
	}
	
	CWnd::OnMouseMove(nFlags, point);
}

void CThyroidSumTab::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if (m_btn_update.rect.PtInRect(point))
	{
		MessageBox("Saved Successfully","Notification",MB_OK);
	
	}
	
	CWnd::OnLButtonUp(nFlags, point);
}
