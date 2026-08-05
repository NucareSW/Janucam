// ColorCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ColorCtrl.h"


// CColorCtrl

IMPLEMENT_DYNAMIC(CColorCtrl, CWnd)

// CColorCtrl::CColorCtrl(vector<const CBitmap *> bitmapList,
// 					   vector<const char *> stringList)
 CColorCtrl::CColorCtrl()
{
	for (int i=0;i<255;i++)
	{
		m_dis[i]=0;
	}

	nCurrClr=0;
	Color_mode="NIH";

	m_scale_min.IsMouse_on= false;
	m_scale_min.IsMouse_Clicked= false;
	m_scale_min.Img_bg = GetPngResource(IDB_ZOOM_IN_CLR_MIN);
	m_scale_min.Img_now = m_scale_min.Img_bg;

	m_scale_max.IsMouse_on= false;
	m_scale_max.IsMouse_Clicked= false;
	m_scale_max.Img_bg = GetPngResource(IDB_ZOOM_IN_CLR_MIN);
	m_scale_max.Img_now = m_scale_max.Img_bg;

	m_full_min.IsMouse_on= false;
	m_full_min.IsMouse_Clicked= false;
	m_full_min.Img_bg = GetPngResource(IDB_COLOR_FULL);
	m_full_min.Img_now = m_full_min.Img_bg;

	m_full_max.IsMouse_on= false;
	m_full_max.IsMouse_Clicked= false;
	m_full_max.Img_bg = GetPngResource(IDB_COLOR_FULL);
	m_full_max.Img_now = m_full_max.Img_bg;

	FullFlg_Max=FALSE;
	FullFlg_Min=FALSE;
	ScaledFlg_Max=0;
	ScaledFlg_Min=0;

	min_thrshd_full=0;
	max_thrshd_full=1;
	max_thrshd_scaled=1;
	min_thrshd_scaled=0;

	max_thrshd_scaled_pre=1;
	min_thrshd_scaled_pre=0;
	
// 	TypeParent=-1;
//  
//  	FILE *f;
//  	char* str=new char[100];
//  	CString str1;
//  	f=fopen("ParentofTheshold.txt","r");
//  	fscanf(f,"%s",str);
//  	str1=CString(str);
//  	TypeParent=atoi(str1);
//  	fclose(f);
//  
//  	delete []str;
}

CColorCtrl::~CColorCtrl()
{
}
void CColorCtrl::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CColorCtrl, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_CBN_SELCHANGE(1001,&CColorCtrl::OnCbnSelchange)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOVE()
END_MESSAGE_MAP()



// CColorCtrl message handlers


void CColorCtrl::OnPaint()
{

	USES_CONVERSION;
	CBufferDC dc(this);

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 

	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	_G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱

	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);
	//SBitDraw(&dc,IDB_BG_INFOR,m_MainRect);


	//text
	//draw text
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	CString text_infor;

	Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);


	text_infor.Format(_T("%s"),_T("Color Table"));	
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.025, m_MainRect.Height()*0.05),&SolidBrush(Color(200,200,200)));
	text_infor.ReleaseBuffer();	

	text_infor.Format(_T("%s"),_T("Full"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*2/3-40, m_MainRect.Height()*0.9+10),&SolidBrush(Color(200,200,200)));
	text_infor.ReleaseBuffer();	

	text_infor.Format(_T("%s"),_T("Scaled"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*2/3+45, m_MainRect.Height()*0.9+10),&SolidBrush(Color(200,200,200)));
	text_infor.ReleaseBuffer();	

	//distribution
	text_infor.Format(_T("%s"),_T("Distribution "));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.5/3, m_MainRect.Height()*0.9+10),&SolidBrush(Color(200,200,200)));
	text_infor.ReleaseBuffer();	

	

	//-------------Draw gradient color-------------------
	if (nCurrClr>-1&&Color_mode!="")
	{
		DrawGradient(&dc,CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9),max_thrshd_full,min_thrshd_full);
		DrawGradient(&dc,CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9),max_thrshd_scaled,min_thrshd_scaled);
	}

	//distribution
	CRect rect_dis=CRect(60, m_MainRect.Height()*0.15, m_MainRect.Width()*2/3-100,m_MainRect.Height()*0.9);

	for (int i=0;i<255;i++)
	{
		double ratio=double(rect_dis.Height())/255;
		CRect rect1;
		rect1.left=rect_dis.right-rect_dis.Width()*m_dis[i];
		rect1.right=rect_dis.right;
		rect1.top=rect_dis.bottom-ratio*i;
		rect1.bottom=rect1.top+1;

		//_G->DrawRectangle(&Pen(Color(255*0.75,255,0,0)),rect1.left,rect1.top,rect1.Width(),rect1.Height());	
		_G->DrawRectangle(&Pen(Color(255,255,255,50)),rect1.left,rect1.top,rect1.Width(),rect1.Height());
		//_G->DrawLine(&Pen(Color(255,255,255,50)),rect1.left,rect1.top,rect1.right,rect1.top);
	}

	//draw connected line between full and  scaled
	_G->DrawLine(&Pen(Color(255,255,0,0)),m_MainRect.Width()*2/3-10,m_full_max.rect.top+15,m_MainRect.Width()*2/3+50,m_scale_max.rect.top+15);
	_G->DrawLine(&Pen(Color(255,255,0,0)),m_MainRect.Width()*2/3-10,m_full_min.rect.bottom-15,m_MainRect.Width()*2/3+50,m_scale_min.rect.bottom-15);


	//-------------------------------------------------------------------------------------
	//zoom color
	_G->DrawImage(&Image(m_scale_min.Img_now),m_scale_min.rect.left,m_scale_min.rect.top,m_scale_min.rect.Width(),m_scale_min.rect.Height());
	_G->DrawImage(&Image(m_scale_max.Img_now),m_scale_max.rect.left,m_scale_max.rect.top,m_scale_max.rect.Width(),m_scale_max.rect.Height());


	//zoom color
	_G->DrawImage(&Image(m_full_min.Img_now),m_full_min.rect.left,m_full_min.rect.top,m_full_min.rect.Width(),m_full_min.rect.Height());
	_G->DrawImage(&Image(m_full_max.Img_now),m_full_max.rect.left,m_full_max.rect.top,m_full_max.rect.Width(),m_full_max.rect.Height());



	//--------------------------------------------------------------------------------------

	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	//insert button	

	delete _G;
}
// CColorMap message handlers
void CColorCtrl::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType,cx,cy);	
	GetClientRect(&m_MainRect);	
	
	m_BitmapCombo.MoveWindow(CRect(m_MainRect.Width()*0.25,m_MainRect.Height()*0.04,m_MainRect.Width()*0.9,m_MainRect.Height()*0.04+1000));
	
	scaledrect=CRect(m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80+30,m_MainRect.Height()*0.9);
 	m_scale_max.rect=CRect(scaledrect.left,
 		scaledrect.top-15,
 		scaledrect.right,
 		scaledrect.top+15);
 
	m_scale_min.rect=CRect(scaledrect.left,
		scaledrect.bottom-15,
		scaledrect.right,
		scaledrect.bottom+15);

	fullrect=CRect(m_MainRect.Width()*2/3-40-30,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-40-30+30,m_MainRect.Height()*0.9);
	//scaledrect=

	m_full_min.rect=CRect(fullrect.left,
		m_MainRect.Height()*0.9-15,
		fullrect.right,
		m_MainRect.Height()*0.9-15+30);


	m_full_max.rect=CRect(fullrect.left,
		m_MainRect.Height()*0.15-15,
		fullrect.right,
		m_MainRect.Height()*0.15-15+30);


	RedrawWindow();
}

BOOL CColorCtrl::SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient)
{
	CBitmap* m_bitmap;
	m_bitmap=new CBitmap();
	m_bitmap->LoadBitmap(nIDResource);
	if(!m_bitmap->m_hObject)
		return true;
	CRect rect;
	GetClientRect(&rect);
	CDC dc;
	dc.CreateCompatibleDC(pDC);    
	dc.SelectObject(m_bitmap);
	//int bmw, bmh ;
	BITMAP bmap;
	m_bitmap->GetBitmap(&bmap);
	int bmw, bmh ;
	bmw = bmap.bmWidth;
	bmh = bmap.bmHeight;

	pDC->SetStretchBltMode(COLORONCOLOR);
	//pDC->BitBlt(rectclient.left,rectclient.top,rectclient.right,rectclient.bottom,&dc,0,0,SRCCOPY);

	pDC->StretchBlt(rectclient.left,rectclient.top,rectclient.right,rectclient.bottom,&dc,0,0,bmw,bmh,SRCCOPY);


	return TRUE;
}
int CColorCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	//display series images
	//create combobox
	m_BitmapCombo.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST|CBS_OWNERDRAWVARIABLE|CBS_HASSTRINGS,CRect(0,0,0,0),this,1001);

	//m_combox.RedrawWindow();

	vector<const CBitmap *> bitmapList;
	vector<const char *> stringList;
	CBitmap *bitmap; CPalette pPal;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("bwlinear.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Black/white linear"));	
	//delete bitmap;


	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("wblinear.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("White/back linear"));	
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("bwb.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Bkack/white/black"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("wbw.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("White/black/white"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("redtem.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Red temperature"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_redtem.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse red temperature"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("bluetm.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Blue temperature"));
	//	delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_blutemp.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse blue temperature"));
	//	delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("greentemp.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Green temperature"));
	//	delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_greentemp.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse green temperature"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("hotmetl.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Hot mental"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_hotmetal.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse hot mental"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("hotmentalcontor.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Hot mental contour"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_hotmetalcontor.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse hot mental contour"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("hotblue.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Hot Blue"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_hotblue.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse hot Blue"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("hotgreen.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Hot green"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_hotgreen.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse hot green"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("spectrum.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Spectrum"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_spectrum.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse spectrum"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("NIHwhite.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("NIH+ white"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_NIHwhite.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse NIH+ white"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("NIH.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("NIH"));
	//delete bitmap;

	bitmap = new CBitmap;
	VERIFY(LoadBMPImage("inverse_NIH.bmp", bitmap, &pPal));
	bitmapList.push_back(bitmap);
	stringList.push_back(strdup("Inverse NIH"));
	//delete bitmap;

	
	for (int i=0; i<bitmapList.size(); i++)
		m_BitmapCombo.AddBitmap(bitmapList[i],stringList[i]);
	
	m_BitmapCombo.SetCurSel(22);
	OnCbnSelchange();

	return 0;
}
void CColorCtrl::DrawGradient(CBufferDC *pDC, CRect rectClient,double highthrshd, double lowthrshd)
{
	CMemDC1 memDC(pDC,rectClient);
	COLORREF m_clrBkGround=RGB(50,50,50);
	CRect rectFill;
	float fStep;              // How wide is each band?
	CBrush brush;			// Brush to fill in the bar	
	int r, g, b,a;
	float rStep, gStep, bStep;		// Step size for each color

	int nSteps;
	nSteps = 256;	

	// Determine how large each band should be in order to cover the
	// client with nSteps bands (one for every color intensity level)

	//divide 3 parts
	CRect rect0,rect1,rect2;
	rect0=CRect(rectClient.left,
				rectClient.top,
				rectClient.right,
				rectClient.top+fullrect.Height()*(1-highthrshd));
	rect1=CRect(rectClient.left,
				rectClient.top+fullrect.Height()*(1-highthrshd),
				rectClient.right,
				rectClient.bottom-fullrect.Height()*lowthrshd);

	rect2=CRect(rectClient.left,
				rectClient.bottom-fullrect.Height()*lowthrshd,
				rectClient.right,
				rectClient.bottom);

	//color for each rectangle
	fStep = (float)(rect1.Height()) / (float)nSteps;	
	

	//for rect 0
	
	if (rect0.top<rect0.bottom)
	{	
		r=m_rgb0.R[255];
		g=m_rgb0.G[255];
		b=m_rgb0.B[255];

		COLORREF clrtmp=RGB(r,g,b);
		brush.CreateSolidBrush(clrtmp);
		memDC.FillRect(&rect0,&brush);
		brush.DeleteObject();
	}

	//rect 2
	if (rect2.top<rect2.bottom)
	{

		r=m_rgb0.R[0];
		g=m_rgb0.G[0];
		b=m_rgb0.B[0];	
		COLORREF clrtmp=RGB(r,g,b);
		brush.CreateSolidBrush(clrtmp);
		memDC.FillRect(&rect2,&brush);
		brush.DeleteObject();

	}

	//for rect1
	for (int i=0;i<nSteps;i=i+2)
	{
		CRect rectFill;
		rectFill=CRect(rect1.left,rect1.top+(int)((nSteps-i) * fStep),rect1.right,rect1.top+(int)((nSteps-i-2) * fStep));
		r=m_rgb0.R[i];
		g=m_rgb0.G[i];
		b=m_rgb0.B[i];
	
		COLORREF clrtmp=RGB(r,g,b);
		brush.CreateSolidBrush(clrtmp);
		memDC.FillRect(&rectFill,&brush);
		brush.DeleteObject();
	}

}
 void CColorCtrl::OnCbnSelchange()
 {


	 double min1=0;
	 double max1=255;
	
	 nCurrClr=m_BitmapCombo.GetCurSel(); 


	 switch(nCurrClr)
	 {
	 case 0:
		 Color_mode="BW_LINEAR";
		 break;		 
	 case 1:
		 Color_mode="WB_LINEAR";
		 break;	
	 case 2:
		 Color_mode="BWB_LINEAR";
		 break;	
	 case 3:
		 Color_mode="WBW_LINEAR";
		 break;	
	 case 4:
		 Color_mode="RED_TEMP";
		 break;	
	 case 5:
		 Color_mode="INV_RED_TEMP";
		 break;	
	 case 6:
		 Color_mode="BLUE_TEMP";
		 break;	
	 case 7:
		 Color_mode="INV_BLUE_TEMP";
		 break;	
	 case 8:
		 Color_mode="GREEN_TEMP";
		 break;	
	 case 9:
		 Color_mode="INV_GREEN_TEMP";
		 break;	
	 case 10:
		 Color_mode="HOT_METAL";
		 break;	
	 case 11:
		 Color_mode="INV_HOT_METAL";
		 break;	
	 case 12:
		 Color_mode="HOT_METAL_CONTOUR";
		 break;	
	 case 13:
		 Color_mode="INV_HOT_METAL_CONTOUR";
		 break;	
	 case 14:
		 Color_mode="HOT_BLUE";
		 break;	
	 case 15:
		 Color_mode="INV_HOT_BLUE";
		 break;	
	 case 16:
		 Color_mode="HOT_GREEN";
		 break;	
	 case 17:
		 Color_mode="INV_HOT_GREEN";
		 break;	
	 case 18:
		 Color_mode="SPECTRUM";
		 break;	
	 case 19:
		 Color_mode="INV_SPECTRUM";
		 break;	
	 case 20:
		 Color_mode="NIH_WHITE";
		 break;	
	 case 21:
		 Color_mode="INV_NIH_WHITE";
		 break;	
	 case 22:
		 Color_mode="NIH";
		 break;	
	 case 23:
		 Color_mode="INV_NIH";
		 break;	
	 }

 
  		

	 for(int i=0;i<256;i++)
	 {
		 double temp=i;
		 MH_RGB0 rgb;
		 rgb=Float2RGB(temp,Color_mode,min1,max1);			 
		 m_rgb0.R[i]=rgb.R;
		 m_rgb0.G[i]=rgb.G;
		 m_rgb0.B[i]=rgb.B;
	 }
  	

	 CRect rect1=CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9);			
	 RedrawWindow(rect1);

	 rect1=CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9);
	 RedrawWindow(rect1);

	
	 //corlor map

	// if (TypeParent==0)
	// {
		 CClrBk *p1=(CClrBk *)GetParent();	
		 ((CThyroidAna1*)p1->m_pParent)->ROIAna.Clrmap_mode=Color_mode;	

		 ((CThyroidAna1*)p1->m_pParent)->ROIAna.Chck_Redraw_Wnd=TRUE;	

		 ((CThyroidAna1*)p1->m_pParent)->ROIAna.Check_Contrast=TRUE;

		 if (((CThyroidAna1*)p1->m_pParent)->ROIAna.NoPoly>0||((CThyroidAna1*)p1->m_pParent)->ROIAna.NoRoiCir>0||((CThyroidAna1*)p1->m_pParent)->ROIAna.NoRoiRect>0)
		 {
			 if (((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Rect_Pre>=0||((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Cir_Pre>=0||((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Poly_Pre>=0)
			 {
				 ((CThyroidAna1*)p1->m_pParent)->ROIAna.Check_Contrast=FALSE;
			 }

		 }


		 ((CThyroidAna1*)p1->m_pParent)->ROIAna.PlayFrame_Float(((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp,((CThyroidAna1*)p1->m_pParent)->DisGraph.nCols,
			 ((CThyroidAna1*)p1->m_pParent)->DisGraph.nRows,((CThyroidAna1*)p1->m_pParent)->CurrFrame,((CThyroidAna1*)p1->m_pParent)->DisGraph.nBytesP,
			 ((CThyroidAna1*)p1->m_pParent)->m_RectDicom,((CThyroidAna1*)p1->m_pParent)->AngRota);

	// }
		
	 //colormap 
// 	 if (TypeParent==1)
// 	 {
// 		 CClrBk *p1=(CClrBk *)GetParent();	
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Clrmap_mode=Color_mode;	
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Check_Contrast=TRUE;
// 
// 		 if (((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.NoPoly>0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.NoRoiCir>0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.NoRoiRect>0)
// 		 {
// 			 if (((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Vertex_Rect_Pre>=0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Vertex_Cir_Pre>=0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Vertex_Poly_Pre>=0)
// 			 {
// 				 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.Check_Contrast=FALSE;
// 			 }
// 
// 		 }
// 
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.PlayFrame_Float(((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.pDatatmp,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.nCols,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph1.nRows,
// 			 0,1,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_RectDicom,
// 			 0);
// 	 }

// 	 if (TypeParent==2)
// 	 {
// 		 CClrBk *p1=(CClrBk *)GetParent();	
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Clrmap_mode=Color_mode;	
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Check_Contrast=TRUE;
// 
// 		 if (((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.NoPoly>0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.NoRoiCir>0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.NoRoiRect>0)
// 		 {
// 			 if (((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Vertex_Rect_Pre>=0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Vertex_Cir_Pre>=0||((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Vertex_Poly_Pre>=0)
// 			 {
// 				 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.Check_Contrast=FALSE;
// 			 }
// 
// 		 }
// 
// 
// 		 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.PlayFrame_Float(((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.pDatatmp,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.nCols,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_Frame_graph2.nRows,
// 			 0,1,
// 			 ((CImgAnaDetailBG*)p1->m_pParent)->m_RectDicom2,
// 			 0);
// 	 }


 }
 void CColorCtrl::OnLButtonUp(UINT nFlags, CPoint point)
 {
	BOOL FlgCk=FALSE;

	if(FullFlg_Max)
	{
		FlgCk=TRUE;
		FullFlg_Max=FALSE;
	}

	if (FullFlg_Min)
	{
		FlgCk=TRUE;
		FullFlg_Min=FALSE;
	}
	
	if(ScaledFlg_Max)
	{
		ScaledFlg_Max=FALSE;
		max_thrshd_scaled=1;
		min_thrshd_scaled=0;
		m_scale_max.rect=CRect(scaledrect.left,
			scaledrect.top-15,
			scaledrect.right,
			scaledrect.top+15);

		m_scale_min.rect=CRect(scaledrect.left,
			scaledrect.bottom-15,
			scaledrect.right,
			scaledrect.bottom+15);

		RedrawWindow(CRect(scaledrect.left,scaledrect.top-15,scaledrect.right,scaledrect.bottom+15));

		//draw line
		RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));

		CRect rect1=CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9);
		RedrawWindow(rect1);

		//applied threshold
		FlgCk=TRUE;

	}

	if (ScaledFlg_Min)
	{
		ScaledFlg_Min=FALSE;
		max_thrshd_scaled=1;
		min_thrshd_scaled=0;
		m_scale_max.rect=CRect(scaledrect.left,
			scaledrect.top-15,
			scaledrect.right,
			scaledrect.top+15);

		m_scale_min.rect=CRect(scaledrect.left,
			scaledrect.bottom-15,
			scaledrect.right,
			scaledrect.bottom+15);

		RedrawWindow(CRect(scaledrect.left,scaledrect.top-15,scaledrect.right,scaledrect.bottom+15));

		//draw line
		RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));

		CRect rect1=CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9);
		RedrawWindow(rect1);
		
		//applied threshold
		FlgCk=TRUE;
	}

	//applied threshold
	if (FlgCk==TRUE)
	{
		//if (TypeParent==0)
		{
			CClrBk *p1=(CClrBk *)GetParent();	
			long nlength=((CThyroidAna1*)p1->m_pParent)->DisGraph.nLength;

			double max1=0;
			for (int i=0;i<nlength;i++)
			{
				if (((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp1[i]>max1)
				{
					max1=((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp1[i];
				}

			}


			double low1=min_thrshd_full/3*max1/*double(((CThyroidAna1*)p1->m_pParent)->DisGraph.nMaxCnt)*/;
			double high1=max_thrshd_full*max1/*double(((CThyroidAna1*)p1->m_pParent)->DisGraph.nMaxCnt)*/;


			for (int i=0;i<nlength;i++)
			{
				unsigned short  temp1=((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp1[i];
				if (temp1>high1)
				{
					((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp[i]=high1;
				}

				else if (temp1<low1)
				{
					((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp[i]=0;
				}
				else
				{
					((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp[i]=temp1;

				}

			}


			//((CThyroidAna1*)p1->m_pParent)->LoadDICOM(0);
			((CThyroidAna1*)p1->m_pParent)->ROIAna.Clrmap_mode=Color_mode;	

			((CThyroidAna1*)p1->m_pParent)->ROIAna.Chck_Redraw_Wnd=TRUE;	

			((CThyroidAna1*)p1->m_pParent)->ROIAna.Check_Contrast=TRUE;

			if (((CThyroidAna1*)p1->m_pParent)->ROIAna.NoPoly>0||((CThyroidAna1*)p1->m_pParent)->ROIAna.NoRoiCir>0||((CThyroidAna1*)p1->m_pParent)->ROIAna.NoRoiRect>0)
			{
				if (((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Rect_Pre>=0||((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Cir_Pre>=0||((CThyroidAna1*)p1->m_pParent)->ROIAna.Vertex_Poly_Pre>=0)
				{
					((CThyroidAna1*)p1->m_pParent)->ROIAna.Check_Contrast=FALSE;
				}

			}


			((CThyroidAna1*)p1->m_pParent)->ROIAna.PlayFrame_Float(((CThyroidAna1*)p1->m_pParent)->DisGraph.pDataTemp,((CThyroidAna1*)p1->m_pParent)->DisGraph.nCols,
				((CThyroidAna1*)p1->m_pParent)->DisGraph.nRows,((CThyroidAna1*)p1->m_pParent)->CurrFrame,((CThyroidAna1*)p1->m_pParent)->DisGraph.nBytesP,
				((CThyroidAna1*)p1->m_pParent)->m_RectDicom,((CThyroidAna1*)p1->m_pParent)->AngRota);
		}


	
	}

	


	
	  CWnd::OnLButtonUp(nFlags, point);

 }
 void CColorCtrl::OnLButtonDown(UINT nFlags, CPoint point)
 {
	 // TODO: Add your message handler code here and/or call default

	 if (m_full_max.rect.PtInRect(point))	 FullFlg_Max=TRUE;
	

	 if (m_full_min.rect.PtInRect(point)) FullFlg_Min=TRUE;

	 if (m_scale_max.rect.PtInRect(point))	ScaledFlg_Max=TRUE;
	
	 if (m_scale_min.rect.PtInRect(point))	ScaledFlg_Min=TRUE;



	 CWnd::OnLButtonDown(nFlags, point);
 }
 void CColorCtrl::OnMouseMove(UINT nFlags, CPoint point)
 {
	 FullCtrl(point);

	 ScaledCtrl(point);
	 CWnd::OnMouseMove(nFlags, point);
 }
 void CColorCtrl::FullCtrl(CPoint point)
 {
	 if (m_full_max.rect.bottom<m_full_min.rect.top)
	 {
		 if (FullFlg_Max==TRUE)
		 {
			 if(point.x>=fullrect.left&&point.x<=fullrect.right&&point.y>=fullrect.top&&point.y<=fullrect.bottom)
			 {
				 if(point.y+20<m_full_min.rect.top)
				 {
					m_full_max.rect=CRect(fullrect.left,point.y-15,fullrect.right,point.y+15);
					max_thrshd_full=1-abs(point.y-fullrect.top)/double(fullrect.Height());
					RedrawWindow(CRect(fullrect.left,fullrect.top-15,fullrect.right,fullrect.bottom+15));
					//draw line
					RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));

					//DrawGradient(&dc,
					CRect rect1=CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9);			
					RedrawWindow(rect1);	
				}
			 }
		 }

		 //for min control of full
		 if (FullFlg_Min==TRUE)
		 {
			 if(point.x>=fullrect.left&&point.x<=fullrect.right&&point.y>=fullrect.top&&point.y<=fullrect.bottom)
			 {
				 if(point.y-20>m_full_max.rect.bottom)
				 {
					m_full_min.rect=CRect(fullrect.left,point.y-15,fullrect.right,point.y+15);
					min_thrshd_full=abs(point.y-fullrect.bottom)/double(fullrect.Height());
					RedrawWindow(CRect(fullrect.left,fullrect.top-15,fullrect.right,fullrect.bottom+15));

					//draw line
					RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));
					
					//DrawGradient(&dc,
					CRect rect1=CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9);			
					RedrawWindow(rect1);
				}
			 }

		 }

	 }
 }

 void CColorCtrl::ScaledCtrl(CPoint point)
 {
	 if (m_scale_max.rect.bottom<m_scale_min.rect.top)
	 {
		if (ScaledFlg_Max==TRUE)
		{
			if(point.x>=scaledrect.left&point.x<=scaledrect.right&&point.y>=scaledrect.top&&point.y<=scaledrect.bottom)
			{
				if(point.y+20<m_scale_min.rect.top)
				{
					m_scale_max.rect=CRect(scaledrect.left,point.y-15,scaledrect.right,point.y+15);
		
					max_thrshd_scaled_pre=max_thrshd_scaled;
					max_thrshd_scaled=1-abs(point.y-scaledrect.top)/double(scaledrect.Height());

					RedrawWindow(CRect(scaledrect.left,scaledrect.top-15,scaledrect.right,scaledrect.bottom+15));

					//draw line
					RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));

					//DrawGradient(&dc,
					CRect rect1=CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9);
					RedrawWindow(rect1);


					float tmp=0.01;
					//moving
					if (max_thrshd_scaled<=max_thrshd_scaled_pre)
					{
						max_thrshd_full=max_thrshd_full-tmp;
					}
					else max_thrshd_full=max_thrshd_full+tmp;
					
 					if (max_thrshd_full<=0) max_thrshd_full=0;
 					if (max_thrshd_full>1) max_thrshd_full=1;

					if (max_thrshd_full>0.1)
					{ 
						if(m_full_max.rect.bottom+20<m_full_min.rect.top)
						{	
 							m_full_max.rect.top=(1-max_thrshd_full)*double(fullrect.Height())+fullrect.top-15;
 							m_full_max.rect.bottom=m_full_max.rect.top+30;				
 							RedrawWindow(CRect(fullrect.left,fullrect.top-15,fullrect.right,fullrect.bottom+15));
						
							//DrawGradient(&dc,
							rect1=CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9);			
							RedrawWindow(rect1);
						}
					}

				}
			}
		}

		//scaled min
		if (ScaledFlg_Min==TRUE)
		{
			if(point.x>=scaledrect.left&&point.x<=scaledrect.right&&point.y>=scaledrect.top&&point.y<=scaledrect.bottom)
			{
				if(point.y-20>m_scale_max.rect.bottom)
				{
					m_scale_min.rect=CRect(scaledrect.left,point.y-15,scaledrect.right,point.y+15);

					min_thrshd_scaled_pre=min_thrshd_scaled;

					min_thrshd_scaled=abs(point.y-scaledrect.bottom)/double(scaledrect.Height());

					RedrawWindow(CRect(scaledrect.left,scaledrect.top-15,scaledrect.right,scaledrect.bottom+15));

					//draw line
					RedrawWindow(CRect(m_MainRect.Width()*2/3-10,fullrect.top,m_MainRect.Width()*2/3+50,fullrect.bottom+15));
					
					//DrawGradient(&dc,
					CRect rect1=CRect(m_MainRect.Width()*2/3+50,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3+80,m_MainRect.Height()*0.9);
					RedrawWindow(rect1);


 					float tmp=0.01;
 					//moving
 					if (min_thrshd_scaled>=min_thrshd_scaled_pre)
 					{
 						min_thrshd_full=min_thrshd_full+tmp;
 					}
 					else min_thrshd_full=min_thrshd_full-tmp;
 
 					if (min_thrshd_full<=0) min_thrshd_full=0;
 					if (min_thrshd_full>1) min_thrshd_full=1;
 
 					if (min_thrshd_full<0.9)
 					{

						if(m_full_min.rect.top-20>m_full_max.rect.bottom)
						{
						//min_thrshd_full=abs(point.y-fullrect.bottom)/double(fullrect.Height());

 							m_full_min.rect.top=fullrect.bottom-min_thrshd_full*double(fullrect.Height())-15;
 							m_full_min.rect.bottom=m_full_min.rect.top+30;				
 							RedrawWindow(CRect(fullrect.left,fullrect.top-15,fullrect.right,fullrect.bottom+15));
	 
 							//DrawGradient(&dc,
 							rect1=CRect(m_MainRect.Width()*2/3-40,m_MainRect.Height()*0.15,m_MainRect.Width()*2/3-10,m_MainRect.Height()*0.9);			
 							RedrawWindow(rect1);
						}
 					}


				}
			}

		}
	}
 }
 void CColorCtrl::OnMove(int x, int y)
 {
	 CWnd::OnMove(x, y);
	 tempRect.left = x;
	 tempRect.top = y;
	 // TODO: Add your message handler code here
 }