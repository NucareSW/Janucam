// ImgAnaDetailBG.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ImgAnaDetailBG.h"


// CImgAnaDetailBG

IMPLEMENT_DYNAMIC(CImgAnaDetailBG, CWnd)

CImgAnaDetailBG::CImgAnaDetailBG()
{
	m_btn_cancel1.IsMouse_on= false;
	m_btn_cancel1.IsMouse_Clicked= false;
	m_btn_cancel1.Img_bg = GetPngResource(IDB_BTN_DELETE_ROI);
	m_btn_cancel1.Img_Mouse_On = GetPngResource(IDB_BTN_DELETE_ROI_ON);
	m_btn_cancel1.Img_now = m_btn_cancel1.Img_bg;
	//m_btn_edit.rect = CRect(20, 10 , Image(m_btn_edit.Img_now).GetWidth()+20, Image(m_btn_edit.Img_now).GetHeight()+10);


	m_btn_save1.IsMouse_on= false;
	m_btn_save1.IsMouse_Clicked= false;
	m_btn_save1.Img_bg = GetPngResource(IDB_BTN_OPEN_IMAGE);
	m_btn_save1.Img_Mouse_On = GetPngResource(IDB_BTN_OPEN_IMAGE_ON);
	m_btn_save1.Img_now = m_btn_save1.Img_bg;

	m_btn_reset1.IsMouse_on= false;
	m_btn_reset1.IsMouse_Clicked= false;
	m_btn_reset1.Img_bg = GetPngResource(IDB_BTN_RESET_ROI);
	m_btn_reset1.Img_Mouse_On = GetPngResource(IDB_BTN_RESET_ROI_ON);
	m_btn_reset1.Img_now = m_btn_reset1.Img_bg;

	m_btn_save_roi1.IsMouse_on= false;
	m_btn_save_roi1.IsMouse_Clicked= false;
	m_btn_save_roi1.Img_bg = GetPngResource(IDB_BTN_SAVE_ROI);
	m_btn_save_roi1.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_ROI_ON);
	m_btn_save_roi1.Img_now = m_btn_save_roi1.Img_bg;

	m_btn_load_roi1.IsMouse_on= false;
	m_btn_load_roi1.IsMouse_Clicked= false;
	m_btn_load_roi1.Img_bg = GetPngResource(IDB_BTN_LOAD_ROI);
	m_btn_load_roi1.Img_Mouse_On = GetPngResource(IDB_BTN_LOAD_ROI_ON);
	m_btn_load_roi1.Img_now = m_btn_load_roi1.Img_bg;

	m_btn_load_roi2.IsMouse_on= false;
	m_btn_load_roi2.IsMouse_Clicked= false;
	m_btn_load_roi2.Img_bg = GetPngResource(IDB_BTN_LOAD_ROI);
	m_btn_load_roi2.Img_Mouse_On = GetPngResource(IDB_BTN_LOAD_ROI_ON);
	m_btn_load_roi2.Img_now = m_btn_load_roi2.Img_bg;


	m_btn_rect1.IsMouse_on= false;
	m_btn_rect1.IsMouse_Clicked= false;
	m_btn_rect1.Img_bg = GetPngResource(IDB_BTN_RECT);
	m_btn_rect1.Img_Mouse_On = GetPngResource(IDB_BTN_RECT_ON);
	m_btn_rect1.Img_now = m_btn_rect1.Img_bg;

	m_btn_cir1.IsMouse_on= false;
	m_btn_cir1.IsMouse_Clicked= false;
	m_btn_cir1.Img_bg = GetPngResource(IDB_BTN_CIRCLE);
	m_btn_cir1.Img_Mouse_On = GetPngResource(IDB_BTN_CIRCLE_ON);
	m_btn_cir1.Img_now = m_btn_cir1.Img_bg;

	m_btn_polystart1.IsMouse_on= false;
	m_btn_polystart1.IsMouse_Clicked= false;
	m_btn_polystart1.Img_bg = GetPngResource(IDB_BTN_POLY);
	m_btn_polystart1.Img_Mouse_On = GetPngResource(IDB_BTN_POLY_ON);
	m_btn_polystart1.Img_now = m_btn_polystart1.Img_bg;


	m_btn_cancel2.IsMouse_on= false;
	m_btn_cancel2.IsMouse_Clicked= false;
	m_btn_cancel2.Img_bg = GetPngResource(IDB_BTN_DELETE_ROI);
	m_btn_cancel2.Img_Mouse_On = GetPngResource(IDB_BTN_DELETE_ROI_ON);
	m_btn_cancel2.Img_now = m_btn_cancel2.Img_bg;


	//m_btn_edit.rect = CRect(20, 10 , Image(m_btn_edit.Img_now).GetWidth()+20, Image(m_btn_edit.Img_now).GetHeight()+10);


	m_btn_save2.IsMouse_on= false;
	m_btn_save2.IsMouse_Clicked= false;
	m_btn_save2.Img_bg = GetPngResource(IDB_BTN_OPEN_IMAGE);
	m_btn_save2.Img_Mouse_On = GetPngResource(IDB_BTN_OPEN_IMAGE_ON);
	m_btn_save2.Img_now = m_btn_save2.Img_bg;


	m_btn_reset2.IsMouse_on= false;
	m_btn_reset2.IsMouse_Clicked= false;
	m_btn_reset2.Img_bg = GetPngResource(IDB_BTN_RESET_ROI);
	m_btn_reset2.Img_Mouse_On = GetPngResource(IDB_BTN_RESET_ROI_ON);
	m_btn_reset2.Img_now = m_btn_reset2.Img_bg;

	m_btn_save_roi2.IsMouse_on= false;
	m_btn_save_roi2.IsMouse_Clicked= false;
	m_btn_save_roi2.Img_bg = GetPngResource(IDB_BTN_SAVE_ROI);
	m_btn_save_roi2.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_ROI_ON);
	m_btn_save_roi2.Img_now = m_btn_save_roi2.Img_bg;


	m_btn_rect2.IsMouse_on= false;
	m_btn_rect2.IsMouse_Clicked= false;
	m_btn_rect2.Img_bg = GetPngResource(IDB_BTN_RECT);
	m_btn_rect2.Img_Mouse_On = GetPngResource(IDB_BTN_RECT_ON);
	m_btn_rect2.Img_now = m_btn_rect2.Img_bg;

	m_btn_cir2.IsMouse_on= false;
	m_btn_cir2.IsMouse_Clicked= false;
	m_btn_cir2.Img_bg = GetPngResource(IDB_BTN_CIRCLE);
	m_btn_cir2.Img_Mouse_On = GetPngResource(IDB_BTN_CIRCLE_ON);
	m_btn_cir2.Img_now = m_btn_cir2.Img_bg;


	m_btn_polystart2.IsMouse_on= false;
	m_btn_polystart2.IsMouse_Clicked= false;
	m_btn_polystart2.Img_bg = GetPngResource(IDB_BTN_POLY);
	m_btn_polystart2.Img_Mouse_On = GetPngResource(IDB_BTN_POLY_ON);
	m_btn_polystart2.Img_now = m_btn_polystart2.Img_bg;


	m_btn_print.IsMouse_on= false;
	m_btn_print.IsMouse_Clicked= false;
	m_btn_print.Img_bg = GetPngResource(IDB_BTN_PRINT);
	m_btn_print.Img_Mouse_On = GetPngResource(IDB_BTN_PRINT_ON);
	m_btn_print.Img_now = m_btn_print.Img_bg;

	m_btn_bg_cnt1.IsMouse_on= false;
	m_btn_bg_cnt1.IsMouse_Clicked= false;
	m_btn_bg_cnt1.Img_bg = GetPngResource(IDB_BTN_GET_BG);
	m_btn_bg_cnt1.Img_Mouse_On = GetPngResource(IDB_BTN_GET_BG_ON);
	m_btn_bg_cnt1.Img_now = m_btn_bg_cnt1.Img_bg;

	m_btn_bg_cnt2.IsMouse_on= false;
	m_btn_bg_cnt2.IsMouse_Clicked= false;
	m_btn_bg_cnt2.Img_bg = GetPngResource(IDB_BTN_GET_BG);
	m_btn_bg_cnt2.Img_Mouse_On = GetPngResource(IDB_BTN_GET_BG_ON);
	m_btn_bg_cnt2.Img_now = m_btn_bg_cnt2.Img_bg;

	m_zoom_in.IsMouse_on= false;
	m_zoom_in.IsMouse_Clicked= false;
	m_zoom_in.Img_bg = GetPngResource(IDB_GRAY_IN);
	m_zoom_in.Img_now = m_zoom_in.Img_bg;

	m_zoom_out.IsMouse_on= false;
	m_zoom_out.IsMouse_Clicked= false;
	m_zoom_out.Img_bg = GetPngResource(IDB_GRAY_OUT);
	m_zoom_out.Img_now = m_zoom_out.Img_bg;

	m_zoom_ctrl.IsMouse_on= false;
	m_zoom_ctrl.IsMouse_Clicked= false;
	m_zoom_ctrl.Img_bg = GetPngResource(IDB_ZOOM_CTRL);
	m_zoom_ctrl.Img_now = m_zoom_ctrl.Img_bg;

	// 
	// 	m_zoom_in.IsMouse_on= false;
	// 	m_zoom_in.IsMouse_Clicked= false;
	// 	m_zoom_in.Img_bg = GetPngResource(IDB_ZOOM_IN);
	// 	m_zoom_in.Img_now = m_zoom_in.Img_bg;
	// 
	// 	m_zoom_out.IsMouse_on= false;
	// 	m_zoom_out.IsMouse_Clicked= false;
	// 	m_zoom_out.Img_bg = GetPngResource(IDB_ZOOM_OUT);
	// 	m_zoom_out.Img_now = m_zoom_out.Img_bg;
	// 
	// 	m_zoom_ctrl.IsMouse_on= false;
	// 	m_zoom_ctrl.IsMouse_Clicked= false;
	// 	m_zoom_ctrl.Img_bg = GetPngResource(IDB_ZOOM_CTRL);
	// 	m_zoom_ctrl.Img_now = m_zoom_ctrl.Img_bg;

	m_img_ZoomIcon = GetPngResource(IDB_ICON_ZOOM);

	//m_img_GrayIcon = GetPngResource(IDB_ICON_GRAY);



	m_zoom_in2.IsMouse_on= false;
	m_zoom_in2.IsMouse_Clicked= false;
	m_zoom_in2.Img_bg = GetPngResource(IDB_GRAY_IN);
	m_zoom_in2.Img_now = m_zoom_in2.Img_bg;

	m_zoom_out2.IsMouse_on= false;
	m_zoom_out2.IsMouse_Clicked= false;
	m_zoom_out2.Img_bg = GetPngResource(IDB_GRAY_OUT);
	m_zoom_out2.Img_now = m_zoom_out2.Img_bg;

	m_zoom_ctrl2.IsMouse_on= false;
	m_zoom_ctrl2.IsMouse_Clicked= false;
	m_zoom_ctrl2.Img_bg = GetPngResource(IDB_ZOOM_CTRL);
	m_zoom_ctrl2.Img_now = m_zoom_ctrl2.Img_bg;

	m_img_ZoomIcon2 = GetPngResource(IDB_ICON_ZOOM);



	// 	Mou_Drag_Gray_Ctrl=FALSE;
	// 
	// 	Mou_Drag_Gray_Ctrl2=FALSE;

	Mou_Drag_Zoo_Ctrl=FALSE;
	Mou_Drag_Zoo_Ctrl2=FALSE;

	//add colormap, Gaussian smoothing
	m_btn_clr_map.IsMouse_on= false;
	m_btn_clr_map.IsMouse_Clicked= false;
	m_btn_clr_map.Img_bg = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map.Img_Mouse_On = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map.Img_now = m_btn_clr_map.Img_bg;
	//m_btn_clr_map.rect = CRect(110, 10 , Image(m_btn_clr_map.Img_now).GetWidth()+110, Image(m_btn_Add.Img_now).GetHeight()+10);

	m_btn_filters.IsMouse_on= false;
	m_btn_filters.IsMouse_Clicked= false;
	m_btn_filters.Img_bg = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters.Img_Mouse_On = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters.Img_now = m_btn_filters.Img_bg;


	m_btn_save_jpeg1.IsMouse_on= false;
	m_btn_save_jpeg1.IsMouse_Clicked= false;
	m_btn_save_jpeg1.Img_bg = GetPngResource(IDB_SAVE_JPEG1);
	m_btn_save_jpeg1.Img_Mouse_On = GetPngResource(IDB_SAVE_JPEG1_ON);
	m_btn_save_jpeg1.Img_now = m_btn_save_jpeg1.Img_bg;


	m_btn_clr_map2.IsMouse_on= false;
	m_btn_clr_map2.IsMouse_Clicked= false;
	m_btn_clr_map2.Img_bg = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map2.Img_Mouse_On = GetPngResource(IDB_BTN_COLOR);
	m_btn_clr_map2.Img_now = m_btn_clr_map2.Img_bg;
	//m_btn_clr_map.rect = CRect(110, 10 , Image(m_btn_clr_map.Img_now).GetWidth()+110, Image(m_btn_Add.Img_now).GetHeight()+10);

	m_btn_filters2.IsMouse_on= false;
	m_btn_filters2.IsMouse_Clicked= false;
	m_btn_filters2.Img_bg = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters2.Img_Mouse_On = GetPngResource(IDB_BTN_FILTER);
	m_btn_filters2.Img_now = m_btn_filters2.Img_bg;


	m_btn_save_jpeg2.IsMouse_on= false;
	m_btn_save_jpeg2.IsMouse_Clicked= false;
	m_btn_save_jpeg2.Img_bg = GetPngResource(IDB_SAVE_JPEG1);
	m_btn_save_jpeg2.Img_Mouse_On = GetPngResource(IDB_SAVE_JPEG1_ON);
	m_btn_save_jpeg2.Img_now = m_btn_save_jpeg2.Img_bg;




	MaxZoo=500;//maximum and minimum size=500%
	MinZoo=10;

	PerCap="100%";
	Percnt=100;

	PerCap2="100%";
	Percnt2=100;

	m_bg_cnt=0;
	Mode_Frm=0;
	m_bg_cnt2=0;

	m_bg_cnt_flg1=FALSE;
	m_bg_cnt_flg2=FALSE;

	GrayIndx=0;

	CString dir2;
	FILE *f1;
	f1=fopen("DBDir.txt","r");
	char buf2;

	while(!feof(f1))
	{

		fscanf(f1,"%c",&buf2);
		if(feof(f1))break;
		dir2=dir2+buf2;
	}

	fclose(f1);

	DBdir=dir2.Left(dir2.GetLength());


	TotalCnt_roi1=0;
	Totalpixel_roi1=0;
	Max_roi1=0;
	Min_roi1=0;
	Avg_roi1=0;
	Var_roi1=0;
	Std_roi1=0;
	Median_roi1=0;
	Size_roi1=0;

	TotalCnt_roi2=0;
	Totalpixel_roi2=0;
	Max_roi2=0;
	Min_roi2=0;
	Avg_roi2=0;
	Var_roi2=0;
	Std_roi2=0;
	Median_roi2=0;
	Size_roi2=0;

	COPY_FLG=FALSE;


	m_dual_play=TRUE;

	m_pmodeless=NULL;
	m_pmodeless2=NULL;

	Pre_Filter=0;
	Curr_Filter=0;

	Pre_Filter2=0;
	Curr_Filter2=0;


}

CImgAnaDetailBG::~CImgAnaDetailBG()
{
	if (m_pmodeless)
	{
		delete [] m_pmodeless;
	}

	if (m_pmodeless2)
	{
		delete [] m_pmodeless2;
	}
	// 	delete [] RectROI_chck;
	// 	delete [] CirROI_chck;
	// 	delete [] PolyROI_chck;
	// 
	// 	delete [] Rect_Color;
	// 	delete [] Cir_Color;
	// 	delete [] Poly_Color;
	// 
	// 	delete []RectROI_Cnt;		
	// 	delete []RectROI_Pixel;		
	// 	delete []CirROI_Cnt;		
	// 	delete []CirROI_Pixel;		
	// 	delete []PolyROI_Cnt;		
	// 	delete []PolyROI_Pixel;	
	// 
	// 
	// 	delete [] RectROI_chck2;
	// 	delete [] CirROI_chck2;
	// 	delete [] PolyROI_chck2;
	// 
	// 	delete [] Rect_Color2;
	// 	delete [] Cir_Color2;
	// 	delete [] Poly_Color2;
	// 
	// 	delete []RectROI_Cnt2;		
	// 	delete []RectROI_Pixel2;		
	// 	delete []CirROI_Cnt2;		
	// 	delete []CirROI_Pixel2;		
	// 	delete []PolyROI_Cnt2;		
	// 	delete []PolyROI_Pixel2;	

}


BEGIN_MESSAGE_MAP(CImgAnaDetailBG, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()	
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(1003, &CImgAnaDetailBG::OnBnDet1)
	ON_BN_CLICKED(1004, &CImgAnaDetailBG::OnBnDet2)
	ON_COMMAND(IDB_MENU_GAUSS1,&CImgAnaDetailBG::Gauss_Filter)	
	ON_COMMAND(IDB_MENU_MED1,&CImgAnaDetailBG::Median_Filter)
	ON_COMMAND(IDB_MENU_MEAN1,&CImgAnaDetailBG::Mean_Filter)
	ON_COMMAND(IDB_MENU_MAX1,&CImgAnaDetailBG::Max_Filter)
	ON_COMMAND(IDB_MENU_MIN1,&CImgAnaDetailBG::Min_Filter)
	ON_COMMAND(IDB_MENU_GAUSS2,&CImgAnaDetailBG::Gauss_Filter2)	
	ON_COMMAND(IDB_MENU_MED2,&CImgAnaDetailBG::Median_Filter2)
	ON_COMMAND(IDB_MENU_MEAN2,&CImgAnaDetailBG::Mean_Filter2)
	ON_COMMAND(IDB_MENU_MAX2,&CImgAnaDetailBG::Max_Filter2)
	ON_COMMAND(IDB_MENU_MIN2,&CImgAnaDetailBG::Min_Filter2)
	ON_COMMAND(IDR_MENU_FILTER_NONE1,&CImgAnaDetailBG::None_Filter)
	ON_COMMAND(IDR_MENU_FILTER_NONE2,&CImgAnaDetailBG::None_Filter2)
END_MESSAGE_MAP()



// CImgAnaDetailBG message handlers

void CImgAnaDetailBG::OnPaint()
{
	if (m_dual_play==TRUE)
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

		Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);


		text_infor.Format(_T("%s"),_T("Dual Display"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.left+5+15+5, m_MainRect.top+5),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Single Display"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.left+5+15+5, m_MainRect.top+5+15+10),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Frame 1"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.Width()*0.2, m_MainRect.top+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		// 		text_infor.Format(_T("%s"),_T("Brightness"));
		// 		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_gray_in.rect.right+m_gray_out.rect.left)/2-text_infor.GetLength(), m_gray_in.rect.top-20),&SolidBrush(Color(220,220,220))); 
		// 		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Zoom"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_zoom_in.rect.right+m_zoom_out.rect.left)/2-text_infor.GetLength(), m_zoom_in.rect.top-20),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Frame 2"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.Width()*0.725, m_MainRect.top+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Zoom"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_zoom_in2.rect.right+m_zoom_out2.rect.left)/2-text_infor.GetLength(), m_zoom_in2.rect.top-20),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		CString str;
		if (m_Frame_graph1.nFrame1>=0)
		{
			str="Date Acq.: "+m_Frame_graph1.m_acq_date+"  "+m_Frame_graph1.TimeFrame;
			//str=str+"      "+m_Frame_graph1.TimeFrame;
		}
		else 
		{
			str="Date Acq.:                 ";
			str=str+" Frame:                ";
			str=str+"Time:                  ";

		}


		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+10),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		//grap 2
		if (m_Frame_graph2.nFrame1>=0)
		{
			str="Date Acq.: "+m_Frame_graph2.m_acq_date+"  "+m_Frame_graph2.TimeFrame;
			//str=str+"      "+m_Frame_graph1.TimeFrame;
		}
		else 
		{
			str="Date Acq.:                 ";
			str=str+"Frame:                 ";
			str=str+"Time:                  ";

		}

		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+10),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		//Background
		str.Format("%.2f",m_bg_cnt);
		str ="BG count: "+str;
		str=str+"( average of array 10x10 pixel)";
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",m_bg_cnt2);
		str ="BG count: "+str;
		str=str+"( average of array 10x10 pixel)";
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		//Draw ROI information of Frame1
		text_infor.Format(_T("%s"),_T("ROI Information"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_RectFrame1.left, m_RectFrame1.bottom+70),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",TotalCnt_roi1);
		str ="Total Counts: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+100),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Totalpixel_roi1);
		str ="Total Pixels: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+120),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Max_roi1);
		str ="Maximum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+140),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Min_roi1);
		str ="Minimum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+160),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Avg_roi1);
		str ="Average : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+180),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Var_roi1);
		str ="Variance : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left+m_RectFrame1.Width()/2, m_RectFrame1.bottom+100),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Std_roi1);
		str ="Standard Deviation : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left+m_RectFrame1.Width()/2, m_RectFrame1.bottom+120),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Median_roi1);
		str ="Median : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left+m_RectFrame1.Width()/2, m_RectFrame1.bottom+140),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",Size_roi1);
		str ="Size(mm2): "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left+m_RectFrame1.Width()/2, m_RectFrame1.bottom+160),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();



		//Draw ROI information of Frame2
		text_infor.Format(_T("%s"),_T("ROI Information"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_RectFrame2.left, m_RectFrame2.bottom+70),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",TotalCnt_roi2);
		str ="Total Counts: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+100),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Totalpixel_roi2);
		str ="Total Pixels: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+120),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Max_roi2);
		str ="Maximum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+140),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Min_roi2);
		str ="Minimum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+160),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Avg_roi2);
		str ="Average : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left, m_RectFrame2.bottom+180),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Var_roi2);
		str ="Variance : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left+m_RectFrame2.Width()/2, m_RectFrame2.bottom+100),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Std_roi2);
		str ="Standard Deviation : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left+m_RectFrame2.Width()/2, m_RectFrame2.bottom+120),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Median_roi2);
		str ="Median : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left+m_RectFrame2.Width()/2, m_RectFrame2.bottom+140),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",Size_roi2);
		str ="Size(mm2): "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame2.left+m_RectFrame2.Width()/2, m_RectFrame2.bottom+160),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		//button
		_G->DrawImage(&Image(m_btn_cancel1.Img_now),m_btn_cancel1.rect.left,m_btn_cancel1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save1.Img_now),m_btn_save1.rect.left,m_btn_save1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_reset1.Img_now),m_btn_reset1.rect.left,m_btn_reset1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save_roi1.Img_now),m_btn_save_roi1.rect.left,m_btn_save_roi1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_rect1.Img_now),m_btn_rect1.rect.left,m_btn_rect1.rect.top,m_btn_rect1.rect.Width(),m_btn_rect1.rect.Height());

		_G->DrawImage(&Image(m_btn_cir1.Img_now),m_btn_cir1.rect.left,m_btn_cir1.rect.top,m_btn_cir1.rect.Width(),m_btn_cir1.rect.Height());

		_G->DrawImage(&Image(m_btn_polystart1.Img_now),m_btn_polystart1.rect.left,m_btn_polystart1.rect.top,m_btn_polystart1.rect.Width(),m_btn_polystart1.rect.Height());


		//button
		_G->DrawImage(&Image(m_btn_cancel2.Img_now),m_btn_cancel2.rect.left,m_btn_cancel2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save2.Img_now),m_btn_save2.rect.left,m_btn_save2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_reset2.Img_now),m_btn_reset2.rect.left,m_btn_reset2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save_roi2.Img_now),m_btn_save_roi2.rect.left,m_btn_save_roi2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_load_roi1.Img_now),m_btn_load_roi1.rect.left,m_btn_load_roi1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_load_roi2.Img_now),m_btn_load_roi2.rect.left,m_btn_load_roi2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_rect2.Img_now),m_btn_rect2.rect.left,m_btn_rect2.rect.top,m_btn_rect2.rect.Width(),m_btn_rect2.rect.Height());

		_G->DrawImage(&Image(m_btn_cir2.Img_now),m_btn_cir2.rect.left,m_btn_cir2.rect.top,m_btn_cir2.rect.Width(),m_btn_cir2.rect.Height());

		_G->DrawImage(&Image(m_btn_polystart2.Img_now),m_btn_polystart2.rect.left,m_btn_polystart2.rect.top,m_btn_polystart2.rect.Width(),m_btn_polystart2.rect.Height());

		//gray 
		_G->DrawImage(&Image(m_img_ZoomIcon), m_zoom_in.rect.left+5, m_zoom_in.rect.top-20, 15, 15);
		_G->DrawLine(&Pen(Color(60,60,60)),m_zoom_in.rect.right,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2),m_zoom_out.rect.left,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2));
		_G->DrawImage(&Image(m_zoom_in.Img_now),m_zoom_in.rect.left,m_zoom_in.rect.top,m_zoom_in.rect.Width(),m_zoom_in.rect.Height());
		_G->DrawImage(&Image(m_zoom_out.Img_now),m_zoom_out.rect.left,m_zoom_out.rect.top,m_zoom_out.rect.Width(),m_zoom_out.rect.Height());
		_G->DrawImage(&Image(m_zoom_ctrl.Img_now),m_zoom_ctrl.rect.left,m_zoom_ctrl.rect.top,m_zoom_ctrl.rect.Width(),m_zoom_ctrl.rect.Height());


		//colormap and filter
		//color map button
		_G->DrawImage(&Image(m_btn_clr_map.Img_now),m_btn_clr_map.rect.left,m_btn_clr_map.rect.top,m_btn_clr_map.rect.Width(),m_btn_clr_map.rect.Height());	 

		//filters button
		_G->DrawImage(&Image(m_btn_filters.Img_now),m_btn_filters.rect.left,m_btn_filters.rect.top,m_btn_filters.rect.Width(),m_btn_filters.rect.Height());	 

		//SAVE Jpeg
		_G->DrawImage(&Image(m_btn_save_jpeg1.Img_now),m_btn_save_jpeg1.rect.left,m_btn_save_jpeg1.rect.top,35,35);





		//gray frame 2

		_G->DrawImage(&Image(m_img_ZoomIcon2), m_zoom_in2.rect.left+5, m_zoom_in2.rect.top-20, 15, 15);
		_G->DrawLine(&Pen(Color(60,60,60)),m_zoom_in2.rect.right,m_zoom_in2.rect.top+(m_zoom_in2.rect.Height()/2),m_zoom_out2.rect.left,m_zoom_in2.rect.top+(m_zoom_in2.rect.Height()/2));
		_G->DrawImage(&Image(m_zoom_in2.Img_now),m_zoom_in2.rect.left,m_zoom_in2.rect.top,m_zoom_in2.rect.Width(),m_zoom_in2.rect.Height());
		_G->DrawImage(&Image(m_zoom_out2.Img_now),m_zoom_out2.rect.left,m_zoom_out2.rect.top,m_zoom_out2.rect.Width(),m_zoom_out2.rect.Height());
		_G->DrawImage(&Image(m_zoom_ctrl2.Img_now),m_zoom_ctrl2.rect.left,m_zoom_ctrl2.rect.top,m_zoom_ctrl2.rect.Width(),m_zoom_ctrl2.rect.Height());

		//colormap and filter
		//color map button
		_G->DrawImage(&Image(m_btn_clr_map2.Img_now),m_btn_clr_map2.rect.left,m_btn_clr_map2.rect.top,m_btn_clr_map2.rect.Width(),m_btn_clr_map2.rect.Height());	 

		//filters button
		_G->DrawImage(&Image(m_btn_filters2.Img_now),m_btn_filters2.rect.left,m_btn_filters2.rect.top,m_btn_filters2.rect.Width(),m_btn_filters2.rect.Height());	 

		//SAVE Jpeg
		_G->DrawImage(&Image(m_btn_save_jpeg2.Img_now),m_btn_save_jpeg2.rect.left,m_btn_save_jpeg2.rect.top,35,35);
		//print and save button



		_G->DrawImage(&Image(m_btn_print.Img_now),m_btn_print.rect.left,m_btn_print.rect.top,m_btn_print.rect.Width(),m_btn_print.rect.Height());

		//_G->DrawImage(&Image(m_btn_saveimg.Img_now),m_btn_saveimg.rect.left,m_btn_saveimg.rect.top,m_btn_saveimg.rect.Width(),m_btn_saveimg.rect.Height());

		//button background
		_G->DrawImage(&Image(m_btn_bg_cnt1.Img_now),m_btn_bg_cnt1.rect.left,m_btn_bg_cnt1.rect.top,35,35);
		_G->DrawImage(&Image(m_btn_bg_cnt2.Img_now),m_btn_bg_cnt2.rect.left,m_btn_bg_cnt2.rect.top,35,35);

		//draw information
		DrawInfor1(_G);
		//DrawInfor2(_G);


		//-------------------------------------------------------------------------------------
		Graphics G(dc.GetSafeHdc()); //진짜 Draw
		G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
		delete _G;

	}

	else if (m_dual_play==FALSE)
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

		Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);


		text_infor.Format(_T("%s"),_T("Dual Display"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.left+5+15+5, m_MainRect.top+5),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Single Display"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.left+5+15+5, m_MainRect.top+5+15+10),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Frame 1"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.Width()*0.4, m_MainRect.top+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		// 		text_infor.Format(_T("%s"),_T("Brightness"));
		// 		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_gray_in.rect.right+m_gray_out.rect.left)/2-text_infor.GetLength(), m_gray_in.rect.top-20),&SolidBrush(Color(220,220,220))); 
		// 		text_infor.ReleaseBuffer();

		text_infor.Format(_T("%s"),_T("Zoom"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_zoom_in.rect.right+m_zoom_out.rect.left)/2-text_infor.GetLength(), m_zoom_in.rect.top-20),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();



		CString str;
		if (m_Frame_graph1.nFrame1>=0)
		{
			str="Date Acq.: "+m_Frame_graph1.m_acq_date+"  "+m_Frame_graph1.TimeFrame;
			//str=str+"      "+m_Frame_graph1.TimeFrame;
		}
		else 
		{
			str="Date Acq.:                 ";
			str=str+" Frame:                ";
			str=str+"Time:                  ";

		}


		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+10),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();



		//Background
		str.Format("%.2f",m_bg_cnt);
		str ="BG count: "+str;
		str=str+"( average of array 10x10 pixel)";
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.left, m_RectFrame1.bottom+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	



		//Draw ROI information of Frame1
		text_infor.Format(_T("%s"),_T("ROI Information"));
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_RectFrame1.right+70, m_RectFrame1.top),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",TotalCnt_roi1);
		str ="Total Counts: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+30),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Totalpixel_roi1);
		str ="Total Pixels: "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+50),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Max_roi1);
		str ="Maximum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+70),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Min_roi1);
		str ="Minimum : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+90),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Avg_roi1);
		str ="Average : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+110),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	

		str.Format("%.2f",Var_roi1);
		str ="Variance : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+130),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Std_roi1);
		str ="Standard Deviation : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+150),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();	


		str.Format("%.2f",Median_roi1);
		str ="Median : "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+170),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();

		str.Format("%.2f",Size_roi1);
		str ="Size(mm2): "+str;
		text_infor.Format(_T("%s"),str);
		_G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF(m_RectFrame1.right+70, m_RectFrame1.top+190),&SolidBrush(Color(220,220,220))); 
		text_infor.ReleaseBuffer();


		//button
		_G->DrawImage(&Image(m_btn_cancel1.Img_now),m_btn_cancel1.rect.left,m_btn_cancel1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save1.Img_now),m_btn_save1.rect.left,m_btn_save1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_reset1.Img_now),m_btn_reset1.rect.left,m_btn_reset1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save_roi1.Img_now),m_btn_save_roi1.rect.left,m_btn_save_roi1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_rect1.Img_now),m_btn_rect1.rect.left,m_btn_rect1.rect.top,m_btn_rect1.rect.Width(),m_btn_rect1.rect.Height());

		_G->DrawImage(&Image(m_btn_cir1.Img_now),m_btn_cir1.rect.left,m_btn_cir1.rect.top,m_btn_cir1.rect.Width(),m_btn_cir1.rect.Height());

		_G->DrawImage(&Image(m_btn_polystart1.Img_now),m_btn_polystart1.rect.left,m_btn_polystart1.rect.top,m_btn_polystart1.rect.Width(),m_btn_polystart1.rect.Height());


		//button
		_G->DrawImage(&Image(m_btn_cancel2.Img_now),m_btn_cancel2.rect.left,m_btn_cancel2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save2.Img_now),m_btn_save2.rect.left,m_btn_save2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_reset2.Img_now),m_btn_reset2.rect.left,m_btn_reset2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_save_roi2.Img_now),m_btn_save_roi2.rect.left,m_btn_save_roi2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_load_roi1.Img_now),m_btn_load_roi1.rect.left,m_btn_load_roi1.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_load_roi2.Img_now),m_btn_load_roi2.rect.left,m_btn_load_roi2.rect.top,35,35);

		_G->DrawImage(&Image(m_btn_rect2.Img_now),m_btn_rect2.rect.left,m_btn_rect2.rect.top,m_btn_rect2.rect.Width(),m_btn_rect2.rect.Height());

		_G->DrawImage(&Image(m_btn_cir2.Img_now),m_btn_cir2.rect.left,m_btn_cir2.rect.top,m_btn_cir2.rect.Width(),m_btn_cir2.rect.Height());

		_G->DrawImage(&Image(m_btn_polystart2.Img_now),m_btn_polystart2.rect.left,m_btn_polystart2.rect.top,m_btn_polystart2.rect.Width(),m_btn_polystart2.rect.Height());

		//gray 
		_G->DrawImage(&Image(m_img_ZoomIcon), m_zoom_in.rect.left+5, m_zoom_in.rect.top-20, 15, 15);
		_G->DrawLine(&Pen(Color(60,60,60)),m_zoom_in.rect.right,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2),m_zoom_out.rect.left,m_zoom_in.rect.top+(m_zoom_in.rect.Height()/2));
		_G->DrawImage(&Image(m_zoom_in.Img_now),m_zoom_in.rect.left,m_zoom_in.rect.top,m_zoom_in.rect.Width(),m_zoom_in.rect.Height());
		_G->DrawImage(&Image(m_zoom_out.Img_now),m_zoom_out.rect.left,m_zoom_out.rect.top,m_zoom_out.rect.Width(),m_zoom_out.rect.Height());
		_G->DrawImage(&Image(m_zoom_ctrl.Img_now),m_zoom_ctrl.rect.left,m_zoom_ctrl.rect.top,m_zoom_ctrl.rect.Width(),m_zoom_ctrl.rect.Height());


		//colormap and filter

		//colormap and filter
		//color map button
		_G->DrawImage(&Image(m_btn_clr_map.Img_now),m_btn_clr_map.rect.left,m_btn_clr_map.rect.top,m_btn_clr_map.rect.Width(),m_btn_clr_map.rect.Height());	 

		//filters button
		_G->DrawImage(&Image(m_btn_filters.Img_now),m_btn_filters.rect.left,m_btn_filters.rect.top,m_btn_filters.rect.Width(),m_btn_filters.rect.Height());	 

		//SAVE Jpeg
		_G->DrawImage(&Image(m_btn_save_jpeg1.Img_now),m_btn_save_jpeg1.rect.left,m_btn_save_jpeg1.rect.top,35,35);



		//gray frame 2

		_G->DrawImage(&Image(m_img_ZoomIcon2), m_zoom_in2.rect.left+5, m_zoom_in2.rect.top-20, 15, 15);
		_G->DrawLine(&Pen(Color(60,60,60)),m_zoom_in2.rect.right,m_zoom_in2.rect.top+(m_zoom_in2.rect.Height()/2),m_zoom_out2.rect.left,m_zoom_in2.rect.top+(m_zoom_in2.rect.Height()/2));
		_G->DrawImage(&Image(m_zoom_in2.Img_now),m_zoom_in2.rect.left,m_zoom_in2.rect.top,m_zoom_in2.rect.Width(),m_zoom_in2.rect.Height());
		_G->DrawImage(&Image(m_zoom_out2.Img_now),m_zoom_out2.rect.left,m_zoom_out2.rect.top,m_zoom_out2.rect.Width(),m_zoom_out2.rect.Height());
		_G->DrawImage(&Image(m_zoom_ctrl2.Img_now),m_zoom_ctrl2.rect.left,m_zoom_ctrl2.rect.top,m_zoom_ctrl2.rect.Width(),m_zoom_ctrl2.rect.Height());


		//print and save button



		_G->DrawImage(&Image(m_btn_print.Img_now),m_btn_print.rect.left,m_btn_print.rect.top,m_btn_print.rect.Width(),m_btn_print.rect.Height());

		//_G->DrawImage(&Image(m_btn_saveimg.Img_now),m_btn_saveimg.rect.left,m_btn_saveimg.rect.top,m_btn_saveimg.rect.Width(),m_btn_saveimg.rect.Height());

		//button background
		_G->DrawImage(&Image(m_btn_bg_cnt1.Img_now),m_btn_bg_cnt1.rect.left,m_btn_bg_cnt1.rect.top,35,35);
		_G->DrawImage(&Image(m_btn_bg_cnt2.Img_now),m_btn_bg_cnt2.rect.left,m_btn_bg_cnt2.rect.top,35,35);

		//draw information
		DrawInfor1(_G);
		//DrawInfor2(_G);


		//-------------------------------------------------------------------------------------
		Graphics G(dc.GetSafeHdc()); //진짜 Draw
		G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
		delete _G;
	}

}

void CImgAnaDetailBG::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);

	// TODO: Add your message handler code here

	if (m_dual_play==TRUE)
	{
		CRect rect1;
		rect1.left=45;	
		rect1.top=m_MainRect.top+100;
		rect1.bottom=m_MainRect.bottom*0.8;
		rect1.right=m_MainRect.right*0.45/*rect1.left+double(rect1.bottom-rect1.top)*double(260)/double(160)*/;
		if (rect1.Width()>double(rect1.Height())*double(260)/double(160))
		{
			rect1.right=rect1.left+double(rect1.Height())*double(260)/double(160);
		}
		else 
		{
			rect1.bottom=rect1.top+double(rect1.Width())*double(160)/double(260);
		}

		if (m_Frame_graph1)
		{
			m_Frame_graph1.MoveWindow(rect1);
			m_Frame_graph2.MoveWindow(CRect(m_MainRect.right*0.55,m_MainRect.top+100,m_MainRect.right*0.55+rect1.Width(),rect1.bottom));
		}

		m_btn_save1.rect=CRect(rect1.left-5-35,rect1.top,rect1.left-5,rect1.top+35);

		m_btn_load_roi1.rect=CRect(rect1.left-5-35,rect1.top+35+10,rect1.left-5,rect1.top+35+35+10);

		m_btn_reset1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10,rect1.left-5,rect1.top+35+35+10+10+35);

		m_btn_save_roi1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10+35+10,rect1.left-5,rect1.top+35+35+10+10+35+10+35);

		m_btn_cancel1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10+35+10+35+10,rect1.left-5,rect1.top+35+35+10+10+35+10+35+10+35);




		m_RectFrame1=rect1;
		m_RectFrame2=CRect(m_MainRect.right*0.55,m_MainRect.top+100,m_MainRect.right*0.55+rect1.Width(),rect1.bottom);

		m_btn_bg_cnt1.rect=CRect(m_RectFrame1.left-5-35,m_RectFrame1.bottom-35,m_RectFrame1.left-5,m_RectFrame1.bottom);

		m_btn_rect1.rect=CRect(rect1.right+10,rect1.top,rect1.right+10+35,rect1.top+35);
		m_btn_cir1.rect=CRect(rect1.right+10,rect1.top+35+10,rect1.right+10+35,rect1.top+35+35+10);
		m_btn_polystart1.rect=CRect(rect1.right+10,rect1.top+35+35+10+10,rect1.right+10+35,rect1.top+35+35+10+10+35);


		m_btn_clr_map.rect=CRect(rect1.right+10,rect1.top+35+35+10+10+35+10,rect1.right+10+35,rect1.top+35+35+10+10+35+10+35);
		//filter button
		m_btn_filters.rect=CRect(rect1.right+10,rect1.top+35+35+10+10+35+10+35+10,rect1.right+10+35,rect1.top+35+35+10+10+35+10+35+10+35);

		m_btn_save_jpeg1.rect=CRect(rect1.right+10,m_RectFrame1.bottom-35,rect1.right+10+35,m_RectFrame1.bottom);



		//button for graph 2

		//m_btn_save2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top,m_RectFrame2.right+10+35,m_RectFrame2.top+35);
		//m_btn_cancel2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top+35,m_RectFrame2.right+10+35,m_RectFrame2.top+35+35);

		m_btn_save2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.top,m_RectFrame2.left-5,m_RectFrame2.top+35);

		m_btn_load_roi2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.top+35+10,m_RectFrame2.left-5,m_RectFrame2.top+35+35+10);

		m_btn_reset2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.top+35+35+10+10,m_RectFrame2.left-5,m_RectFrame2.top+35+35+10+10+35);
		m_btn_save_roi2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.top+35+35+10+10+35+10,m_RectFrame2.left-5,m_RectFrame2.top+35+35+10+10+35+10+35);
		m_btn_cancel2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.top+35+35+10+10+35+10+35+10,m_RectFrame2.left-5,m_RectFrame2.top+35+35+10+10+35+10+35+10+35);

		m_btn_rect2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top,m_RectFrame2.right+10+35,m_RectFrame2.top+35);
		m_btn_cir2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top+35+10,m_RectFrame2.right+10+35,m_RectFrame2.top+35+35+10);
		m_btn_polystart2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top+35+35+10+10,m_RectFrame2.right+10+35,m_RectFrame2.top+35+35+35+10+10);


		m_btn_clr_map2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top+35+35+35+10+10+10,m_RectFrame2.right+10+35,m_RectFrame2.top+35+35+35+10+10+10+35);
		m_btn_filters2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.top+35+35+35+10+10+10+35+10,m_RectFrame2.right+10+35,m_RectFrame2.top+35+35+35+10+10+10+35+10+35);
		m_btn_save_jpeg2.rect=CRect(m_RectFrame2.right+10,m_RectFrame2.bottom-35,m_RectFrame2.right+10+35,m_RectFrame2.bottom);



		m_btn_bg_cnt2.rect=CRect(m_RectFrame2.left-5-35,m_RectFrame2.bottom-35,m_RectFrame2.left-5,m_RectFrame2.bottom);

		m_btn_print.rect=CRect(m_MainRect.right-10-90,m_MainRect.Height()-50,m_MainRect.right-10-90+90,m_MainRect.Height()-50+30);


		//gray button
		m_zoom_in.rect = CRect( m_RectFrame1.left,
			m_RectFrame1.top-10-20,
			m_RectFrame1.left+20,	
			m_RectFrame1.top-10);

		m_zoom_out.rect = CRect( m_RectFrame1.left+m_RectFrame1.Width()*0.4,
			m_RectFrame1.top-10-20,
			m_RectFrame1.left+m_RectFrame1.Width()*0.4+20,	
			m_RectFrame1.top-10);


		m_zoom_ctrl.rect=CRect((m_zoom_in.rect.right+m_zoom_out.rect.left)/2,
			m_zoom_in.rect.top,
			(m_zoom_in.rect.right+m_zoom_out.rect.left)/2+20,
			m_zoom_in.rect.bottom);




		m_zoom_in2.rect = CRect( m_RectFrame2.left,
			m_RectFrame2.top-10-20,
			m_RectFrame2.left+20,	
			m_RectFrame2.top-10);

		m_zoom_out2.rect = CRect( m_RectFrame2.left+m_RectFrame2.Width()*0.4,
			m_RectFrame2.top-10-20,
			m_RectFrame2.left+m_RectFrame2.Width()*0.4+20,	
			m_RectFrame2.top-10);


		m_zoom_ctrl2.rect=CRect((m_zoom_in2.rect.right+m_zoom_out2.rect.left)/2,
			m_zoom_in2.rect.top,
			(m_zoom_in2.rect.right+m_zoom_out2.rect.left)/2+20,
			m_zoom_in2.rect.bottom);



		//RedrawWindow();
		m_Frame_graph1.RedrawWindow();

		if (m_Frame_graph1.nFrame1>=0)
		{
			m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	
			m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);

			RedrawWindow(CRect(m_RectFrame1.left, m_RectFrame1.bottom,m_RectFrame1.right,m_RectFrame1.bottom+100)); //redraw text		
		}

		//RedrawWindow();
		m_Frame_graph2.RedrawWindow();

		if (m_Frame_graph2.nFrame1>=0)
		{
			m_Frame_graph2.Chck_Redraw_Wnd=TRUE;
			m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pData,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);
			RedrawWindow(CRect(m_RectFrame2.left, m_RectFrame2.bottom,m_RectFrame2.right,m_RectFrame2.bottom+100)); //redraw text
		}

		m_Frame_graph2.ShowWindow(SW_SHOW);

	}


	else if (m_dual_play==FALSE)
	{
		CRect rect1;
		rect1.left=45;	
		rect1.top=m_MainRect.top+100;
		rect1.bottom=m_MainRect.bottom*0.8;
		rect1.right=m_MainRect.right*0.8/*rect1.left+double(rect1.bottom-rect1.top)*double(260)/double(160)*/;
		if (rect1.Width()>double(rect1.Height())*double(260)/double(160))
		{
			rect1.right=rect1.left+double(rect1.Height())*double(260)/double(160);
		}
		else 
		{
			rect1.bottom=rect1.top+double(rect1.Width())*double(160)/double(260);
		}

		if (m_Frame_graph1)
		{
			m_Frame_graph1.MoveWindow(rect1);
			//m_Frame_graph2.MoveWindow(CRect(m_MainRect.right*0.55,m_MainRect.top+100,m_MainRect.right*0.55+rect1.Width(),rect1.bottom));
		}

		m_btn_save1.rect=CRect(rect1.left-5-35,rect1.top,rect1.left-5,rect1.top+35);

		m_btn_load_roi1.rect=CRect(rect1.left-5-35,rect1.top+35+10,rect1.left-5,rect1.top+35+35+10);

		m_btn_reset1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10,rect1.left-5,rect1.top+35+35+10+10+35);

		m_btn_save_roi1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10+35+10,rect1.left-5,rect1.top+35+35+10+10+35+10+35);

		m_btn_cancel1.rect=CRect(rect1.left-5-35,rect1.top+35+35+10+10+35+10+35+10,rect1.left-5,rect1.top+35+35+10+10+35+10+35+10+35);




		m_RectFrame1=rect1;
		//m_RectFrame2=CRect(m_MainRect.right*0.55,m_MainRect.top+100,m_MainRect.right*0.55+rect1.Width(),rect1.bottom);

		m_btn_bg_cnt1.rect=CRect(m_RectFrame1.left-5-35,m_RectFrame1.bottom-35,m_RectFrame1.left-5,m_RectFrame1.bottom);


		//
		m_btn_rect1.rect=CRect(rect1.right+10,rect1.top,rect1.right+10+35,rect1.top+35);
		m_btn_cir1.rect=CRect(rect1.right+10,rect1.top+35+10,rect1.right+10+35,rect1.top+35+35+10);
		m_btn_polystart1.rect=CRect(rect1.right+10,rect1.top+35+35+10+10,rect1.right+10+35,rect1.top+35+35+35+10+10);

		m_btn_clr_map.rect=CRect(rect1.right+10,rect1.top+35+35+10+10+35+10,rect1.right+10+35,rect1.top+35+35+10+10+35+10+35);
		//filter button
		m_btn_filters.rect=CRect(rect1.right+10,rect1.top+35+35+10+10+35+10+35+10,rect1.right+10+35,rect1.top+35+35+10+10+35+10+35+10+35);

		m_btn_save_jpeg1.rect=CRect(rect1.right+10,m_RectFrame1.bottom-35,rect1.right+10+35,m_RectFrame1.bottom);



		//button for graph 2

		m_btn_save2.rect=CRect(-100,-100,-100,-100);
		m_btn_cancel2.rect=CRect(-100,-100,-100,-100);

		m_btn_save2.rect=CRect(-100,-100,-100,-100);

		m_btn_load_roi2.rect=CRect(-100,-100,-100,-100);

		m_btn_reset2.rect=CRect(-100,-100,-100,-100);
		m_btn_save_roi2.rect=CRect(-100,-100,-100,-100);;
		m_btn_cancel2.rect=CRect(-100,-100,-100,-100);

		m_btn_rect2.rect=CRect(-100,-100,-100,-100);
		m_btn_cir2.rect=CRect(-100,-100,-100,-100);
		m_btn_polystart2.rect=CRect(-100,-100,-100,-100);

		m_btn_bg_cnt2.rect=CRect(-100,-100,-100,-100);


		m_btn_print.rect=CRect(m_MainRect.right-10-90,m_MainRect.Height()-50,m_MainRect.right-10-90+90,m_MainRect.Height()-50+30);



		//gray button
		m_zoom_in.rect = CRect( m_RectFrame1.left,
			m_RectFrame1.top-10-20,
			m_RectFrame1.left+20,	
			m_RectFrame1.top-10);

		m_zoom_out.rect = CRect( m_RectFrame1.left+m_RectFrame1.Width()*0.4,
			m_RectFrame1.top-10-20,
			m_RectFrame1.left+m_RectFrame1.Width()*0.4+20,	
			m_RectFrame1.top-10);


		m_zoom_ctrl.rect=CRect((m_zoom_in.rect.right+m_zoom_out.rect.left)/2,
			m_zoom_in.rect.top,
			(m_zoom_in.rect.right+m_zoom_out.rect.left)/2+20,
			m_zoom_in.rect.bottom);

		// 
		// 	m_zoom_in.rect = CRect( m_RectFrame1.left+m_RectFrame1.Width()*0.6,
		// 		m_RectFrame1.top-10-20,
		// 		m_RectFrame1.left+m_RectFrame1.Width()*0.6+20,	
		// 		m_RectFrame1.top-10);
		// 
		// 	m_zoom_out.rect = CRect( m_RectFrame1.left+m_RectFrame1.Width()-20,
		// 		m_RectFrame1.top-10-20,
		// 		m_RectFrame1.left+m_RectFrame1.Width(),	
		// 		m_RectFrame1.top-10);
		// 
		// 
		// 	m_zoom_ctrl.rect=CRect((m_zoom_in.rect.right+m_zoom_out.rect.left)/2,
		// 		m_zoom_in.rect.top,
		// 		(m_zoom_in.rect.right+m_zoom_out.rect.left)/2+20,
		// 		m_zoom_in.rect.bottom);



		m_zoom_in2.rect = CRect(-100,-100,-100,-100);

		m_zoom_out2.rect =CRect(-100,-100,-100,-100);


		m_zoom_ctrl2.rect=CRect(-100,-100,-100,-100);



		//RedrawWindow();
		m_Frame_graph1.RedrawWindow();

		if (m_Frame_graph1.nFrame1>=0)
		{
			m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	
			m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);

			//RedrawWindow(CRect(m_RectFrame1.left, m_RectFrame1.bottom,m_RectFrame1.right,m_RectFrame1.bottom+100)); //redraw text	

			RedrawWindow(CRect(m_RectFrame1.right+70, m_RectFrame1.top,m_MainRect.right,m_RectFrame1.bottom)); //redraw text
		}

		//RedrawWindow();
		// 		m_Frame_graph2.RedrawWindow();
		// 
		// 		if (m_Frame_graph2.nFrame1>=0)
		// 		{
		// 			m_Frame_graph2.Chck_Redraw_Wnd=TRUE;
		// 			m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pData,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);
		// 			RedrawWindow(CRect(m_RectFrame2.left, m_RectFrame2.bottom,m_RectFrame2.right,m_RectFrame2.bottom+100)); //redraw text
		// 		}

		m_Frame_graph2.ShowWindow(SW_HIDE);



	}

	m_btn_det1.MoveWindow(CRect(m_MainRect.left+5,
		m_MainRect.top+5,
		m_MainRect.left+5+15,
		m_MainRect.top+5+15));

	m_btn_det2.MoveWindow(CRect(m_MainRect.left+5,
		m_MainRect.top+5+15+10,
		m_MainRect.left+5+15,
		m_MainRect.top+5+15+10+15));



}
void CImgAnaDetailBG::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
int CImgAnaDetailBG::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	//display series images
	m_Frame_graph1.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1001);	

	m_Frame_graph2.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1002);

	m_btn_det1.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1003);

	m_btn_det2.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1004);

	//ROIGrph.Create(NULL,NULL, WS_VISIBLE | WS_CHILD,CRect(0,0,0,0),this,1003);
	m_btn_det1.SetCheck(1);
	m_dual_play=TRUE;

	return 0;
}
void CImgAnaDetailBG::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_btn_cancel1.rect.PtInRect(point)) 
	{
		if(m_btn_cancel1.IsMouse_on == false)
		{
			m_btn_cancel1.Img_now = m_btn_cancel1.Img_Mouse_On;
			m_btn_cancel1.IsMouse_on = true;
			RedrawWindow(m_btn_cancel1.rect);
		}
		else if(m_btn_cancel1.IsMouse_on == true)
		{
			m_btn_cancel1.Img_now = m_btn_cancel1.Img_bg;
			m_btn_cancel1.IsMouse_on = false;
			RedrawWindow(m_btn_cancel1.rect);
		}
	}


	//button save database
	if(m_btn_save1.rect.PtInRect(point)) 
	{
		if(m_btn_save1.IsMouse_on == false)
		{
			m_btn_save1.Img_now = m_btn_save1.Img_Mouse_On;
			m_btn_save1.IsMouse_on = true;
			RedrawWindow(m_btn_save1.rect);
		}
		else if(m_btn_save1.IsMouse_on == true)
		{
			m_btn_save1.Img_now = m_btn_save1.Img_bg;
			m_btn_save1.IsMouse_on = false;
			RedrawWindow(m_btn_save1.rect);
		}

	}


	//reset roi
	if(m_btn_reset1.rect.PtInRect(point)) 
	{
		if(m_btn_reset1.IsMouse_on == false)
		{
			m_btn_reset1.Img_now = m_btn_reset1.Img_Mouse_On;
			m_btn_reset1.IsMouse_on = true;
			RedrawWindow(m_btn_reset1.rect);
		}
		else if(m_btn_reset1.IsMouse_on == true)
		{
			m_btn_reset1.Img_now = m_btn_reset1.Img_bg;
			m_btn_reset1.IsMouse_on = false;
			RedrawWindow(m_btn_reset1.rect);
		}

	}

	//save roi
	if(m_btn_save_roi1.rect.PtInRect(point)) 
	{
		if(m_btn_save_roi1.IsMouse_on == false)
		{
			m_btn_save_roi1.Img_now = m_btn_save_roi1.Img_Mouse_On;
			m_btn_save_roi1.IsMouse_on = true;
			RedrawWindow(m_btn_save_roi1.rect);
		}
		else if(m_btn_save_roi1.IsMouse_on == true)
		{
			m_btn_save_roi1.Img_now = m_btn_save_roi1.Img_bg;
			m_btn_save_roi1.IsMouse_on = false;
			RedrawWindow(m_btn_save_roi1.rect);
		}

	}


	//roi rectangle

	if(m_btn_rect1.rect.PtInRect(point)) 
	{
		if(m_btn_rect1.IsMouse_on == false)
		{
			m_btn_rect1.Img_now = m_btn_rect1.Img_Mouse_On;
			m_btn_rect1.IsMouse_on = true;
			RedrawWindow(m_btn_rect1.rect);
		}
	}
	else if(m_btn_rect1.IsMouse_on == true)
	{
		m_btn_rect1.Img_now = m_btn_rect1.Img_bg;
		m_btn_rect1.IsMouse_on = false;
		RedrawWindow(m_btn_rect1.rect);
	}

	//circle ROI
	if(m_btn_cir1.rect.PtInRect(point)) 
	{
		if(m_btn_cir1.IsMouse_on == false)
		{
			m_btn_cir1.Img_now = m_btn_cir1.Img_Mouse_On;
			m_btn_cir1.IsMouse_on = true;
			RedrawWindow(m_btn_cir1.rect);
		}
	}
	else if(m_btn_cir1.IsMouse_on == true)
	{
		m_btn_cir1.Img_now = m_btn_cir1.Img_bg;
		m_btn_cir1.IsMouse_on = false;
		RedrawWindow(m_btn_cir1.rect);
	}


	//btn poly start
	if(m_btn_polystart1.rect.PtInRect(point)) 
	{
		if(m_btn_polystart1.IsMouse_on == false)
		{
			m_btn_polystart1.Img_now = m_btn_polystart1.Img_Mouse_On;
			m_btn_polystart1.IsMouse_on = true;
			RedrawWindow(m_btn_polystart1.rect);
		}
	}
	else if(m_btn_polystart1.IsMouse_on == true)
	{
		m_btn_polystart1.Img_now = m_btn_polystart1.Img_bg;
		m_btn_polystart1.IsMouse_on = false;
		RedrawWindow(m_btn_polystart1.rect);
	}

	//colormap and filtering
	if(m_btn_clr_map.rect.PtInRect(point)) 
	{
		if(m_btn_clr_map.IsMouse_on == false)
		{
			m_btn_clr_map.Img_now = m_btn_clr_map.Img_Mouse_On;
			m_btn_clr_map.IsMouse_on = true;
			RedrawWindow(m_btn_clr_map.rect);
		}
	}
	else if(m_btn_clr_map.IsMouse_on == true)
	{
		m_btn_clr_map.Img_now = m_btn_clr_map.Img_bg;
		m_btn_clr_map.IsMouse_on = false;
		RedrawWindow(m_btn_clr_map.rect);
	}


	if(m_btn_filters.rect.PtInRect(point)) 
	{
		if(m_btn_filters.IsMouse_on == false)
		{
			m_btn_filters.Img_now = m_btn_filters.Img_Mouse_On;
			m_btn_filters.IsMouse_on = true;
			RedrawWindow(m_btn_filters.rect);
		}
	}
	else if(m_btn_filters.IsMouse_on == true)
	{
		m_btn_filters.Img_now = m_btn_filters.Img_bg;
		m_btn_filters.IsMouse_on = false;
		RedrawWindow(m_btn_filters.rect);
	}

	if(m_btn_save_jpeg1.rect.PtInRect(point)) 
	{
		if(m_btn_save_jpeg1.IsMouse_on == false)
		{
			m_btn_save_jpeg1.Img_now = m_btn_save_jpeg1.Img_Mouse_On;
			m_btn_save_jpeg1.IsMouse_on = true;
			RedrawWindow(m_btn_save_jpeg1.rect);
		}
	}
	else if(m_btn_save_jpeg1.IsMouse_on == true)
	{
		m_btn_save_jpeg1.Img_now = m_btn_save_jpeg1.Img_bg;
		m_btn_save_jpeg1.IsMouse_on = false;
		RedrawWindow(m_btn_save_jpeg1.rect);
	}




	//button for graph 2
	if(m_btn_cancel2.rect.PtInRect(point)) 
	{
		if(m_btn_cancel2.IsMouse_on == false)
		{
			m_btn_cancel2.Img_now = m_btn_cancel2.Img_Mouse_On;
			m_btn_cancel2.IsMouse_on = true;
			RedrawWindow(m_btn_cancel2.rect);
		}
		else if(m_btn_cancel2.IsMouse_on == true)
		{
			m_btn_cancel2.Img_now = m_btn_cancel2.Img_bg;
			m_btn_cancel2.IsMouse_on = false;
			RedrawWindow(m_btn_cancel2.rect);
		}
	}


	//button save database
	if(m_btn_save2.rect.PtInRect(point)) 
	{
		if(m_btn_save2.IsMouse_on == false)
		{
			m_btn_save2.Img_now = m_btn_save2.Img_Mouse_On;
			m_btn_save2.IsMouse_on = true;
			RedrawWindow(m_btn_save2.rect);
		}
		else if(m_btn_save2.IsMouse_on == true)
		{
			m_btn_save2.Img_now = m_btn_save2.Img_bg;
			m_btn_save2.IsMouse_on = false;
			RedrawWindow(m_btn_save2.rect);
		}

	}
	//reset roi
	if(m_btn_reset2.rect.PtInRect(point)) 
	{
		if(m_btn_reset2.IsMouse_on == false)
		{
			m_btn_reset2.Img_now = m_btn_reset2.Img_Mouse_On;
			m_btn_reset2.IsMouse_on = true;
			RedrawWindow(m_btn_reset2.rect);
		}
		else if(m_btn_reset2.IsMouse_on == true)
		{
			m_btn_reset2.Img_now = m_btn_reset2.Img_bg;
			m_btn_reset2.IsMouse_on = false;
			RedrawWindow(m_btn_reset2.rect);
		}

	}

	//save roi
	if(m_btn_save_roi2.rect.PtInRect(point)) 
	{
		if(m_btn_save_roi2.IsMouse_on == false)
		{
			m_btn_save_roi2.Img_now = m_btn_save_roi2.Img_Mouse_On;
			m_btn_save_roi2.IsMouse_on = true;
			RedrawWindow(m_btn_save_roi2.rect);
		}
		else if(m_btn_save_roi2.IsMouse_on == true)
		{
			m_btn_save_roi2.Img_now = m_btn_save_roi2.Img_bg;
			m_btn_save_roi2.IsMouse_on = false;
			RedrawWindow(m_btn_save_roi2.rect);
		}

	}

	//roi rectangle

	if(m_btn_rect2.rect.PtInRect(point)) 
	{
		if(m_btn_rect2.IsMouse_on == false)
		{
			m_btn_rect2.Img_now = m_btn_rect2.Img_Mouse_On;
			m_btn_rect2.IsMouse_on = true;
			RedrawWindow(m_btn_rect2.rect);
		}
	}
	else if(m_btn_rect2.IsMouse_on == true)
	{
		m_btn_rect2.Img_now = m_btn_rect2.Img_bg;
		m_btn_rect2.IsMouse_on = false;
		RedrawWindow(m_btn_rect2.rect);
	}

	//circle ROI
	if(m_btn_cir2.rect.PtInRect(point)) 
	{
		if(m_btn_cir2.IsMouse_on == false)
		{
			m_btn_cir2.Img_now = m_btn_cir2.Img_Mouse_On;
			m_btn_cir2.IsMouse_on = true;
			RedrawWindow(m_btn_cir2.rect);
		}
	}
	else if(m_btn_cir2.IsMouse_on == true)
	{
		m_btn_cir2.Img_now = m_btn_cir2.Img_bg;
		m_btn_cir2.IsMouse_on = false;
		RedrawWindow(m_btn_cir2.rect);
	}


	//btn poly start
	if(m_btn_polystart2.rect.PtInRect(point)) 
	{
		if(m_btn_polystart2.IsMouse_on == false)
		{
			m_btn_polystart2.Img_now = m_btn_polystart2.Img_Mouse_On;
			m_btn_polystart2.IsMouse_on = true;
			RedrawWindow(m_btn_polystart2.rect);
		}
	}
	else if(m_btn_polystart2.IsMouse_on == true)
	{
		m_btn_polystart2.Img_now = m_btn_polystart2.Img_bg;
		m_btn_polystart2.IsMouse_on = false;
		RedrawWindow(m_btn_polystart2.rect);
	}

	//colormap and filtering
	if(m_btn_clr_map2.rect.PtInRect(point)) 
	{
		if(m_btn_clr_map2.IsMouse_on == false)
		{
			m_btn_clr_map2.Img_now = m_btn_clr_map2.Img_Mouse_On;
			m_btn_clr_map2.IsMouse_on = true;
			RedrawWindow(m_btn_clr_map2.rect);
		}
	}
	else if(m_btn_clr_map2.IsMouse_on == true)
	{
		m_btn_clr_map2.Img_now = m_btn_clr_map2.Img_bg;
		m_btn_clr_map2.IsMouse_on = false;
		RedrawWindow(m_btn_clr_map2.rect);
	}


	if(m_btn_filters2.rect.PtInRect(point)) 
	{
		if(m_btn_filters2.IsMouse_on == false)
		{
			m_btn_filters2.Img_now = m_btn_filters2.Img_Mouse_On;
			m_btn_filters2.IsMouse_on = true;
			RedrawWindow(m_btn_filters2.rect);
		}
	}
	else if(m_btn_filters2.IsMouse_on == true)
	{
		m_btn_filters2.Img_now = m_btn_filters2.Img_bg;
		m_btn_filters2.IsMouse_on = false;
		RedrawWindow(m_btn_filters2.rect);
	}

	if(m_btn_save_jpeg2.rect.PtInRect(point)) 
	{
		if(m_btn_save_jpeg2.IsMouse_on == false)
		{
			m_btn_save_jpeg2.Img_now = m_btn_save_jpeg2.Img_Mouse_On;
			m_btn_save_jpeg2.IsMouse_on = true;
			RedrawWindow(m_btn_save_jpeg2.rect);
		}
	}
	else if(m_btn_save_jpeg2.IsMouse_on == true)
	{
		m_btn_save_jpeg2.Img_now = m_btn_save_jpeg2.Img_bg;
		m_btn_save_jpeg2.IsMouse_on = false;
		RedrawWindow(m_btn_save_jpeg2.rect);
	}





	//print button

	if(m_btn_print.rect.PtInRect(point)) 
	{
		if(m_btn_print.IsMouse_on == false)
		{
			m_btn_print.Img_now = m_btn_print.Img_Mouse_On;
			m_btn_print.IsMouse_on = true;
			RedrawWindow(m_btn_print.rect);
		}
	}
	else if(m_btn_print.IsMouse_on == true)
	{
		m_btn_print.Img_now = m_btn_print.Img_bg;
		m_btn_print.IsMouse_on = false;
		RedrawWindow(m_btn_print.rect);
	}

	//background get value1


	if(m_btn_bg_cnt1.rect.PtInRect(point)) 
	{
		if(m_btn_bg_cnt1.IsMouse_on == false)
		{
			m_btn_bg_cnt1.Img_now = m_btn_bg_cnt1.Img_Mouse_On;
			m_btn_bg_cnt1.IsMouse_on = true;
			RedrawWindow(m_btn_bg_cnt1.rect);
		}
	}
	else if(m_btn_bg_cnt1.IsMouse_on == true)
	{
		m_btn_bg_cnt1.Img_now = m_btn_bg_cnt1.Img_bg;
		m_btn_bg_cnt1.IsMouse_on = false;
		RedrawWindow(m_btn_bg_cnt1.rect);
	}

	//background get value2


	if(m_btn_bg_cnt2.rect.PtInRect(point)) 
	{
		if(m_btn_bg_cnt2.IsMouse_on == false)
		{
			m_btn_bg_cnt2.Img_now = m_btn_bg_cnt2.Img_Mouse_On;
			m_btn_bg_cnt2.IsMouse_on = true;
			RedrawWindow(m_btn_bg_cnt2.rect);
		}
	}
	else if(m_btn_bg_cnt2.IsMouse_on == true)
	{
		m_btn_bg_cnt2.Img_now = m_btn_bg_cnt2.Img_bg;
		m_btn_bg_cnt2.IsMouse_on = false;
		RedrawWindow(m_btn_bg_cnt2.rect);
	}


	//load roi 1

	if(m_btn_load_roi1.rect.PtInRect(point)) 
	{
		if(m_btn_load_roi1.IsMouse_on == false)
		{
			m_btn_load_roi1.Img_now = m_btn_load_roi1.Img_Mouse_On;
			m_btn_load_roi1.IsMouse_on = true;
			RedrawWindow(m_btn_load_roi1.rect);
		}
	}
	else if(m_btn_load_roi1.IsMouse_on == true)
	{
		m_btn_load_roi1.Img_now = m_btn_load_roi1.Img_bg;
		m_btn_load_roi1.IsMouse_on = false;
		RedrawWindow(m_btn_load_roi1.rect);
	}

	//load roi2


	if(m_btn_load_roi2.rect.PtInRect(point)) 
	{
		if(m_btn_load_roi2.IsMouse_on == false)
		{
			m_btn_load_roi2.Img_now = m_btn_load_roi2.Img_Mouse_On;
			m_btn_load_roi2.IsMouse_on = true;
			RedrawWindow(m_btn_load_roi2.rect);
		}
	}
	else if(m_btn_load_roi2.IsMouse_on == true)
	{
		m_btn_load_roi2.Img_now = m_btn_load_roi2.Img_bg;
		m_btn_load_roi2.IsMouse_on = false;
		RedrawWindow(m_btn_load_roi2.rect);
	}



	//enable gray control
	//GrayUpdate_MouseMove(point);


	//enable gray2 control
	//GrayUpdate_MouseMove2(point);


	//zoom
	ZoomUpdate_MouseMove(point);

	//zoom
	ZoomUpdate_MouseMove2(point);

	CWnd::OnMouseMove(nFlags, point);
}

void CImgAnaDetailBG::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	//when saving DICOM file, we default name format as id_date_series

	BOOL ChckFlg1=FALSE;
	BOOL ChckFlg2=FALSE;
	if(Mou_Drag_Zoo_Ctrl) 
	{
		Mou_Drag_Zoo_Ctrl = false;
		ChckFlg1=TRUE;
	}
	if (Mou_Drag_Zoo_Ctrl2)
	{
		Mou_Drag_Zoo_Ctrl2=FALSE;
		ChckFlg2=TRUE;
	}

	
	if(m_btn_save1.rect.PtInRect(point)) 	LoadImg1_LButtonup(point);	

	if(m_btn_cancel1.rect.PtInRect(point)) 	Delete1_LButtonup(point);		

	//rect, circle and polygon are enable when
	if (m_Frame_graph1.nFrame1>=0)
	{
		//rect
		if(m_btn_rect1.rect.PtInRect(point)) 	ROIRect1_LButtonup(point);
		//circle
		if(m_btn_cir1.rect.PtInRect(point))  ROICir1_LButtonup(point);
		//polygon
		if(m_btn_polystart1.rect.PtInRect(point)) 	ROIPoly1_LButtonup(point);

		if (m_btn_clr_map.rect.PtInRect(point))		ClrMap1_LButtonup(point);		

		if (m_btn_filters.rect.PtInRect(point))		Flt1_LButtonup(point);	

		if (m_btn_bg_cnt1.rect.PtInRect(point))
		{
			MessageBox("Double-click mouse inside image to get background value", "Notification",MB_OK);
			m_bg_cnt_flg1=TRUE;
		}


		//GrayContrl(point);
		if(ZoomContrl(point))	ChckFlg1=TRUE;

		//save ROI
		if (m_btn_save_roi1.rect.PtInRect(point))			SaveROI1_LButtonup(point);

		//load ROI
		if (m_btn_load_roi1.rect.PtInRect(point))		LoadROI1_LButtonup(point);

		//save as bitmap
		if (m_btn_save_jpeg1.rect.PtInRect(point))	SaveJpeg1_LButtonup(point);
		
	}


	//graph 2


	if(m_btn_save2.rect.PtInRect(point)) 	LoadImg2_LButtonup(point);	

	if(m_btn_cancel2.rect.PtInRect(point)) 	Delete2_LButtonup(point);

	//rect, circle and polygon are enable when
	if (m_Frame_graph2.nFrame1>=0)
	{
		//rect
		if(m_btn_rect2.rect.PtInRect(point)) 	ROIRect2_LButtonup(point);	

		//circle
		if(m_btn_cir2.rect.PtInRect(point)) ROICir2_LButtonup(point);	
		
		//polygon
		if(m_btn_polystart2.rect.PtInRect(point)) 	ROIPoly2_LButtonup(point);		

		if (m_btn_clr_map2.rect.PtInRect(point))		ClrMap2_LButtonup(point);		

		if (m_btn_filters2.rect.PtInRect(point))		Flt2_LButtonup(point);	



		if (m_btn_bg_cnt2.rect.PtInRect(point))
		{
			MessageBox("Double-click mouse inside image to get background value", "Notification",MB_OK);
			m_bg_cnt_flg2=TRUE;
		}

		
		//zoomcontrol2
		if(ZoomContrl2(point))	ChckFlg2=TRUE;

		
		//save ROI
		if (m_btn_save_roi2.rect.PtInRect(point))	SaveROI2_LButtonup(point);

		if(ZoomContrl2(point))	ChckFlg2=TRUE;

		//load ROI
		if (m_btn_load_roi2.rect.PtInRect(point))	LoadROI2_LButtonup(point);

		//save as bitmap
		if (m_btn_save_jpeg2.rect.PtInRect(point))	SaveJpeg2_LButtonup(point);
	}
	//print function
	//print function in here:
	if (m_btn_print.rect.PtInRect(point))	PrintBtn(point);

	//reset button
	if (m_btn_reset1.rect.PtInRect(point))	Reset1_LButtonup(point);

	//reset button
	if (m_btn_reset2.rect.PtInRect(point))	Reset2_LButtonup(point);
	

	if (ChckFlg1==TRUE)
	{	
		m_Frame_graph1.RedrawWindow();
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);
		
	}

	if (ChckFlg2==TRUE)
	{	
		m_Frame_graph2.RedrawWindow();
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);
	}


	CWnd::OnLButtonUp(nFlags, point);
}
void CImgAnaDetailBG::ClearAll()
{

	/*	for (int i=0;i<16;i++)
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
	RectROI_Select=0;
	CirROI_Select=0;	
	PolyROI_Select=0;
	m_bg_cnt=0;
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

	*/

	// 	RectROI_Select2=0;
	// 	CirROI_Select2=0;	
	// 	PolyROI_Select2=0;
	// 	m_bg_cnt2=0;

	COPY_FLG=FALSE;


	Mode_Frm=0;

	m_bg_cnt_flg1=FALSE;
	m_bg_cnt_flg2=FALSE;

	Mou_Drag_Zoo_Ctrl=FALSE;
	Mou_Drag_Zoo_Ctrl2=FALSE;

}
void CImgAnaDetailBG::ClearAll1()
{

	TotalCnt_roi1=0;
	Totalpixel_roi1=0;
	Max_roi1=0;
	Min_roi1=0;
	Avg_roi1=0;
	Var_roi1=0;
	Std_roi1=0;
	Median_roi1=0;
	Size_roi1=0;

	m_bg_cnt=0;
	COPY_FLG=FALSE;
	/*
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

	*/
	// 	RectROI_Select=0;
	// 	CirROI_Select=0;	
	// 	PolyROI_Select=0;
	// 	m_bg_cnt=0;
}
void CImgAnaDetailBG::ClearAll2()
{

	TotalCnt_roi2=0;
	Totalpixel_roi2=0;
	Max_roi2=0;
	Min_roi2=0;
	Avg_roi2=0;
	Var_roi2=0;
	Std_roi2=0;
	Median_roi2=0;
	Size_roi2=0;

	m_bg_cnt2=0;

	COPY_FLG=FALSE;




}
void CImgAnaDetailBG::DrawInfor1(Graphics* _G)
{




	// 	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	// 	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	// 
	// 	int Posy_txt=0;
	// 	int Posx_txt=0;
	// 	int Posx_txt1=0;
	// 	int Posy_txt_Cir=0;
	// 	int Posy_txt_Poly=0;	
	// 
	// 	Posx_txt=100;
	// 	Posx_txt1=250;
	// 
	// 	CString text_infor;
	// 	CString XAxisName;
	// 
	// 	WCHAR *wcString = new WCHAR[1000];
	// 
	// 	Posy_txt=m_MainRect.Height()*0.46;
	// 
	// 	//draw information 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (RectROI_chck[i]>0)
	// 		{
	// 			//
	// 			Posy_txt=m_MainRect.Height()*0.46+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Rectangle ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 	
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 			
	// 			
	// 			// count
	// 			text_infor.Format("%d",int(RectROI_Cnt[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 			
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(RectROI_Pixel[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(RectROI_Cnt[i])-m_bg_cnt*RectROI_Pixel[i];
	// 
	// 		
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			Posy_txt_Cir=Posy_txt;
	// 		}
	// 	}
	// 
	// 	if(Posy_txt_Cir==0)
	// 	{
	// 		Posy_txt_Cir=m_MainRect.Height()*0.46;		
	// 
	// 	}
	// 	else Posy_txt_Cir=Posy_txt_Cir;
	// 
	// 
	// 	//draw circle
	// 	//draw information 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (CirROI_chck[i]>0)
	// 		{
	// 			//
	// 			Posy_txt_Cir=Posy_txt+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Circle ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 			// count
	// 			text_infor.Format("%d",int(CirROI_Cnt[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(CirROI_Pixel[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(CirROI_Cnt[i])-m_bg_cnt*CirROI_Pixel[i];
	// 			
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt_Cir+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			Posy_txt_Poly=Posy_txt_Cir;
	// 		}
	// 	}
	// 
	// 
	// 
	// 	//draw poly
	// 
	// 
	// 	if(Posy_txt_Poly==0)
	// 	{
	// 		
	// 		Posy_txt_Poly=Posy_txt_Cir;
	// 
	// 	}
	// 	else Posy_txt_Poly=Posy_txt_Poly;
	// 
	// 
	// 
	// 
	// 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (PolyROI_chck[i]>0)
	// 		{
	// 			//
	// 			Posy_txt=Posy_txt_Poly+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Polygon ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 			// count
	// 			text_infor.Format("%d",int(PolyROI_Cnt[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(PolyROI_Pixel[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(PolyROI_Cnt[i])-m_bg_cnt*PolyROI_Pixel[i];
	// 
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			
	// 		}
	// 	}
	// 
	// 
	// 
	// 
	// 	delete [] wcString;

}
void CImgAnaDetailBG::DrawInfor2(Graphics* _G )
{
	// 	
	// 	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	// 	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	// 
	// 	int Posy_txt=0;
	// 	int Posx_txt=0;
	// 	int Posx_txt1=0;
	// 	int Posy_txt_Cir=0;
	// 	int Posy_txt_Poly=0;	
	// 
	// 	Posx_txt=m_MainRect.right*0.55;
	// 	Posx_txt1=Posx_txt+150;
	// 
	// 	CString text_infor;
	// 	CString XAxisName;
	// 
	// 	WCHAR *wcString = new WCHAR[1000];
	// 
	// 	Posy_txt=m_MainRect.Height()*0.46;
	// 
	// 	//draw information 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (RectROI_chck2[i]>0)
	// 		{
	// 			//
	// 			Posy_txt=m_MainRect.Height()*0.46+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Rectangle ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 			// count
	// 			text_infor.Format("%d",int(RectROI_Cnt2[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(RectROI_Pixel2[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(RectROI_Cnt2[i])-m_bg_cnt2*RectROI_Pixel2[i];
	// 
	// 			
	// 			
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			Posy_txt_Cir=Posy_txt;
	// 		}
	// 	}
	// 
	// 	if(Posy_txt_Cir==0)
	// 	{
	// 		Posy_txt_Cir=m_MainRect.Height()*0.46;		
	// 
	// 	}
	// 	else Posy_txt_Cir=Posy_txt_Cir;
	// 
	// 
	// 	//draw circle
	// 	//draw information 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (CirROI_chck2[i]>0)
	// 		{
	// 			//
	// 			Posy_txt_Cir=Posy_txt+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Circle ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 			// count
	// 			text_infor.Format("%d",int(CirROI_Cnt2[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(CirROI_Pixel2[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt_Cir),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(CirROI_Cnt2[i])-m_bg_cnt2*CirROI_Pixel2[i];
	// 
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt_Cir+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			Posy_txt_Poly=Posy_txt_Cir;
	// 		}
	// 	}
	// 
	// 
	// 
	// 	//draw poly
	// 
	// 
	// 	if(Posy_txt_Poly==0)
	// 	{
	// 
	// 		Posy_txt_Poly=Posy_txt_Cir;
	// 
	// 	}
	// 	else Posy_txt_Poly=Posy_txt_Poly;
	// 
	// 
	// 
	// 
	// 
	// 	for (int i=0;i<16;i++)
	// 	{
	// 		if (PolyROI_chck2[i]>0)
	// 		{
	// 			//
	// 			Posy_txt=Posy_txt_Poly+(i+1)*20*2;		
	// 
	// 			XAxisName.Format("%d",i+1);
	// 			XAxisName="Polygon ROI "+XAxisName+": ";
	// 			text_infor.Format(_T("%s"),XAxisName);
	// 			int maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 			// count
	// 			text_infor.Format("%d",int(PolyROI_Cnt2[i]));
	// 			text_infor="Counts: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			text_infor.Format("%d",int(PolyROI_Pixel2[i]));
	// 			text_infor="No. Pixels: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1+150,Posy_txt),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 			//number pixel
	// 			float snb1=double(PolyROI_Cnt2[i])-m_bg_cnt2*PolyROI_Pixel2[i];
	// 
	// 			text_infor.Format("%.2f",snb1);
	// 			text_infor="ROI Counts - BG count: "+text_infor;
	// 
	// 			maxLenW = text_infor.GetLength() * 2;
	// 
	// 			MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );
	// 
	// 			_G->DrawString(wcString,-1,&font,PointF(Posx_txt1,Posy_txt+20),&SolidBrush(Color(220,220,220)));
	// 			text_infor.ReleaseBuffer();
	// 
	// 
	// 		}
	// 	}
	// 
	// 
	// 
	// 
	// 	delete [] wcString;

}
void CImgAnaDetailBG::Print()
{
	CDC dc;
	CPrintDialog printDlg(FALSE);

	if (printDlg.DoModal() != IDOK)             // Get printer settings from user
		return;

	dc.Attach(printDlg.GetPrinterDC());         // attach a printer DC
	dc.m_bPrinting = TRUE;

	CString strTitle;
	strTitle.LoadString(AFX_IDS_APP_TITLE);

	DOCINFO di;                                 // Initialize print doc details
	memset(&di, 0, sizeof (DOCINFO));
	di.cbSize = sizeof (DOCINFO);
	di.lpszDocName = strTitle;

	BOOL bPrintingOK = dc.StartDoc(&di);        // Begin a new print job

	CPrintInfo Info;
	Info.m_rectDraw.SetRect(0,0, dc.GetDeviceCaps(HORZRES), dc.GetDeviceCaps(VERTRES));

	OnBeginPrinting(&dc, &Info);                // Initialize printing

	for (UINT page = Info.GetMinPage(); page <= Info.GetMaxPage() && bPrintingOK; page++)
	{
		dc.StartPage();                         // begin new page
		Info.m_nCurPage = page;	


		OnPrint_Onepage(&dc, &Info);

		bPrintingOK = (dc.EndPage() > 0);       // end page
	}

	OnEndPrinting(&dc, &Info);  

	if (bPrintingOK)
		dc.EndDoc();                            // end a print job
	else
		dc.AbortDoc();                          // abort job.

	dc.Detach();                     


}
void CImgAnaDetailBG::OnPrint_Onepage(CDC* pDC, CPrintInfo* pInfo) 
{
	if (!pDC || !pInfo) return;	
	CRect rectDraw=pInfo->m_rectDraw;

	HDC hDC=pDC->GetSafeHdc();	

	CRect rect=rectDraw;

	double ratio1=double(rect.Width())/double(2550);
	double ratio2=double(rect.Height())/double(3300);
	double ratio=max(ratio1,ratio2);



	//print function
	SetBkMode(hDC,TRANSPARENT);	
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 60*ratio;

	lf.lfWeight=FW_BOLD;

	HFONT hFont = CreateFontIndirect(&lf);

	HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);

	CString XAxisName="Frame Comparison Detail";

	SIZE sizeText;	
	GetTextExtentPoint32(hDC, XAxisName, XAxisName.GetLength(), &sizeText);


	TextOut(hDC, rect.Width()/2-sizeText.cx/2, rect.top/2 + sizeText.cy, XAxisName, XAxisName.GetLength());

	int Posy=rect.top/2 + sizeText.cy+sizeText.cy*2;
	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);



	//*************************************
	//print information

	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 40*ratio;

	lf.lfWeight=FW_NORMAL;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont); 



	CRect rectOut(rectDraw.left+100,rectDraw.top+100,rectDraw.right-100,rectDraw.bottom-100);

	CBitmap bmp;
	int wi,hi;
	BITMAP bi;

	HBITMAP hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("patientinfor.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	HDC hdcTemp = CreateCompatibleDC(hDC);
	SelectObject(hdcTemp,hbitmap);

	bmp.Attach(hbitmap);		
	bmp.GetBitmap(&bi);	
	wi=bi.bmWidth;
	hi=bi.bmHeight;	
	bmp.DeleteObject();

	BitBlt(hDC,rectOut.left,Posy,rectOut.Width(),hi,hdcTemp,0,0,SRCCOPY);

	//update position
	Posy=Posy+hi;

	//read information
	//structure of file:
	// id-name-studyname-dob-studydate-sex-series
	//save patient infor into file

	char* str2=new char[100];
	CString m_infor[7];

	FILE *f;
	f=fopen(_T("PatientInfor1.txt"),"r");

	int count=0;
	CString Stt;

	while(fgets(str2,1000,f))
	{
		Stt=CString(str2);
		m_infor[count]=(Stt);
		count=count+1;
	}

	fclose(f);

	FILE *f2;
	f2=fopen(_T("CamParaStt.txt"),"r");

	CString m_StringCamPara[5];
	count=0;

	while(fgets(str2,1000,f2))
	{
		m_StringCamPara[count]=CString(str2);
		count=count+1;
	}
	fclose(f2);



	CString m_stringInfor[5];
	f=fopen(_T("SeriesInforTabStt.txt"),"r");
	count=0;

	while(fgets(str2,1000,f))
	{
		m_stringInfor[count]=CString(str2);
		count=count+1;
	}

	fclose(f);

	int dist=rectOut.Width()*0.25;

	Posy=Posy+20*ratio;
	XAxisName ="Patient Name: ";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength()); 	
	XAxisName =m_infor[1];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength()); 	

	XAxisName ="Patient ID No: ";
	TextOut(hDC,rectOut.left+rectOut.Width()/2,Posy,XAxisName,XAxisName.GetLength());	
	XAxisName=m_infor[0];
	TextOut(hDC,rectOut.left+rectOut.Width()/2+dist,Posy,XAxisName,XAxisName.GetLength());

	Posy=Posy+20*ratio+lf.lfHeight;
	XAxisName ="Date of Birth : ";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_infor[3];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength());

	XAxisName ="Gender :";
	TextOut(hDC,rectOut.left+rectOut.Width()/2,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_infor[5];
	TextOut(hDC,rectOut.left+rectOut.Width()/2+dist,Posy,XAxisName,XAxisName.GetLength());


	Posy=Posy+lf.lfHeight*2;

	hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("clinical infor.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	SelectObject(hdcTemp,hbitmap);
	//BitBlt(hdc,rectOut.left,rectOut.Height()*13.5/30,rectOut.Width(),rectOut.Height()*4/30,hdcTemp,0,0,SRCCOPY);
	bmp.Attach(hbitmap);		
	bmp.GetBitmap(&bi);	
	wi=bi.bmWidth;
	hi=bi.bmHeight;	
	bmp.DeleteObject();
	BitBlt(hDC,rectOut.left,Posy,rectOut.Width(),hi,hdcTemp,0,0,SRCCOPY);

	Posy=Posy+hi;

	Posy=Posy+20*ratio;


	XAxisName ="Organ Scan :";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_stringInfor[4];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength());


	XAxisName ="Study Name :";
	TextOut(hDC,rectOut.left+rectOut.Width()/2,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_infor[2];
	TextOut(hDC,rectOut.left+rectOut.Width()/2+dist,Posy,XAxisName,XAxisName.GetLength());

	Posy=Posy+20*ratio+lf.lfHeight;
	XAxisName ="Date of Study :";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_infor[4];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength());

	XAxisName ="Series :";
	TextOut(hDC,rectOut.left+rectOut.Width()/2,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_stringInfor[0];
	TextOut(hDC,rectOut.left+rectOut.Width()/2+dist,Posy,XAxisName,XAxisName.GetLength());

	Posy=Posy+20*ratio+lf.lfHeight;
	XAxisName ="Technologist :";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_stringInfor[1];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength());

	XAxisName ="Reading Physician :";
	TextOut(hDC,rectOut.left+rectOut.Width()/2,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_stringInfor[2];
	TextOut(hDC,rectOut.left+rectOut.Width()/2+dist,Posy,XAxisName,XAxisName.GetLength());

	//pDC->TextOut(rectOut.left,rectOut.Height()*17/30,"Reading Physician :");

	Posy=Posy+20*ratio+lf.lfHeight;
	XAxisName ="Referring Physician :";
	TextOut(hDC,rectOut.left,Posy,XAxisName,XAxisName.GetLength());
	XAxisName=m_stringInfor[3];
	TextOut(hDC,rectOut.left+dist,Posy,XAxisName,XAxisName.GetLength());

	//update
	Posy=Posy+lf.lfHeight*2;
	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	//******************end*************************






	if (m_dual_play==TRUE)
	{
		//insert frame 1
		if (m_Frame_graph1.nFrame1>=0)
		{
			CRect rect1=CRect(rectOut.left,Posy,rectOut.left+rectOut.Width()*0.45,rectOut.bottom);
			DrawROI_Infor_Print_Onpage(hDC,rect1,ratio);
		}

		//insert frame 2
		if (m_Frame_graph2.nFrame1>=0)
		{
			CRect rect1=CRect(rectOut.right*0.55,Posy,rectOut.right*0.55+rectOut.Width()*0.45,rectOut.bottom);
			DrawROI_Infor_Print_Onpage1(hDC,rect1,ratio);
		}
	}

	else
	{
		//insert frame 1
		if (m_Frame_graph1.nFrame1>=0)
		{
			CRect rect1=CRect(rectOut.left,Posy,rectOut.left+rectOut.Width()*0.45,rectOut.bottom);
			DrawROI_Infor_Print_Onpage(hDC,rect1,ratio);
		}
	}

	//date print
	lf.lfWeight=FW_NORMAL;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);


	COleDateTime datePrint=COleDateTime::GetCurrentTime();

	CString date1=datePrint.Format(LOCALE_NOUSEROVERRIDE|VAR_VALIDDATE,LOCALE_NEUTRAL);

	date1=datePrint.Format(_T("%Y/%m/%d"));

	int m1=strlen(date1);
	date1="Date  Print: "+date1;
	GetTextExtentPoint32(hDC, date1, date1.GetLength(), &sizeText);


	TextOut(hDC,rectOut.right-sizeText.cx-30*ratio-date1.GetLength(),rectDraw.bottom-sizeText.cy,date1,date1.GetLength());


	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	DeleteDC(hdcTemp);
	DeleteObject(hbitmap);




}


void CImgAnaDetailBG::OnBeginPrinting(CDC *pDC, CPrintInfo *pInfo)
{
	ASSERT(pDC && pInfo);
	if (!pDC || !pInfo) return;

	// Get a DC for the current window (will be a screen DC for print previewing)
	CDC *pCurrentDC = GetDC();        // will have dimensions of the client area
	if (!pCurrentDC) return;

	pInfo->SetMaxPage(1);
	pInfo->m_nCurPage = 1;                        // start printing at page# 1


}

void CImgAnaDetailBG::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
	// init graph display

}

void CImgAnaDetailBG::DrawROI_Infor_Print_Onpage(HDC hDC,CRect rect,double ratio)
{
	CBitmap bmp;
	int wi,hi;
	BITMAP bi;
	HBITMAP hbitmap ;
	HDC hdcTemp = CreateCompatibleDC(hDC);
	//SelectObject(hdcTemp,hbitmap);		

	CString XAxisName;

	SetBkMode(hDC, TRANSPARENT);
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 40*ratio;

	lf.lfWeight=FW_BOLD;

	HFONT hFont = CreateFontIndirect(&lf);

	HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);


	int Posy=rect.top;
	XAxisName ="Frame 1";
	TextOut(hDC,rect.left+rect.Width()*0.5,Posy,XAxisName,XAxisName.GetLength());

	Posy=Posy+lf.lfHeight;

	hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("Frame1_Comparison.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	SelectObject(hdcTemp,hbitmap);
	//BitBlt(hdc,rectOut.left,rectOut.Height()*13.5/30,rectOut.Width(),rectOut.Height()*4/30,hdcTemp,0,0,SRCCOPY);
	bmp.Attach(hbitmap);		
	bmp.GetBitmap(&bi);	
	wi=bi.bmWidth;
	hi=bi.bmHeight;	
	bmp.DeleteObject();
	StretchBlt(hDC,rect.left,Posy,rect.Width(),rect.Width()*160/260,hdcTemp,0,0,wi,hi,SRCCOPY);

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);


	Posy=Posy+rect.Width()*160/260;
	Posy=Posy+20*ratio;
	//print ROI information

	lf.lfWeight=FW_NORMAL;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont);

	//
	CString  str="Date Acq.: "+m_Frame_graph1.m_acq_date;
	//str=str+"      "+m_Frame_graph1.TimeFrame;

	XAxisName=str;

	TextOut(hDC,rect.left,Posy,XAxisName,XAxisName.GetLength());

	str=m_Frame_graph1.TimeFrame;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength());



	Posy=Posy+lf.lfHeight+20*ratio;
	//draw Background
	str.Format("%.2f",m_bg_cnt);
	str="BG count: "+str;
	str=str+"( average of array 10x10 pixel)";
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength());

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);	

	lf.lfWeight=FW_BOLD;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont);


	//draw ROI information
	Posy=Posy+lf.lfHeight+50*ratio;	
	str="ROI Information :";
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);


	lf.lfWeight=FW_NORMAL;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont);


	Posy=Posy+lf.lfHeight+50*ratio;	
	str.Format("%.2f",TotalCnt_roi1);
	str ="Total Counts: "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//total pixl
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Totalpixel_roi1);
	str ="Total Pixels: "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//maximum
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Max_roi1);
	str ="Maximum : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//minximum
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Min_roi1);
	str ="Minimum : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Average
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Avg_roi1);
	str ="Average : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Variance
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Var_roi1);
	str ="Variance : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//Standard Deviation 
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Std_roi1);
	str ="Standard Deviation : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//Median
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Median_roi1);
	str ="Median : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Size
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Size_roi1);
	str ="Size(mm2): "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 




	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	DeleteDC(hdcTemp);
	DeleteObject(hbitmap);





}
void CImgAnaDetailBG::DrawROI_Infor_Print_Onpage1(HDC hDC,CRect rect,double ratio)
{
	CBitmap bmp;
	int wi,hi;
	BITMAP bi;
	HBITMAP hbitmap ;
	HDC hdcTemp = CreateCompatibleDC(hDC);
	//SelectObject(hdcTemp,hbitmap);		

	CString XAxisName;

	SetBkMode(hDC, TRANSPARENT);
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 40*ratio;

	lf.lfWeight=FW_BOLD;

	HFONT hFont = CreateFontIndirect(&lf);

	HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);


	int Posy=rect.top;
	XAxisName ="Frame 2";
	TextOut(hDC,rect.left+rect.Width()*0.5,Posy,XAxisName,XAxisName.GetLength());

	Posy=Posy+lf.lfHeight;

	hbitmap =(HBITMAP)::LoadImage(AfxGetInstanceHandle(),_T("Frame2_Comparison.bmp"),IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);
	SelectObject(hdcTemp,hbitmap);
	//BitBlt(hdc,rectOut.left,rectOut.Height()*13.5/30,rectOut.Width(),rectOut.Height()*4/30,hdcTemp,0,0,SRCCOPY);
	bmp.Attach(hbitmap);		
	bmp.GetBitmap(&bi);	
	wi=bi.bmWidth;
	hi=bi.bmHeight;	
	bmp.DeleteObject();
	StretchBlt(hDC,rect.left,Posy,rect.Width(),rect.Width()*160/260,hdcTemp,0,0,wi,hi,SRCCOPY);

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);


	Posy=Posy+rect.Width()*160/260;
	Posy=Posy+20*ratio;
	//print ROI information

	lf.lfWeight=FW_NORMAL;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont);

	//
	CString  str="Date Acq.: "+m_Frame_graph2.m_acq_date;
	//str=str+"      "+m_Frame_graph1.TimeFrame;

	XAxisName=str;

	TextOut(hDC,rect.left,Posy,XAxisName,XAxisName.GetLength());

	str=m_Frame_graph2.TimeFrame;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength());


	Posy=Posy+lf.lfHeight+20*ratio;
	//draw Background
	str.Format("%.2f",m_bg_cnt2);
	str="BG count: "+str;
	str=str+"( average of array 10x10 pixel)";
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength());

	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);	



	lf.lfWeight=FW_BOLD;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);


	//draw ROI information
	Posy=Posy+lf.lfHeight+50*ratio;	
	str="ROI Information :";
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);


	lf.lfWeight=FW_NORMAL;

	hFont = CreateFontIndirect(&lf);

	hOldFont = (HFONT)SelectObject(hDC, hFont);


	Posy=Posy+lf.lfHeight+50*ratio;	
	str.Format("%.2f",TotalCnt_roi2);
	str ="Total Counts: "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//total pixl
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Totalpixel_roi2);
	str ="Total Pixels: "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//maximum
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Max_roi2);
	str ="Maximum : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//minximum
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Min_roi2);
	str ="Minimum : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Average
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Avg_roi2);
	str ="Average : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Variance
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Var_roi2);
	str ="Variance : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//Standard Deviation 
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Std_roi2);
	str ="Standard Deviation : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 

	//Median
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Median_roi2);
	str ="Median : "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 


	//Size
	Posy=Posy+lf.lfHeight+20*ratio;	
	str.Format("%.2f",Size_roi2);
	str ="Size(mm2): "+str;
	XAxisName=str;
	TextOut(hDC,rect.left,Posy+lf.lfHeight+20*ratio,XAxisName,XAxisName.GetLength()); 




	// DELETE FONT
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	DeleteDC(hdcTemp);
	DeleteObject(hbitmap);






}

// void CImgAnaDetailBG::GrayUpdate_MouseMove(CPoint point)
// {	
// 	if (Mou_Drag_Gray_Ctrl)
// 	{
// 		if(CRect(m_gray_in.rect.right,m_gray_in.rect.top,m_gray_out.rect.left,m_gray_out.rect.bottom).PtInRect(point))
// 		{
// 
// 			CRect rect_tmp;
// 			rect_tmp=CRect(point.x-10, 
// 				m_gray_ctrl.rect.top,
// 				point.x+10,
// 				m_gray_ctrl.rect.bottom);
// 
// 			//if (m_gray_in.rect.right<rect_tmp.left&&(rect_tmp.right<m_gray_out.rect.left))
// 			{
// 
// 
// 				m_gray_ctrl.rect=CRect(rect_tmp.left,rect_tmp.top,rect_tmp.right,rect_tmp.bottom);
// 
// 				int deltax=m_gray_ctrl.rect.left-(m_gray_in.rect.left+(m_gray_out.rect.left-m_gray_in.rect.right)/2);
// 				//int deltax=rect_tmp.left-m_gray_ctrl.rect.left;
// 
// 				if (abs(deltax)>=5) //brighter
// 				{
// 					double GrayIndx1=double(deltax)*double(m_Frame_graph1.MaxCnt_pdata)/(double(m_gray_out.rect.left-m_gray_in.rect.right));
// 
// 					for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
// 					{
// 
// 						unsigned short m_tem=m_Frame_graph1.pData[i];				
// 
// 						if (m_tem>0&&m_tem<m_Frame_graph1.MaxCnt_pdata)
// 						{					
// 							int m_tem1=int(m_tem)+GrayIndx1;	
// 							if (m_tem1<=0)
// 							{
// 
// 								m_tem1=0;
// 							}
// 							if(m_tem1>=m_Frame_graph1.MaxCnt_pdata)
// 							{
// 								m_tem1=m_Frame_graph1.MaxCnt_pdata;
// 							}
// 
// 							m_Frame_graph1.pDatatmp[i]=unsigned short(m_tem1);	
// 						}
// 
// 
// 
// 					}					
// 
// 				}
// 
// 
// 				else if (abs(deltax)<5)
// 				{
// 					for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
// 					{
// 						m_Frame_graph1.pDatatmp[i]=m_Frame_graph1.pData[i];
// 					}	
// 				}
// 
// 					//update data
// 
// 				RedrawWindow(CRect(m_gray_out.rect.left-20,m_gray_out.rect.top-20,m_gray_out.rect.right+10,m_gray_out.rect.top));
// 				RedrawWindow(CRect(m_gray_in.rect.right,m_gray_in.rect.top,m_gray_out.rect.left,m_gray_out.rect.bottom));
// 
// 
// 				//	m_Frame_graph1.RedrawWindow();
// 				m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);		
// 
// 				m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	
// 				
// 				m_Frame_graph1.Check_Contrast=TRUE;
// 
// 				if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
// 				{
// 					if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
// 					{
// 						m_Frame_graph1.Check_Contrast=FALSE;
// 					}
// 
// 				}
// 
// 			}
// 		}
// 	}
// 
// }
// void CImgAnaDetailBG::GrayUpdate_MouseMove2(CPoint point)
// {	
// 	if (Mou_Drag_Gray_Ctrl2)
// 	{
// 		if(CRect(m_gray_in2.rect.right,m_gray_in2.rect.top,m_gray_out2.rect.left,m_gray_out2.rect.bottom).PtInRect(point))
// 		{
// 
// 			CRect rect_tmp;
// 			rect_tmp=CRect(point.x-10, 
// 				m_gray_ctrl2.rect.top,
// 				point.x+10,
// 				m_gray_ctrl2.rect.bottom);
// 
// 			//if (m_gray_in.rect.right<rect_tmp.left&&(rect_tmp.right<m_gray_out.rect.left))
// 			{
// 				m_gray_ctrl2.rect=CRect(rect_tmp.left,rect_tmp.top,rect_tmp.right,rect_tmp.bottom);
// 
// 				int deltax=m_gray_ctrl2.rect.left-(m_gray_in2.rect.left+(m_gray_out2.rect.left-m_gray_in2.rect.right)/2);
// 				//int deltax=rect_tmp.left-m_gray_ctrl.rect.left;
// 
// 				if (abs(deltax)>=5) //brighter
// 				{
// 					double GrayIndx1=double(deltax)*double(m_Frame_graph2.MaxCnt_pdata)/(double(m_gray_out2.rect.left-m_gray_in2.rect.right));
// 
// 					for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
// 					{
// 
// 						unsigned short m_tem=m_Frame_graph2.pData[i];				
// 
// 						if (m_tem>0&&m_tem<m_Frame_graph2.MaxCnt_pdata)
// 						{					
// 							int m_tem1=int(m_tem)+GrayIndx1;	
// 							if (m_tem1<=0)
// 							{
// 
// 								m_tem1=0;
// 							}
// 							if(m_tem1>=m_Frame_graph2.MaxCnt_pdata)
// 							{
// 								m_tem1=m_Frame_graph2.MaxCnt_pdata;
// 							}
// 
// 							m_Frame_graph2.pDatatmp[i]=unsigned short(m_tem1);	
// 						}
// 
// 
// 
// 					}					
// 
// 				}
// 
// 
// 				else if (abs(deltax)<5)
// 				{
// 					for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
// 					{
// 						m_Frame_graph2.pDatatmp[i]=m_Frame_graph2.pData[i];
// 					}	
// 				}
// 
// 				//update data
// 
// 				RedrawWindow(CRect(m_gray_out2.rect.left-20,m_gray_out2.rect.top-20,m_gray_out2.rect.right+10,m_gray_out2.rect.top));
// 				RedrawWindow(CRect(m_gray_in2.rect.right,m_gray_in2.rect.top,m_gray_out2.rect.left,m_gray_out2.rect.bottom));
// 
// 
// 				//	m_Frame_graph1.RedrawWindow();
// 				m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);		
// 
// 				m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	
// 
// 				m_Frame_graph2.Check_Contrast=TRUE;
// 
// 				if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
// 				{
// 					if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
// 					{
// 						m_Frame_graph2.Check_Contrast=FALSE;
// 					}
// 
// 				}
// 
// 			}
// 		}
// 	}
// 
// }
void CImgAnaDetailBG::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if (m_Frame_graph1.nFrame1>=0)
	{	

		if (m_zoom_ctrl.rect.PtInRect(point))
		{
			Mou_Drag_Zoo_Ctrl=TRUE;		
			//Drag_Pt=point; 
		}

	}


	if (m_Frame_graph2.nFrame1>=0)
	{	

		if (m_zoom_ctrl2.rect.PtInRect(point))
		{
			Mou_Drag_Zoo_Ctrl2=TRUE;		
			//Drag_Pt=point; 
		}

	}

	// 	if (m_Frame_graph1.nFrame1>=0)
	// 	{	
	// 
	// 		if (m_zoom_ctrl.rect.PtInRect(point))
	// 		{
	// 			Mou_Drag_Zoo_Ctrl=TRUE;		
	// 			//Drag_Pt=point; 
	// 		}
	// 
	// 	}

	CWnd::OnLButtonDown(nFlags, point);
}

// void CImgAnaDetailBG::GrayContrl(CPoint point)
// {
// 	//gray scale from O to 255
// 	//step=5
// 
// 
// 	int m_ck=0;
// 	int gray_delta=0;
// 
// 	if(m_gray_out.rect.PtInRect(point))
// 	{
// 		if(m_gray_in.rect.right-10<m_gray_ctrl.rect.left&&(m_gray_ctrl.rect.right<m_gray_out.rect.left))
// 		{		
// 			GrayIndx=GrayIndx+2;
// 			gray_delta=2;
// 			m_ck=1;
// 
// 		}
// 	}
// 
// 	//gray_in_control
// 
// 	if (m_gray_in.rect.PtInRect(point))
// 	{
// 		if(m_gray_in.rect.right<m_gray_ctrl.rect.left&&(m_gray_ctrl.rect.right-10<m_gray_out.rect.left))
// 		{
// 
// 			GrayIndx=GrayIndx-2;
// 			gray_delta=-2;
// 			m_ck=1;
// 
// 		}
// 	}
// 
// 	//start
// 
// 
// 	if (m_ck==1)
// 	{
// 
// 
// 
// 		CRect rect_tmp;
// 		rect_tmp=CRect(m_gray_ctrl.rect.left+gray_delta,m_gray_in.rect.top,	m_gray_ctrl.rect.left+20+gray_delta,m_gray_in.rect.bottom);	
// 		{
// 
// 
// 			m_gray_ctrl.rect=CRect(rect_tmp.left,rect_tmp.top,rect_tmp.right,rect_tmp.bottom);
// 
// 			int deltax=(m_gray_ctrl.rect.right+m_gray_ctrl.rect.left)/2-((m_gray_in.rect.left+m_gray_in.rect.right)/2+(m_gray_out.rect.right-m_gray_in.rect.left)/2);
// 
// 			if (abs(deltax)>=5) //brighter
// 			{
// 				double GrayIndx1=double(deltax*double(m_Frame_graph1.MaxCnt_pdata))/(double(m_gray_out.rect.left-m_gray_in.rect.right));
// 
// 
// 
// 				for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
// 				{
// 
// 					unsigned short m_tem=m_Frame_graph1.pData[i];				
// 
// 					if (m_tem>0&&m_tem<m_Frame_graph1.MaxCnt_pdata)
// 					{					
// 						int m_tem1=int(m_tem)+GrayIndx1;	
// 						if (m_tem1<=0)
// 						{
// 
// 							m_tem1=0;
// 						}
// 						if(m_tem1>=m_Frame_graph1.MaxCnt_pdata)
// 						{
// 							m_tem1=m_Frame_graph1.MaxCnt_pdata;
// 						}
// 
// 						m_Frame_graph1.pDatatmp[i]=unsigned short(m_tem1);	
// 					}
// 
// 				}	
// 
// 			
// 			}
// 
// 
// 			else if (abs(deltax)<5)
// 			{
// 				for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
// 				{
// 					m_Frame_graph1.pDatatmp[i]=m_Frame_graph1.pData[i];
// 				}	
// 
// 
// 			}
// 
// 
// 			RedrawWindow(CRect(m_gray_out.rect.left-20,m_gray_out.rect.top-20,m_gray_out.rect.right+10,m_gray_out.rect.top));
// 			RedrawWindow(CRect(m_gray_in.rect.right,m_gray_in.rect.top,m_gray_out.rect.left,m_gray_out.rect.bottom));
// 
// 
// 			//m_Frame_graph1.RedrawWindow();
// 			m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);	
// 
// 
// 			m_Frame_graph1.Chck_Redraw_Wnd=TRUE;
// 
// 			m_Frame_graph1.Check_Contrast=TRUE;
// 
// 			if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
// 			{
// 				if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
// 				{
// 					m_Frame_graph1.Check_Contrast=FALSE;
// 				}
// 				
// 			}
// 		}		
// 	}
// 
// 
// }
// void CImgAnaDetailBG::GrayContrl2(CPoint point)
// {
// 	//gray scale from O to 255
// 	//step=5
// 
// 
// 	int m_ck=0;
// 	int gray_delta=0;
// 
// 	if(m_gray_out2.rect.PtInRect(point))
// 	{
// 		if(m_gray_in2.rect.right-10<m_gray_ctrl2.rect.left&&(m_gray_ctrl2.rect.right<m_gray_out2.rect.left))
// 		{		
// 			GrayIndx=GrayIndx+2;
// 			gray_delta=2;
// 			m_ck=1;
// 
// 		}
// 	}
// 
// 	//gray_in_control
// 
// 	if (m_gray_in2.rect.PtInRect(point))
// 	{
// 		if(m_gray_in2.rect.right<m_gray_ctrl2.rect.left&&(m_gray_ctrl2.rect.right-10<m_gray_out2.rect.left))
// 		{
// 
// 			GrayIndx=GrayIndx-2;
// 			gray_delta=-2;
// 			m_ck=1;
// 
// 		}
// 	}
// 
// 	//start
// 
// 
// 	if (m_ck==1)
// 	{
// 
// 
// 
// 		CRect rect_tmp;
// 		rect_tmp=CRect(m_gray_ctrl2.rect.left+gray_delta,m_gray_in2.rect.top,	m_gray_ctrl2.rect.left+20+gray_delta,m_gray_in2.rect.bottom);	
// 		{
// 
// 
// 			m_gray_ctrl2.rect=CRect(rect_tmp.left,rect_tmp.top,rect_tmp.right,rect_tmp.bottom);
// 
// 			int deltax=(m_gray_ctrl2.rect.right+m_gray_ctrl2.rect.left)/2-((m_gray_in2.rect.left+m_gray_in2.rect.right)/2+(m_gray_out2.rect.right-m_gray_in2.rect.left)/2);
// 
// 			if (abs(deltax)>=5) //brighter
// 			{
// 				double GrayIndx1=double(deltax*double(m_Frame_graph2.MaxCnt_pdata))/(double(m_gray_out2.rect.left-m_gray_in2.rect.right));
// 
// 
// 
// 				for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
// 				{
// 
// 					unsigned short m_tem=m_Frame_graph2.pData[i];				
// 
// 					if (m_tem>0&&m_tem<m_Frame_graph2.MaxCnt_pdata)
// 					{					
// 						int m_tem1=int(m_tem)+GrayIndx1;	
// 						if (m_tem1<=0)
// 						{
// 
// 							m_tem1=0;
// 						}
// 						if(m_tem1>=m_Frame_graph2.MaxCnt_pdata)
// 						{
// 							m_tem1=m_Frame_graph2.MaxCnt_pdata;
// 						}
// 
// 						m_Frame_graph2.pDatatmp[i]=unsigned short(m_tem1);	
// 					}
// 
// 				}	
// 
// 
// 			}
// 
// 
// 			else if (abs(deltax)<5)
// 			{
// 				for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
// 				{
// 					m_Frame_graph2.pDatatmp[i]=m_Frame_graph2.pData[i];
// 				}	
// 
// 
// 			}
// 
// 
// 			RedrawWindow(CRect(m_gray_out2.rect.left-20,m_gray_out2.rect.top-20,m_gray_out2.rect.right+10,m_gray_out2.rect.top));
// 			RedrawWindow(CRect(m_gray_in2.rect.right,m_gray_in2.rect.top,m_gray_out2.rect.left,m_gray_out2.rect.bottom));
// 
// 
// 			//m_Frame_graph1.RedrawWindow();
// 			m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);	
// 
// 
// 			m_Frame_graph2.Chck_Redraw_Wnd=TRUE;
// 
// 			m_Frame_graph2.Check_Contrast=TRUE;
// 
// 			if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
// 			{
// 				if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
// 				{
// 					m_Frame_graph2.Check_Contrast=FALSE;
// 				}
// 
// 			}
// 		}		
// 	}
// 
// 
// }
void CImgAnaDetailBG::LoadROI_Frame1(CString name1)
{
	float *Postmp=new float[200];

	for (int i=0;i<200;i++)
	{
		Postmp[i]=0;
	}

	FILE *f;

	f=fopen(name1,"rb");

	if(f != NULL)
	{
		int cnt=0;

		while(!feof(f))
		{
			float m1;				
			fread(&m1,1,sizeof(float),f);	
			Postmp[cnt]=m1;
			cnt=cnt+1;
		}

		fclose(f);

		//check file
		//process with Rectangle ROI
		if (Postmp[0]==1111)
		{
			m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][0].x=Postmp[1];
			m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][0].y=Postmp[2];
			m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][1].x=Postmp[3];
			m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][1].y=Postmp[4];

			m_Frame_graph1.Rect_Color[m_Frame_graph1.NoRoiRect]=m_Frame_graph1.Rect_Color_DB[m_Frame_graph1.NoRoiRect];

			m_Frame_graph1.DrawROIRect(m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][0], m_Frame_graph1.RectPtArr[m_Frame_graph1.NoRoiRect][1],m_Frame_graph1.NoRoiRect);

			m_Frame_graph1.NoRoiRect=m_Frame_graph1.NoRoiRect+1;

		}
		//process with Circle ROI
		else if (Postmp[0]==2222)
		{
			m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][0].x=Postmp[1];
			m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][0].y=Postmp[2];
			m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][1].x=Postmp[3];
			m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][1].y=Postmp[4];

			m_Frame_graph1.Cir_Color[m_Frame_graph1.NoRoiCir]=m_Frame_graph1.Cir_Color_DB[m_Frame_graph1.NoRoiCir];

			m_Frame_graph1.DrawCircle(m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][0], m_Frame_graph1.CirPtArr[m_Frame_graph1.NoRoiCir][1],2,m_Frame_graph1.NoRoiCir);

			m_Frame_graph1.NoRoiCir=m_Frame_graph1.NoRoiCir+1;

		}
		//process with Poly ROI
		else if (Postmp[0]==3333)
		{

			int cnt1=1;

			int m1=Postmp[1];


			for(int i=0;i<m1;i++)
			{
				m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i].x=Postmp[i*2+2];	
				m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i].y=Postmp[i*2+1+2];

			}

			m_Frame_graph1.SaveNoPoly[m_Frame_graph1.NoPoly]=m1;

			m_Frame_graph1.Poly_Color[m_Frame_graph1.NoPoly]=m_Frame_graph1.Poly_Color_DB[m_Frame_graph1.NoPoly];


			for (int i=0;i<m_Frame_graph1.SaveNoPoly[m_Frame_graph1.NoPoly];i++)
			{
				if (i==m_Frame_graph1.SaveNoPoly[m_Frame_graph1.NoPoly]-1)
				{
					m_Frame_graph1.DrawLine(m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i],m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][0],m_Frame_graph1.NoPoly);
				}
				else
				{
					m_Frame_graph1.DrawLine(m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i],m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i+1],m_Frame_graph1.NoPoly);
				}
			}


			m_Frame_graph1.NoPoly=m_Frame_graph1.NoPoly+1;



		}
		else
		{
			MessageBox("Please select ROI file is correctly!", "Confirmation", MB_OK);
		}
	}


	/*	//first:load 
	FILE *f;	
	CString NameROI_Rect=name1+"_"+"ROIRect.bin";

	//check RECT ROI
	f=fopen(NameROI_Rect,"rb");

	if(f != NULL)
	{
	int cnt=0;	
	while(!feof(f))
	{
	float m1;				
	fread(&m1,1,sizeof(float),f);	
	Postmp[cnt]=m1;
	cnt=cnt+1;
	}
	for (int i=0;i<cnt/4;i++)
	{
	m_Frame_graph1.RectPtArr[i][0].x=Postmp[i*4];
	m_Frame_graph1.RectPtArr[i][0].y=Postmp[i*4+1];
	m_Frame_graph1.RectPtArr[i][1].x=Postmp[i*4+2];
	m_Frame_graph1.RectPtArr[i][1].y=Postmp[i*4+3];
	m_Frame_graph1.Rect_Color[m_Frame_graph1.NoRoiRect]=m_Frame_graph1.Rect_Color_DB[m_Frame_graph1.NoRoiRect];
	m_Frame_graph1.DrawROIRect(m_Frame_graph1.RectPtArr[i][0], m_Frame_graph1.RectPtArr[i][1],i);
	m_Frame_graph1.NoRoiRect=i+1;
	}	
	fclose(f);
	}


	//Load Circle ROI



	FILE *f1;

	CString NameROI_Cir=name1+"_"+"ROICir.bin";

	f1=fopen(NameROI_Cir,"rb");

	if(f1 != NULL)
	{
	int cnt=0;	
	while(!feof(f1))
	{
	float m1;				
	fread(&m1,1,sizeof(float),f1);	
	Postmp[cnt]=m1;
	cnt=cnt+1;
	}
	for (int i=0;i<cnt/4;i++)
	{
	m_Frame_graph1.CirPtArr[i][0].x=Postmp[i*4];
	m_Frame_graph1.CirPtArr[i][0].y=Postmp[i*4+1];
	m_Frame_graph1.CirPtArr[i][1].x=Postmp[i*4+2];
	m_Frame_graph1.CirPtArr[i][1].y=Postmp[i*4+3];

	m_Frame_graph1.Cir_Color[m_Frame_graph1.NoRoiCir]=m_Frame_graph1.Cir_Color_DB[m_Frame_graph1.NoRoiCir];
	m_Frame_graph1.DrawCircle(m_Frame_graph1.CirPtArr[i][0], m_Frame_graph1.CirPtArr[i][1],2,i);
	m_Frame_graph1.NoRoiCir=i+1;
	}	

	fclose(f1);
	}


	//load polygon


	FILE *f2;

	CString NameROI_Poly=name1+"_"+"ROIPoly.bin";

	f2=fopen(NameROI_Poly,"rb");

	if(f2 != NULL)
	{
	int cnt=0;	
	while(!feof(f2))
	{
	float m1;				
	fread(&m1,1,sizeof(float),f2);	
	Postmp[cnt]=m1;
	cnt=cnt+1;
	}

	//process
	int cnt1=0;
	int NoPoly=0;

	while(cnt1<cnt-1)
	{
	int m1=Postmp[cnt1];

	for(int i=0;i<m1;i++)
	{
	m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i].x=Postmp[i*2+cnt1+1];		
	m_Frame_graph1.PolyPtArr[m_Frame_graph1.NoPoly][i].y=Postmp[i*2+1+cnt1+1];	
	}
	m_Frame_graph1.SaveNoPoly[m_Frame_graph1.NoPoly]=m1;

	m_Frame_graph1.Poly_Color[m_Frame_graph1.NoPoly]=m_Frame_graph1.Poly_Color_DB[m_Frame_graph1.NoPoly];

	m_Frame_graph1.NoPoly=m_Frame_graph1.NoPoly+1;

	cnt1=cnt1+m1*2+1;			
	}


	fclose(f2);

	//draw poly
	if(m_Frame_graph1.NoPoly>0)
	{
	for (int idexPoly=0;idexPoly<m_Frame_graph1.NoPoly;idexPoly++ )
	{
	for (int i=0;i<m_Frame_graph1.SaveNoPoly[idexPoly];i++)
	{
	if (i==m_Frame_graph1.SaveNoPoly[idexPoly]-1)
	{
	m_Frame_graph1.DrawLine(m_Frame_graph1.PolyPtArr[idexPoly][i],m_Frame_graph1.PolyPtArr[idexPoly][0],idexPoly);

	}
	else m_Frame_graph1.DrawLine(m_Frame_graph1.PolyPtArr[idexPoly][i],m_Frame_graph1.PolyPtArr[idexPoly][i+1],idexPoly);

	}

	}		

	}

	}


	/*
	//save polygon
	if (m_Frame_graph1.NoPoly>0)
	{
	//save Circle
	CString NameROI_Poly=NameROI+"_"+"ROIPoly.bin";
	float tmp;
	FILE *f;
	f=fopen(NameROI_Poly,"wb");

	for (int i=0;i<m_Frame_graph1.NoPoly;i++)
	{
	int m1=m_Frame_graph1.SaveNoPoly[i];
	tmp=m1;
	fwrite(&tmp,1,sizeof(float),f);	

	for (int j=0;j<m1;j++)
	{
	tmp=m_Frame_graph1.PolyPtArr[i][j].x;
	fwrite(&tmp,1,sizeof(float),f);

	tmp=m_Frame_graph1.PolyPtArr[i][j].y;
	fwrite(&tmp,1,sizeof(float),f);
	}					
	}


	fclose(f);
	}

	*/


	delete [] Postmp;



}


void CImgAnaDetailBG::LoadROI_Frame2(CString name1)
{
	float *Postmp=new float[200];

	for (int i=0;i<200;i++)
	{
		Postmp[i]=0;
	}

	FILE *f;

	f=fopen(name1,"rb");

	if(f != NULL)
	{
		int cnt=0;

		while(!feof(f))
		{
			float m1;				
			fread(&m1,1,sizeof(float),f);	
			Postmp[cnt]=m1;
			cnt=cnt+1;
		}

		fclose(f);

		//check file
		//process with Rectangle ROI
		if (Postmp[0]==1111)
		{
			m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][0].x=Postmp[1];
			m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][0].y=Postmp[2];
			m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][1].x=Postmp[3];
			m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][1].y=Postmp[4];

			m_Frame_graph2.Rect_Color[m_Frame_graph2.NoRoiRect]=m_Frame_graph2.Rect_Color_DB[m_Frame_graph2.NoRoiRect];

			m_Frame_graph2.DrawROIRect(m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][0], m_Frame_graph2.RectPtArr[m_Frame_graph2.NoRoiRect][1],m_Frame_graph2.NoRoiRect);

			m_Frame_graph2.NoRoiRect=m_Frame_graph2.NoRoiRect+1;

		}
		//process with Circle ROI
		else if (Postmp[0]==2222)
		{
			m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][0].x=Postmp[1];
			m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][0].y=Postmp[2];
			m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][1].x=Postmp[3];
			m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][1].y=Postmp[4];

			m_Frame_graph2.Cir_Color[m_Frame_graph2.NoRoiCir]=m_Frame_graph2.Cir_Color_DB[m_Frame_graph2.NoRoiCir];

			m_Frame_graph2.DrawCircle(m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][0], m_Frame_graph2.CirPtArr[m_Frame_graph2.NoRoiCir][1],2,m_Frame_graph2.NoRoiCir);

			m_Frame_graph2.NoRoiCir=m_Frame_graph2.NoRoiCir+1;

		}
		//process with Poly ROI
		else if (Postmp[0]==3333)
		{

			int cnt1=1;

			int m1=Postmp[1];


			for(int i=0;i<m1;i++)
			{
				m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][i].x=Postmp[i*2+2];	
				m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][i].y=Postmp[i*2+1+2];

			}

			m_Frame_graph2.SaveNoPoly[m_Frame_graph2.NoPoly]=m1;

			m_Frame_graph2.Poly_Color[m_Frame_graph2.NoPoly]=m_Frame_graph2.Poly_Color_DB[m_Frame_graph2.NoPoly];


			for (int i=0;i<m_Frame_graph2.SaveNoPoly[m_Frame_graph2.NoPoly];i++)
			{
				if (i==m_Frame_graph2.SaveNoPoly[m_Frame_graph2.NoPoly]-1)
				{
					m_Frame_graph2.DrawLine(m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][i],m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][0],m_Frame_graph2.NoPoly);
				}
				else
				{
					m_Frame_graph2.DrawLine(m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][i],m_Frame_graph2.PolyPtArr[m_Frame_graph2.NoPoly][i+1],m_Frame_graph2.NoPoly);
				}
			}


			m_Frame_graph2.NoPoly=m_Frame_graph2.NoPoly+1;



		}
		else
		{
			MessageBox("Please select ROI file is correctly!", "Confirmation", MB_OK);
		}		
	}



	delete [] Postmp;



}

void CImgAnaDetailBG::OnBnDet1()
{
	if (m_btn_det1.GetCheck())
	{
		// 		m_btn_det1.SetCheck(0);
		// 		m_btn_det2.SetCheck(1);	
		// 		m_dual_play=FALSE;
	}
	else
	{
		m_btn_det1.SetCheck(1);
		m_btn_det2.SetCheck(0);	
		m_dual_play=TRUE;

		m_Frame_graph1.nFrame1=-1;
		m_Frame_graph2.nFrame1=-1;
		m_Frame_graph1.Reset_ROI();
		m_Frame_graph2.Reset_ROI();

		ClearAll1();
		ClearAll2();
		ClearAll();

		OnSize(SIZE_RESTORED,0,0);
		RedrawWindow(m_MainRect);



	}





};
void CImgAnaDetailBG::OnBnDet2()
{
	if (m_btn_det2.GetCheck())
	{
		// 		m_btn_det2.SetCheck(0);
		// 		m_btn_det1.SetCheck(1);	
		// 			m_dual_play=TRUE;
	}
	else 
	{
		m_btn_det1.SetCheck(0);
		m_btn_det2.SetCheck(1);

		ClearAll1();
		ClearAll2();
		ClearAll();
		m_Frame_graph1.nFrame1=-1;
		m_Frame_graph2.nFrame1=-1;
		m_Frame_graph1.Reset_ROI();
		m_Frame_graph2.Reset_ROI();

		m_dual_play=FALSE;
		OnSize(SIZE_RESTORED,0,0);
		RedrawWindow(m_MainRect);
	}


};
void CImgAnaDetailBG::ZoomUpdate_MouseMove(CPoint point)
{
 	if (Mou_Drag_Zoo_Ctrl)
 	{
 		if(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom).PtInRect(point))
 		{

			m_zoom_ctrl.rect = CRect(point.x-(m_zoom_ctrl.rect.Width()/2), 
				m_zoom_ctrl.rect.top,
				point.x+(m_zoom_ctrl.rect.Width()/2),
				m_zoom_ctrl.rect.bottom);

			float deltax=(m_zoom_ctrl.rect.left+m_zoom_ctrl.rect.left)/2-(m_zoom_in.rect.right+(m_zoom_out.rect.left-m_zoom_in.rect.right)/2);



			if (deltax>0) //zooming out
			{
				Percnt=deltax*(MaxZoo-100)/(m_zoom_out.rect.right/2-m_zoom_in.rect.left/2)+100;				

				CRect rect=m_Frame_graph1.rcWindow;

				m_RectDicom=rect;
				int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

				}


				int ratex,ratey;

				ratex=(Percnt-100)*m_Frame_graph1.size_x/2/100;
				ratey=(Percnt-100)*m_Frame_graph1.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


			}
			else if (deltax<0)
			{
				Percnt=deltax*(100-MinZoo)/(m_zoom_out.rect.right/2-m_zoom_in.rect.left/2)+100;

				CRect rect=m_Frame_graph1.rcWindow;
				m_RectDicom=rect;
				int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

				}

				int ratex,ratey;

				ratex=(Percnt-100)*m_Frame_graph1.size_x/2/100;
				ratey=(Percnt-100)*m_Frame_graph1.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);
				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


			}

			else if (deltax==0)
			{
				Percnt=100;
				CRect rect=m_Frame_graph1.rcWindow;
				m_RectDicom=rect;
				int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
					m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

				}
				else 
				{
					m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
					m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

				}

			}


			char *intStr = new char[10];
			itoa(Percnt,intStr,10);
			PerCap=CString(intStr)+"%";
			delete []intStr;


			RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
			RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

			//m_Frame_graph1.RedrawWindow();
			//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

			m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

			m_Frame_graph1.Check_Contrast=TRUE;

			if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
			{
				if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
				{
					m_Frame_graph1.Check_Contrast=FALSE;
				}
			}

 		}
 	}

}
BOOL CImgAnaDetailBG::ZoomContrl(CPoint point)
{

	BOOL ChckFlg=FALSE;
	//scale out:100 to 300%
	//scale it:100 to 10 %
	//percent tage:10%

	if(m_zoom_out.rect.PtInRect(point))
	{
		if(m_zoom_ctrl.rect.right>m_zoom_in.rect.left&&(m_zoom_ctrl.rect.right<m_zoom_out.rect.left))
		{
			if (Percnt>=MinZoo&&Percnt<=MaxZoo-10)
			{
				Percnt=Percnt+10;
				if (Percnt>=100&&Percnt<=MaxZoo)
				{
					int delx=double((Percnt-100)/double(MaxZoo-100))*double((m_zoom_out.rect.left-m_zoom_in.rect.right)/2);

					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx+20,
						m_zoom_in.rect.bottom);

					CRect rect=m_Frame_graph1.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}
				}


				if (Percnt<100&&Percnt>=MinZoo)
				{	
					int delx=double(-Percnt+100)*((m_zoom_out.rect.left-m_zoom_in.rect.right)/2)/(100-MinZoo);
					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)-delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20-delx,
						m_zoom_in.rect.bottom);

					CRect rect=m_Frame_graph1.rcWindow;

					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}

				}

				char *intStr = new char[10];
				itoa(Percnt,intStr,10);
				PerCap=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
				RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

				if (Percnt==100)
				{
					CRect rect=m_Frame_graph1.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}
				}


				int ratex,ratey;
				ratex=(Percnt-100)*m_Frame_graph1.size_x/2/100;
				ratey=(Percnt-100)*m_Frame_graph1.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}


				//m_Frame_graph1.RedrawWindow();
				//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);
				ChckFlg=TRUE;

				m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

				m_Frame_graph1.Check_Contrast=TRUE;

				if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
				{
					if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
					{
						m_Frame_graph1.Check_Contrast=FALSE;
					}

				}

				//m_Frame_graph1.RedrawWindow();
			}

		}

	}


	//zoom in
	if(m_zoom_in.rect.PtInRect(point))
	{
		if(m_zoom_in.rect.right<m_zoom_ctrl.rect.left&&(m_zoom_ctrl.rect.right<m_zoom_out.rect.right))
		{
			if (Percnt>=MinZoo+10&&Percnt<MaxZoo)
			{
				Percnt=Percnt-10;
				if (Percnt>100&&Percnt<MaxZoo)
				{
					int delx=double(Percnt-100)/double(MaxZoo-100)*double((m_zoom_out.rect.left-m_zoom_in.rect.right)/2);
					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20+delx,
						m_zoom_in.rect.bottom);


					CRect rect=m_Frame_graph1.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}


				}

				if (Percnt<100&&Percnt>=10)
				{
					int delx=double(-Percnt+100)*((m_zoom_out.rect.left-m_zoom_in.rect.right)/2)/(100-MinZoo);

					m_zoom_ctrl.rect=CRect(((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)-delx,
						m_zoom_in.rect.top,
						((m_zoom_in.rect.left+m_zoom_in.rect.right)/2+(m_zoom_out.rect.right-m_zoom_in.rect.right)/2)+20-delx,
						m_zoom_in.rect.bottom);


					CRect rect=m_Frame_graph1.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}

				}

				if (Percnt==100)
				{
					CRect rect=m_Frame_graph1.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom.left=rect.Width()/2-rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;
						m_RectDicom.right=rect.Width()/2+rect.Height()*m_Frame_graph1.nCols/m_Frame_graph1.nRows/2;

					}
					else 
					{
						m_RectDicom.top=rect.Height()/2-rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;
						m_RectDicom.bottom=rect.Height()/2+rect.Width()*m_Frame_graph1.nRows/m_Frame_graph1.nCols/2;

					}
				}


				char *intStr = new char[10];
				itoa(Percnt,intStr,10);
				PerCap=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
				RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

				int ratex,ratey;

				ratex=(Percnt-100)*m_Frame_graph1.size_x/2/100;
				ratey=(Percnt-100)*m_Frame_graph1.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom.left-ratex,m_RectDicom.top-ratey,m_RectDicom.right+ratex,m_RectDicom.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom=rectemp;
				}

				//m_Frame_graph1.RedrawWindow();
				//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

				ChckFlg=TRUE;

				m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

				m_Frame_graph1.Check_Contrast=TRUE;

				if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
				{
					if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
					{
						m_Frame_graph1.Check_Contrast=FALSE;
					}

				}

			}
		}

	}

	return ChckFlg;

}
void CImgAnaDetailBG::Gauss_Filter()
{
	CGaussDlg dlg;
	if (dlg.DoModal()==IDOK&&dlg.m_sigma>0)
	{
		int sizek=0;
		int sigma_1=0;
		if(dlg.m_sigma%2==0)
		{
			sizek=dlg.m_sigma+1;
			sigma_1=double(dlg.m_sigma)/double(2);
		}
		else
		{
			sizek=dlg.m_sigma;
			sigma_1=double(dlg.m_sigma-1)/double(2);
		}

		if (sigma_1>0)
		{
			double **Gkernel;
			Gkernel=new double *[sizek];
			for (int i=0;i<sizek;i++)
			{
				Gkernel[i]=new double [sizek];
			}

			Gkernel=FunctGauss(Gkernel,dlg.m_sigma,sizek);

			for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
			{
				m_Frame_graph1.pDatatmp[i]=0;	
				m_Frame_graph1.pDatatmp1[i]=0;

			}

			double sum1=0;
			int FrmLength=m_Frame_graph1.nCols*m_Frame_graph1.nRows;

			for (int nFrm=0;nFrm<m_Frame_graph1.nFrame;nFrm++)
			{
				for (int i=int(sizek/2);i<m_Frame_graph1.nRows-int(sizek/2);i++)
				{
					for (int j=int(sizek/2);j<m_Frame_graph1.nCols-int(sizek/2);j++)
					{
						int temp=FrmLength*nFrm+i*m_Frame_graph1.nCols+j;
						int cnt=0;

						for (int k=0;k<sizek;k++)
						{
							for (int q=0;q<sizek;q++)
							{
								int temp2=FrmLength*nFrm+(i+int(sizek/2)-k)*m_Frame_graph1.nCols+j+int(sizek/2)-q;

								if (temp2<0||temp2>=m_Frame_graph1.LengthFrm) continue;

								sum1=sum1+(m_Frame_graph1.pData[temp2])*Gkernel[k][q];							
								cnt=cnt+1;
							}
						}						

						m_Frame_graph1.pDatatmp[temp]=(int(sum1));
						m_Frame_graph1.pDatatmp1[temp]=(int(sum1));					
						sum1=0;
					}
				}
			}


			//ROIAna.RedrawWindow();
			m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

			m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

			m_Frame_graph1.Check_Contrast=TRUE;

			if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
			{
				if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
				{
					m_Frame_graph1.Check_Contrast=FALSE;
				}

			}

			for (int i=0;i<sizek;i++) delete []Gkernel[i];
			delete []Gkernel;
			Gkernel=0;

			Pre_Filter=Curr_Filter;
			Curr_Filter=IDB_MENU_GAUSS1;

		}	
	}
	

}
void CImgAnaDetailBG:: Median_Filter()
{


	CMedianFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
		{
			m_Frame_graph1.pDatatmp[i]=0;	
			m_Frame_graph1.pDatatmp1[i]=0;

		}


		int FrmLength=m_Frame_graph1.nCols*m_Frame_graph1.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph1.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph1.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph1.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph1.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph1.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph1.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph1.pData[temp2]);
							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph1.pDatatmp[temp]=(int(Median_Sort(Gkernel,sizew)));		
					m_Frame_graph1.pDatatmp1[temp]=(int(Median_Sort(Gkernel,sizew)));	

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

		m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph1.Check_Contrast=TRUE;

		if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
		{
			if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph1.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDB_MENU_MED1;

	}


}
void CImgAnaDetailBG::Mean_Filter()
{

	CMeanFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
		{
			m_Frame_graph1.pDatatmp[i]=0;	
			m_Frame_graph1.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph1.nCols*m_Frame_graph1.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph1.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph1.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph1.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph1.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph1.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph1.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph1.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph1.pDatatmp[temp]=(int(Mean_Avg(Gkernel,sizew)));
					m_Frame_graph1.pDatatmp1[temp]=(int(Mean_Avg(Gkernel,sizew)));

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp1,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

		m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph1.Check_Contrast=TRUE;

		if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
		{
			if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph1.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDB_MENU_MEAN1;

	}

}
void CImgAnaDetailBG::Max_Filter()
{

	CMaxFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
		{
			m_Frame_graph1.pDatatmp[i]=0;	
			m_Frame_graph1.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph1.nCols*m_Frame_graph1.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph1.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph1.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph1.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph1.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph1.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph1.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph1.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph1.pDatatmp[temp]=(int(Max_Arr(Gkernel,sizew)));	
					m_Frame_graph1.pDatatmp[temp]=(int(Max_Arr(Gkernel,sizew)));	

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

		m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph1.Check_Contrast=TRUE;

		if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
		{
			if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph1.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDB_MENU_MAX1;

	}


}
void CImgAnaDetailBG::Min_Filter()
{

	CMinFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
		{
			m_Frame_graph1.pDatatmp[i]=0;	
			m_Frame_graph1.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph1.nCols*m_Frame_graph1.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph1.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph1.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph1.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph1.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph1.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph1.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph1.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph1.pDatatmp[temp]=(int(Min_Arr(Gkernel,sizew)));	
					m_Frame_graph1.pDatatmp[temp]=(int(Min_Arr(Gkernel,sizew)));		

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

		m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph1.Check_Contrast=TRUE;

		if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
		{
			if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph1.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter=Curr_Filter;
		Curr_Filter=IDB_MENU_MIN1;
	}

}

void CImgAnaDetailBG::None_Filter()
{
	for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
	{
		m_Frame_graph1.pDatatmp[i]=m_Frame_graph1.pData[i];	
		m_Frame_graph1.pDatatmp1[i]=m_Frame_graph1.pData[i];
	}

	m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

	m_Frame_graph1.Chck_Redraw_Wnd=TRUE;	

	m_Frame_graph1.Check_Contrast=TRUE;

	if (m_Frame_graph1.NoPoly>0||m_Frame_graph1.NoRoiCir>0||m_Frame_graph1.NoRoiRect>0)
	{
		if (m_Frame_graph1.Vertex_Rect_Pre>=0||m_Frame_graph1.Vertex_Cir_Pre>=0||m_Frame_graph1.Vertex_Poly_Pre>=0)
		{
			m_Frame_graph1.Check_Contrast=FALSE;
		}

	}
}
void CImgAnaDetailBG::LoadImg1_LButtonup(CPoint point)
{
	CSelectimgDlg dlg; 	
	dlg.DoModal();

	//
	FILE *f;
	f=fopen(_T("ImgSign.txt"),"r");
	char* str1=new char[1000];
	int count=0;
	CString ImgSign[4];
	CString Stt;
	while(fgets(str1,1000,f))
	{	
		Stt=CString(str1);
		ImgSign[count]=Stt.Left(Stt.GetLength()-1);
		count=count+1;
	}

	fclose(f);
	Stt=CString(ImgSign[0]);
	m_Frame_graph1.nFrame1=atoi(Stt)-1;	
	m_Frame_graph1.TimeFrame="Frame: "+ ImgSign[0]+"  "+ImgSign[1];


	f=fopen(_T("DateAcq.txt"),"r");
	fgets(str1,1000,f);
	Stt=CString(str1);


	if (Stt.GetLength()==16)
	{
		m_Frame_graph1.m_acq_date=Stt.Left(Stt.GetLength()-1);
	}
	else 		m_Frame_graph1.m_acq_date=Stt;

	fclose(f);


	delete str1;

	if (m_Frame_graph1.nFrame1>=0)
	{

		ClearAll1();
		RedrawWindow(CRect(m_RectFrame1.left,m_RectFrame1.bottom,m_MainRect.Width(),m_MainRect.Height()));

		double **pData_tmp; 

		pData_tmp=new double *[1];
		for (int i=0;i<1;i++)
		{
			pData_tmp[i]=new double [m_Frame_graph1.LengthFrm];
		}

		pData_tmp=ReadTaFile_Binary("ImgSign_Data.bin",pData_tmp,m_Frame_graph1.LengthFrm,1);


		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
		{
			if (pData_tmp[0][i]>m_Frame_graph1.MaxCnt_pdata)
			{	
				m_Frame_graph1.MaxCnt_pdata=pData_tmp[0][i];
			}
			m_Frame_graph1.pData[i]=pData_tmp[0][i];
			//m_Frame_graph1.pDatatmp[i]=pData_tmp[0][i];
			//m_Frame_graph1.pDatatmp1[i]=pData_tmp[0][i];
		}

		m_Frame_graph1.Clrmap_mode="NIH";

		m_Frame_graph1.nFrame=1;	

		m_Frame_graph1.pDatatmp=GaussFilt(m_Frame_graph1.pDatatmp,m_Frame_graph1.pData,m_Frame_graph1.nRows,m_Frame_graph1.nCols,m_Frame_graph1.LengthFrm,m_Frame_graph1.nFrame,GAUS_SIGMA);
		m_Frame_graph1.pDatatmp1=GaussFilt(m_Frame_graph1.pDatatmp1,m_Frame_graph1.pData,m_Frame_graph1.nRows,m_Frame_graph1.nCols,m_Frame_graph1.LengthFrm,m_Frame_graph1.nFrame,GAUS_SIGMA);

		for(int i=0;i<1;i++)
		{
			delete [] pData_tmp[i];
		}
		delete [] pData_tmp;

		//play frame

		



		m_Frame_graph1.Vertex_Rect_Pre=-1;
		m_Frame_graph1.Vertex_Cir_Pre=-1;
		m_Frame_graph1.Vertex_Poly_Pre=-1;	




		m_Frame_graph1.RedrawWindow(); 
		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);

		//update ROI
		//Check and LOAD ROI		

		m_RectDicom=m_Frame_graph1.rcWindow;


		//CString NameROI=m_Frame_graph1.m_acq_date.Left(8)+m_Frame_graph1.m_acq_date.Right(6);

		//LoadROI_Frame1(NameROI);			

		Rect_Original=m_Frame_graph1.rcWindow;

		RedrawWindow(CRect(m_RectFrame1.left, m_RectFrame1.bottom,m_RectFrame1.right,m_RectFrame1.bottom+100)); //redraw text

	}

}
void CImgAnaDetailBG::LoadROI1_LButtonup(CPoint point)
{
	if (m_Frame_graph1.nFrame1>=0)
	{
		CString forder_dir=DBdir+"\\"+"ROISaved";

		CFileDialog fOpenDlg(TRUE, "bin", "ROI Selected", OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
			"ROI(*.bin)|*.bin|", this);

		fOpenDlg.m_pOFN->lpstrTitle="ROI Selected";

		fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;

		if(fOpenDlg.DoModal()==IDOK)
		{
			CString szPathName = fOpenDlg.GetPathName();

			LoadROI_Frame1(szPathName);
		}

	}
}
void CImgAnaDetailBG::Reset1_LButtonup(CPoint point)
{
	if (m_Frame_graph1.nFrame1>=0)
	{
		//reset gray button

		ClearAll1();

		//reset button
		m_zoom_ctrl.rect=CRect((m_zoom_in.rect.right+m_zoom_out.rect.left)/2,
			m_zoom_in.rect.top,
			(m_zoom_in.rect.right+m_zoom_out.rect.left)/2+20,
			m_zoom_in.rect.bottom);

		RedrawWindow(CRect(m_zoom_out.rect.left-20,m_zoom_out.rect.top-20,m_zoom_out.rect.right+10,m_zoom_out.rect.top));
		RedrawWindow(CRect(m_zoom_in.rect.right,m_zoom_in.rect.top,m_zoom_out.rect.left,m_zoom_out.rect.bottom));

		//clear ROI
		m_Frame_graph1.Reset_ROI();

		m_Frame_graph1.RedrawWindow(); 

		//reset data

// 		for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
// 		{
// 			m_Frame_graph1.pDatatmp[i]=m_Frame_graph1.pData[i];
// 		}	
		m_Frame_graph1.Clrmap_mode="NIH";

		m_Frame_graph1.nFrame=1;	

		m_Frame_graph1.pDatatmp=GaussFilt(m_Frame_graph1.pDatatmp,m_Frame_graph1.pData,m_Frame_graph1.nRows,m_Frame_graph1.nCols,m_Frame_graph1.LengthFrm,m_Frame_graph1.nFrame,GAUS_SIGMA);
		m_Frame_graph1.pDatatmp1=GaussFilt(m_Frame_graph1.pDatatmp1,m_Frame_graph1.pData,m_Frame_graph1.nRows,m_Frame_graph1.nCols,m_Frame_graph1.LengthFrm,m_Frame_graph1.nFrame,GAUS_SIGMA);

		m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_Frame_graph1.rcWindow,0);	

		if (m_dual_play==TRUE)
		{
			RedrawWindow(CRect(m_MainRect.left,m_RectFrame1.bottom+30,m_MainRect.right,m_MainRect.bottom));
		}
		else 
		{
			RedrawWindow(CRect(m_RectFrame1.left,m_RectFrame1.bottom+30,m_RectFrame1.right,m_RectFrame1.bottom+80));

			RedrawWindow(CRect(m_RectFrame1.right+70,m_RectFrame1.top,m_MainRect.right,m_MainRect.bottom));

		}
		//clear ROI
	}

}
void CImgAnaDetailBG::SaveROI1_LButtonup(CPoint point)
{

	//please choose ROI		

	if (m_Frame_graph1.RectCurrt==-1&&m_Frame_graph1.CirCurrt==-1&&m_Frame_graph1.PolyCurrt==-1)
	{
		MessageBox("Please select ROI you want to save!", "Confirmation", MB_OK);
	}
	else
	{
		CString forder_dir=DBdir+"\\"+"ROISaved";


		if (GetFileAttributes(forder_dir) == INVALID_FILE_ATTRIBUTES)
		{
			CreateDirectory(forder_dir,NULL);
		}

		//process with time

		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));

		CString hh=m_strtime.Left(2);
		CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
		CString minmin=tmp.Left(2);
		CString secs1=tmp.Right(2);

		CString time1=hh+minmin+secs1;

		COleDateTime m_date=COleDateTime::GetCurrentTime();;
		CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		m_strdate=m_date.Format(_T("%Y/%m/%d"));

		CString date1=Time_Modify_str(m_strdate);


		////end

		//save Rectangle current

		if (m_Frame_graph1.RectCurrt>=0)
		{
			CString name1="ROIRect";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;

				int m=10;

				FILE *f;
				float tmp;

				f=fopen(szName,"wb");

				tmp=1111;  //Set signed for ROI rectangle
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.RectPtArr[m_Frame_graph1.RectCurrt][0].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.RectPtArr[m_Frame_graph1.RectCurrt][0].y;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.RectPtArr[m_Frame_graph1.RectCurrt][1].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.RectPtArr[m_Frame_graph1.RectCurrt][1].y;
				fwrite(&tmp,1,sizeof(float),f);
				fclose(f);
			}
		}

		//save Circle current
		if (m_Frame_graph1.CirCurrt>=0)
		{
			CString name1="ROICir";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;
				int m=10;
				FILE *f;
				float tmp;
				f=fopen(szName,"wb");

				tmp=2222;  //Set signed for ROI Circle
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.CirPtArr[m_Frame_graph1.CirCurrt][0].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.CirPtArr[m_Frame_graph1.CirCurrt][0].y;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.CirPtArr[m_Frame_graph1.CirCurrt][1].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph1.CirPtArr[m_Frame_graph1.CirCurrt][1].y;
				fwrite(&tmp,1,sizeof(float),f);


				fclose(f);
			}
		}

		//saved Polygon ROI

		if (m_Frame_graph1.PolyCurrt>=0)
		{
			CString name1="ROIPoly";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;
				int m=10;
				FILE *f;
				float tmp;
				f=fopen(szName,"wb");

				int m1=m_Frame_graph1.SaveNoPoly[m_Frame_graph1.PolyCurrt];

				tmp=3333;  //Set signed for POLY
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m1;
				fwrite(&tmp,1,sizeof(float),f);	

				for (int j=0;j<m1;j++)
				{
					tmp=m_Frame_graph1.PolyPtArr[m_Frame_graph1.PolyCurrt][j].x;
					fwrite(&tmp,1,sizeof(float),f);

					tmp=m_Frame_graph1.PolyPtArr[m_Frame_graph1.PolyCurrt][j].y;
					fwrite(&tmp,1,sizeof(float),f);
				}	

				fclose(f);
			}
		}

	}

}
void CImgAnaDetailBG:: Delete1_LButtonup(CPoint point)
{
	m_Frame_graph1.Clear();
	m_Frame_graph1.RedrawWindow();

	ClearAll1();

	RedrawWindow(CRect(m_MainRect.left,m_MainRect.Height()*0.5,m_MainRect.right,m_MainRect.bottom));	

	if (m_dual_play==TRUE)
	{
		RedrawWindow(CRect(m_RectFrame1.left, m_RectFrame1.bottom,m_RectFrame1.right,m_RectFrame1.bottom+100)); //redraw text
	}
	else RedrawWindow(CRect(m_RectFrame1.right+70, m_RectFrame1.top,m_MainRect.right,m_MainRect.bottom)); //redraw text

	RedrawWindow(m_RectFrame1);
}
void CImgAnaDetailBG:: ROIRect1_LButtonup(CPoint point)
{
	m_Frame_graph1.ROIRectFlg=TRUE;
	m_Frame_graph1.ROICirFlg=FALSE;
	m_Frame_graph1.ROIPolyStart=FALSE;
	m_Frame_graph1.vertex_FLg=FALSE;
}
void CImgAnaDetailBG::ROICir1_LButtonup(CPoint point)
{
	m_Frame_graph1.ROIRectFlg=FALSE;
	m_Frame_graph1.ROICirFlg=TRUE;
	m_Frame_graph1.ROIPolyStart=FALSE;
	m_Frame_graph1.vertex_FLg=FALSE;
}
void CImgAnaDetailBG::ROIPoly1_LButtonup(CPoint point)
{
	m_Frame_graph1.ROIRectFlg=FALSE;
	m_Frame_graph1.ROICirFlg=FALSE;			
	m_Frame_graph1.ROIPolyStart=TRUE;
	m_Frame_graph1.vertex_FLg=FALSE;
}
void CImgAnaDetailBG::ClrMap1_LButtonup(CPoint point)
{
	
	//create histogram
	double Max1=0;
	double *hist1=new double[4096];
	for (int i=0;i<4096;i++)
	{
		hist1[i]=0;
	}




	for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
	{			
		if (m_Frame_graph1.pData[i]>Max1) Max1=m_Frame_graph1.pData[i];				
	}

	for (int i=0;i<m_Frame_graph1.LengthFrm;i++)
	{
		unsigned short m_ch1=m_Frame_graph1.pData[i];						

		m_ch1=int((double(m_ch1)/double(Max1)*double(4096)));

		if (m_ch1>4095||m_ch1<=0) continue;

		hist1[m_ch1]=hist1[m_ch1]+1;
	}

	int ind_x=0;			

	for(int i=0;i<4096;i++)
	{
		if (hist1[i]>0)
		{
			ind_x=i;
		}
	}


	if(m_pmodeless)
	{	
		m_pmodeless->SetForegroundWindow();
	}
	else
	{
		m_pmodeless = new CClrBk_Frm1(this);
		m_pmodeless->Create(CClrBk_Frm1::IDD,GetDesktopWindow());	

		//normalize distance
		double max1=0;

		int m_interv=float(ind_x)/float(255);				

		for(int i=0;i<255;i++)
		{
			double sum1=0;

			for (int j=0;j<m_interv;j++)
			{
				sum1=sum1+hist1[i*m_interv+j];
			}

			m_pmodeless->clr_wnd.m_dis[i]=double(sum1)/double(m_interv);

			if (m_pmodeless->clr_wnd.m_dis[i]>max1)
			{
				max1=m_pmodeless->clr_wnd.m_dis[i];
			}

		}


		for(int i=0;i<255;i++)
		{
			if (max1>0)
			{
				m_pmodeless->clr_wnd.m_dis[i]=m_pmodeless->clr_wnd.m_dis[i]/max1;
			}
			else 	m_pmodeless->clr_wnd.m_dis[i]=0;
		}

		m_pmodeless->ShowWindow(SW_SHOW);
	}

	delete [] hist1;
}
void CImgAnaDetailBG::Flt1_LButtonup(CPoint point)
{
	CMenu menu1;
	menu1.LoadMenuA(IDR_MENU5);	

	ClientToScreen(&point);	

	if (Curr_Filter>0)
	{
		menu1.CheckMenuItem(Curr_Filter,MF_CHECKED);
	}			

	menu1.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN ,point.x,point.y,this);

	menu1.DestroyMenu();
}
void CImgAnaDetailBG::SaveJpeg1_LButtonup(CPoint point)
{
	CString DirImg;
	FILE *f;
	f=fopen(_T("ImageDir.txt"),"r");
	char* str1=new char[1000];
	fgets(str1,1000,f);
	DirImg=CString(str1);
	fclose(f);
	//	delete []str1;
	DirImg=DirImg.Left(DirImg.GetLength()-1);

	//	DirImg="D:\setup software\foobar2000_Darkone-v4_ZingMp3_colorMetro_Fix\foobar2000";


	//process with folder name
	//start*****************************************
	int m1=DirImg.GetLength();		

	int cntindx[30];
	for (int i=0;i<30;i++)
	{
		cntindx[i]=0;
	}

	//convert
	int ntime=0;

	for (int i=0;i<m1;i++)
	{
		char c1=str1[i];

		if(str1[i]==92) //"\"
		{		
			cntindx[ntime]=i;
			ntime=ntime+1;
		}
	}



	CString dirimg1=NULL;

	int idx0=0,idx1=0;
	CString str_tmp;

	for (int i=0;i<ntime;i++)
	{
		idx0=idx1;
		idx1=cntindx[i];

		str_tmp=DirImg.Mid(idx0,idx1-idx0);

		idx1=idx1+1;

		if (dirimg1.GetLength()>0)
		{
			dirimg1=dirimg1+"\\"+str_tmp;
		}
		else
		{
			dirimg1=str_tmp;
		}

	}

	int m2=dirimg1.GetLength();

	str_tmp=DirImg.Right(m1-m2-1);

	dirimg1=dirimg1+"\\"+str_tmp;


	//end******************************************


	CTime t=CTime::GetCurrentTime();
	CString m_strtime=t.Format(_T("%H:%M:%S"));

	CString hh=m_strtime.Left(2);
	CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
	CString minmin=tmp.Left(2);
	CString secs1=tmp.Right(2);

	CString time1=hh+minmin+secs1;

	COleDateTime m_date=COleDateTime::GetCurrentTime();;
	CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

	m_strdate=m_date.Format(_T("%Y/%m/%d"));

	CString date1=Time_Modify_str(m_strdate);


	CString name1=dirimg1+"\\"+date1+time1+"_Frame1";

	//name1="K:\Thyroid SW\TB_2014.01.03(updated20140415)";


	TCHAR szFilters[]= _T("*.jpg");

	CFileDialog fileDlg(FALSE, "jpg", name1,	OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, szFilters);


	//take capture image
	int CX = GetSystemMetrics( SM_CXSCREEN );
	int CY = GetSystemMetrics( SM_CYSCREEN );

	double cx_res=1;

	if(CX==1536)
	{
		cx_res=1.25; //=1536/1920
	}

	CRect rect;
	::GetWindowRect(GetSafeHwnd(), &rect);

	CRect rect1;
	rect1.left=rect.left+m_RectFrame1.left;
	rect1.top=rect.top+m_RectFrame1.top;	

	rect1.right=rect1.left+m_RectFrame1.Width();
	rect1.bottom=rect1.top+m_RectFrame1.Height();

	screenCapturePart(rect1.left*cx_res,rect1.top*cx_res,rect1.Width()*cx_res,rect1.Height()*cx_res,"Frame1_Comparison.jpg");

	if(fileDlg.DoModal() == IDOK)
	{
		CString pathName = fileDlg.GetPathName();

		CString fileName = fileDlg.GetFileTitle();
		CString szName=fileName+".jpg";

		BOOL ck=TRUE;
		CopyFile("Frame1_Comparison.jpg",pathName,ck);
	}

}


void CImgAnaDetailBG::LoadImg2_LButtonup(CPoint point)
{
	CSelectimgDlg dlg; 	
	dlg.DoModal();

	//
	FILE *f;
	f=fopen(_T("ImgSign.txt"),"r");
	char* str1=new char[1000];
	int count=0;
	CString ImgSign[4];
	CString Stt;
	while(fgets(str1,1000,f))
	{
		Stt=CString(str1);
		ImgSign[count]=Stt.Left(Stt.GetLength()-1);
		count=count+1;
	}

	fclose(f);
	Stt=CString(ImgSign[0]);
	m_Frame_graph2.nFrame1=atoi(Stt)-1;	
	m_Frame_graph2.TimeFrame="Frame: "+ ImgSign[0]+"  "+ImgSign[1];


	f=fopen(_T("DateAcq.txt"),"r");
	fgets(str1,1000,f);
	Stt=CString(str1);


	m_Frame_graph2.m_acq_date=Stt.Left(Stt.GetLength()-1);

	fclose(f);


	delete str1;

	if (m_Frame_graph2.nFrame1>=0)
	{
		ClearAll2();
		RedrawWindow(CRect(m_RectFrame2.Width()*0.5,m_RectFrame2.bottom,m_MainRect.Width(),m_MainRect.Height()));

		double **pData_tmp; 

		pData_tmp=new double *[1];
		for (int i=0;i<1;i++)
		{
			pData_tmp[i]=new double [m_Frame_graph2.LengthFrm];
		}

		pData_tmp=ReadTaFile_Binary("ImgSign_Data.bin",pData_tmp,m_Frame_graph2.LengthFrm,1);


		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
		{
			if (pData_tmp[0][i]>m_Frame_graph2.MaxCnt_pdata)
			{	
				m_Frame_graph2.MaxCnt_pdata=pData_tmp[0][i];
			}
			m_Frame_graph2.pData[i]=pData_tmp[0][i];	
			m_Frame_graph2.pDatatmp[i]=pData_tmp[0][i];
			m_Frame_graph2.pDatatmp1[i]=pData_tmp[0][i];;	
		}

		m_Frame_graph2.Clrmap_mode="NIH";

		m_Frame_graph2.nFrame=1;	

		m_Frame_graph2.pDatatmp=GaussFilt(m_Frame_graph2.pDatatmp,m_Frame_graph2.pData,m_Frame_graph2.nRows,m_Frame_graph2.nCols,m_Frame_graph2.LengthFrm,m_Frame_graph2.nFrame,GAUS_SIGMA);
		m_Frame_graph2.pDatatmp1=GaussFilt(m_Frame_graph2.pDatatmp1,m_Frame_graph2.pData,m_Frame_graph2.nRows,m_Frame_graph2.nCols,m_Frame_graph2.LengthFrm,m_Frame_graph2.nFrame,GAUS_SIGMA);



		for(int i=0;i<1;i++)
		{
			delete [] pData_tmp[i];
		}

		//play frame
// 
// 		m_Frame_graph2.Clrmap_mode="NULL";
// 
// 		m_Frame_graph2.nFrame=1;	


		m_Frame_graph2.Vertex_Rect_Pre=-1;
		m_Frame_graph2.Vertex_Cir_Pre=-1;
		m_Frame_graph2.Vertex_Poly_Pre=-1;	



		m_Frame_graph2.RedrawWindow(); 
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);

		Rect_Original=m_Frame_graph2.rcWindow;
		m_RectDicom2=m_Frame_graph2.rcWindow;

		RedrawWindow(CRect(m_RectFrame2.left, m_RectFrame2.bottom,m_RectFrame2.right,m_RectFrame2.bottom+100)); //redraw text

	}
}
void CImgAnaDetailBG::LoadROI2_LButtonup(CPoint point)
{
	if (m_Frame_graph2.nFrame1>=0)
	{
		CString forder_dir=DBdir+"\\"+"ROISaved";

		CFileDialog fOpenDlg(TRUE, "bin", "ROI Selected", OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
			"ROI(*.bin)|*.bin|", this);

		fOpenDlg.m_pOFN->lpstrTitle="ROI Selected";

		fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;

		if(fOpenDlg.DoModal()==IDOK)
		{
			CString szPathName = fOpenDlg.GetPathName();

			LoadROI_Frame2(szPathName);
		}
	}
}
void CImgAnaDetailBG::Reset2_LButtonup(CPoint point)
{
	if (m_Frame_graph2.nFrame1>=0)
	{
		//reset gray button
		ClearAll2();


		//reset button
		m_zoom_ctrl2.rect=CRect((m_zoom_in2.rect.right+m_zoom_out2.rect.left)/2,
			m_zoom_in2.rect.top,
			(m_zoom_in2.rect.right+m_zoom_out2.rect.left)/2+20,
			m_zoom_in2.rect.bottom);

		RedrawWindow(CRect(m_zoom_out2.rect.left-20,m_zoom_out2.rect.top-20,m_zoom_out2.rect.right+10,m_zoom_out2.rect.top));
		RedrawWindow(CRect(m_zoom_in2.rect.right,m_zoom_in2.rect.top,m_zoom_out2.rect.left,m_zoom_out2.rect.bottom));

		//clear ROI
		m_Frame_graph2.Reset_ROI();

		m_Frame_graph2.RedrawWindow(); 

		//reset data

// 		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
// 		{
// 			m_Frame_graph2.pDatatmp[i]=m_Frame_graph2.pData[i];
// 		}	

		m_Frame_graph2.Clrmap_mode="NIH";

		m_Frame_graph2.nFrame=1;	

		m_Frame_graph2.pDatatmp=GaussFilt(m_Frame_graph2.pDatatmp,m_Frame_graph2.pData,m_Frame_graph2.nRows,m_Frame_graph2.nCols,m_Frame_graph2.LengthFrm,m_Frame_graph2.nFrame,GAUS_SIGMA);
		m_Frame_graph2.pDatatmp1=GaussFilt(m_Frame_graph2.pDatatmp1,m_Frame_graph2.pData,m_Frame_graph2.nRows,m_Frame_graph2.nCols,m_Frame_graph2.LengthFrm,m_Frame_graph2.nFrame,GAUS_SIGMA);


		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_Frame_graph2.rcWindow,0);	

		//clear ROI
		RedrawWindow(CRect(m_MainRect.left,m_RectFrame1.bottom+30,m_MainRect.right,m_MainRect.bottom));

	}
}
void CImgAnaDetailBG::SaveROI2_LButtonup(CPoint point)
{
	//please choose ROI		

	if (m_Frame_graph2.RectCurrt==-1&&m_Frame_graph2.CirCurrt==-1&&m_Frame_graph2.PolyCurrt==-1)
	{
		MessageBox("Please select ROI you want to save!", "Confirmation", MB_OK);
	}
	else
	{
		CString forder_dir=DBdir+"\\"+"ROISaved";

		if (GetFileAttributes(forder_dir) == INVALID_FILE_ATTRIBUTES)
		{
			CreateDirectory(forder_dir,NULL);
		}

		//process with time

		CTime t=CTime::GetCurrentTime();
		CString m_strtime=t.Format(_T("%H:%M:%S"));

		CString hh=m_strtime.Left(2);
		CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
		CString minmin=tmp.Left(2);
		CString secs1=tmp.Right(2);

		CString time1=hh+minmin+secs1;

		COleDateTime m_date=COleDateTime::GetCurrentTime();;
		CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		m_strdate=m_date.Format(_T("%Y/%m/%d"));

		CString date1=Time_Modify_str(m_strdate);


		////end


		//save Rectangle current

		if (m_Frame_graph2.RectCurrt>=0)
		{
			CString name1="ROIRect";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;

				int m=10;

				FILE *f;
				float tmp;

				f=fopen(szName,"wb");

				tmp=1111;  //Set signed for ROI rectangle
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.RectPtArr[m_Frame_graph2.RectCurrt][0].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.RectPtArr[m_Frame_graph2.RectCurrt][0].y;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.RectPtArr[m_Frame_graph2.RectCurrt][1].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.RectPtArr[m_Frame_graph2.RectCurrt][1].y;
				fwrite(&tmp,1,sizeof(float),f);
				fclose(f);
			}
		}	

		//save Circle current
		if (m_Frame_graph2.CirCurrt>=0)
		{
			CString name1="ROICir";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;
				int m=10;
				FILE *f;
				float tmp;
				f=fopen(szName,"wb");

				tmp=2222;  //Set signed for ROI Circle
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.CirPtArr[m_Frame_graph2.CirCurrt][0].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.CirPtArr[m_Frame_graph2.CirCurrt][0].y;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.CirPtArr[m_Frame_graph2.CirCurrt][1].x;
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m_Frame_graph2.CirPtArr[m_Frame_graph2.CirCurrt][1].y;
				fwrite(&tmp,1,sizeof(float),f);


				fclose(f);
			}
		}


		//saved Polygon ROI

		if (m_Frame_graph2.PolyCurrt>=0)
		{
			CString name1="ROIPoly";
			name1=name1+"_"+date1+time1;

			TCHAR szFilters[]= _T("*.bin");

			CFileDialog fOpenDlg(FALSE, "bin",name1, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, 
				"ROI(*.bin)|*.bin|", this);

			fOpenDlg.m_pOFN->lpstrTitle="Saving ROI";

			fOpenDlg.m_pOFN->lpstrInitialDir=forder_dir;


			if(fOpenDlg.DoModal() == IDOK)
			{
				CString pathName = fOpenDlg.GetPathName();

				CString fileName = fOpenDlg.GetFileTitle();
				CString szName=pathName;
				int m=10;
				FILE *f;
				float tmp;
				f=fopen(szName,"wb");

				int m1=m_Frame_graph2.SaveNoPoly[m_Frame_graph2.PolyCurrt];

				tmp=3333;  //Set signed for POLY
				fwrite(&tmp,1,sizeof(float),f);

				tmp=m1;
				fwrite(&tmp,1,sizeof(float),f);	

				for (int j=0;j<m1;j++)
				{
					tmp=m_Frame_graph2.PolyPtArr[m_Frame_graph2.PolyCurrt][j].x;
					fwrite(&tmp,1,sizeof(float),f);

					tmp=m_Frame_graph2.PolyPtArr[m_Frame_graph2.PolyCurrt][j].y;
					fwrite(&tmp,1,sizeof(float),f);
				}	

				fclose(f);
			}
		}

	}

}
void CImgAnaDetailBG::Delete2_LButtonup(CPoint point)
{
	m_Frame_graph2.Clear();
	m_Frame_graph2.RedrawWindow();

	//ROIGrph.ClearAll();
	ClearAll2();

	RedrawWindow(CRect(m_MainRect.left,m_RectFrame2.bottom,m_MainRect.right,m_MainRect.bottom));	

	RedrawWindow(CRect(m_RectFrame2.left, m_RectFrame2.bottom,m_RectFrame2.right,m_RectFrame2.bottom+100)); //redraw text


	RedrawWindow(m_RectFrame2);
	//ROIGrph.RedrawWindow();
}
void CImgAnaDetailBG::ROIRect2_LButtonup(CPoint point)
{
	m_Frame_graph2.ROIRectFlg=TRUE;
	m_Frame_graph2.ROICirFlg=FALSE;
	m_Frame_graph2.ROIPolyStart=FALSE;
	m_Frame_graph2.vertex_FLg=FALSE;
}
void CImgAnaDetailBG::ROICir2_LButtonup(CPoint point)
{
	m_Frame_graph2.ROIRectFlg=FALSE;
	m_Frame_graph2.ROICirFlg=TRUE;
	m_Frame_graph2.ROIPolyStart=FALSE;
	m_Frame_graph2.vertex_FLg=FALSE;
}
void CImgAnaDetailBG::ROIPoly2_LButtonup(CPoint point)
{
	m_Frame_graph2.ROIRectFlg=FALSE;
	m_Frame_graph2.ROICirFlg=FALSE;			
	m_Frame_graph2.ROIPolyStart=TRUE;
	m_Frame_graph2.vertex_FLg=FALSE;

}
void CImgAnaDetailBG::ClrMap2_LButtonup(CPoint point)
{
	
	//create histogram
	double Max1=0;
	double *hist1=new double[4096];
	for (int i=0;i<4096;i++)
	{
		hist1[i]=0;
	}




	for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
	{			
		if (m_Frame_graph2.pData[i]>Max1) Max1=m_Frame_graph2.pData[i];				
	}

	for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
	{
		unsigned short m_ch1=m_Frame_graph2.pData[i];						

		m_ch1=int((double(m_ch1)/double(Max1)*double(4096)));

		if (m_ch1>4095||m_ch1<=0) continue;

		hist1[m_ch1]=hist1[m_ch1]+1;
	}

	int ind_x=0;			

	for(int i=0;i<4096;i++)
	{
		if (hist1[i]>0)
		{
			ind_x=i;
		}
	}


	if(m_pmodeless2)
	{	
		m_pmodeless2->SetForegroundWindow();
	}
	else
	{
		m_pmodeless2 = new CClrBk_Frm2(this);
		m_pmodeless2->Create(CClrBk_Frm2::IDD,GetDesktopWindow());	

		//normalize distance
		double max1=0;

		int m_interv=float(ind_x)/float(255);				

		for(int i=0;i<255;i++)
		{
			double sum1=0;

			for (int j=0;j<m_interv;j++)
			{
				sum1=sum1+hist1[i*m_interv+j];
			}

			m_pmodeless2->clr_wnd.m_dis[i]=double(sum1)/double(m_interv);

			if (m_pmodeless2->clr_wnd.m_dis[i]>max1)
			{
				max1=m_pmodeless2->clr_wnd.m_dis[i];
			}

		}


		for(int i=0;i<255;i++)
		{
			if (max1>0)
			{
				m_pmodeless2->clr_wnd.m_dis[i]=m_pmodeless2->clr_wnd.m_dis[i]/max1;
			}
			else 	m_pmodeless2->clr_wnd.m_dis[i]=0;
		}

		m_pmodeless2->ShowWindow(SW_SHOW);
	}

	delete [] hist1;
}
void CImgAnaDetailBG::Flt2_LButtonup(CPoint point)
{
	CMenu menu1;
	menu1.LoadMenuA(IDR_MENU6);	

	ClientToScreen(&point);	

	if (Curr_Filter>0)
	{
		menu1.CheckMenuItem(Curr_Filter,MF_CHECKED);
	}			

	menu1.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN ,point.x,point.y,this);

	menu1.DestroyMenu();

}
void CImgAnaDetailBG::SaveJpeg2_LButtonup(CPoint point)
{
	CString DirImg;
	FILE *f;
	f=fopen(_T("ImageDir.txt"),"r");
	char* str1=new char[1000];
	fgets(str1,1000,f);
	DirImg=CString(str1);
	fclose(f);
	//	delete []str1;
	DirImg=DirImg.Left(DirImg.GetLength()-1);

	//	DirImg="D:\setup software\foobar2000_Darkone-v4_ZingMp3_colorMetro_Fix\foobar2000";


	//process with folder name
	//start*****************************************
	int m1=DirImg.GetLength();		

	int cntindx[30];
	for (int i=0;i<30;i++)
	{
		cntindx[i]=0;
	}

	//convert
	int ntime=0;

	for (int i=0;i<m1;i++)
	{
		char c1=str1[i];

		if(str1[i]==92) //"\"
		{		
			cntindx[ntime]=i;
			ntime=ntime+1;
		}
	}



	CString dirimg1=NULL;

	int idx0=0,idx1=0;
	CString str_tmp;

	for (int i=0;i<ntime;i++)
	{
		idx0=idx1;
		idx1=cntindx[i];

		str_tmp=DirImg.Mid(idx0,idx1-idx0);

		idx1=idx1+1;

		if (dirimg1.GetLength()>0)
		{
			dirimg1=dirimg1+"\\"+str_tmp;
		}
		else
		{
			dirimg1=str_tmp;
		}

	}

	int m2=dirimg1.GetLength();

	str_tmp=DirImg.Right(m1-m2-1);

	dirimg1=dirimg1+"\\"+str_tmp;


	//end******************************************


	CTime t=CTime::GetCurrentTime();
	CString m_strtime=t.Format(_T("%H:%M:%S"));

	CString hh=m_strtime.Left(2);
	CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
	CString minmin=tmp.Left(2);
	CString secs1=tmp.Right(2);

	CString time1=hh+minmin+secs1;

	COleDateTime m_date=COleDateTime::GetCurrentTime();;
	CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

	m_strdate=m_date.Format(_T("%Y/%m/%d"));

	CString date1=Time_Modify_str(m_strdate);


	CString name1=dirimg1+"\\"+date1+time1+"_Frame2";

	//name1="K:\Thyroid SW\TB_2014.01.03(updated20140415)";


	TCHAR szFilters[]= _T("*.jpg");

	CFileDialog fileDlg(FALSE, "jpg", name1,	OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, szFilters);


	//take capture image
	int CX = GetSystemMetrics( SM_CXSCREEN );
	int CY = GetSystemMetrics( SM_CYSCREEN );

	double cx_res=1;

	if(CX==1536)
	{
		cx_res=1.25; //=1536/1920
	}

	CRect rect;
	::GetWindowRect(GetSafeHwnd(), &rect);

	CRect rect1;
	rect1.left=rect.left+m_RectFrame2.left;
	rect1.top=rect.top+m_RectFrame2.top;
	rect1.right=rect1.left+m_RectFrame2.Width();
	rect1.bottom=rect1.top+m_RectFrame2.Height();
	screenCapturePart(rect1.left*cx_res,rect1.top*cx_res,rect1.Width()*cx_res,rect1.Height()*cx_res,"Frame2_Comparison.jpg");
	

	if(fileDlg.DoModal() == IDOK)
	{
		CString pathName = fileDlg.GetPathName();

		CString fileName = fileDlg.GetFileTitle();
		CString szName=fileName+".jpg";

		BOOL ck=TRUE;
		CopyFile("Frame2_Comparison.jpg",pathName,ck);
	}

}
void CImgAnaDetailBG::PrintBtn(CPoint point)
{
	int CX = GetSystemMetrics( SM_CXSCREEN );
	int CY = GetSystemMetrics( SM_CYSCREEN );

	double cx_res=1;

	if(CX==1536)
	{
		cx_res=1.25; //=1536/1920
	}

	CRect rect;
	::GetWindowRect(GetSafeHwnd(), &rect);

	CRect rect1;
	rect1.left=rect.left+m_RectFrame1.left;
	rect1.top=rect.top+m_RectFrame1.top;	

	rect1.right=rect1.left+m_RectFrame1.Width();
	rect1.bottom=rect1.top+m_RectFrame1.Height();

	screenCapturePart(rect1.left*cx_res,rect1.top*cx_res,rect1.Width()*cx_res,rect1.Height()*cx_res,"Frame1_Comparison.bmp");

	rect1.left=rect.left+m_RectFrame2.left;
	rect1.top=rect.top+m_RectFrame2.top;
	rect1.right=rect1.left+m_RectFrame2.Width();
	rect1.bottom=rect1.top+m_RectFrame2.Height();

	screenCapturePart(rect1.left*cx_res,rect1.top*cx_res,rect1.Width()*cx_res,rect1.Height()*cx_res,"Frame2_Comparison.bmp");

	if (m_Frame_graph1.nFrame1<0&&m_Frame_graph2.nFrame1<0)
	{
		MessageBox("You don't have data to print", "Notification",MB_OK);
	}
	else 	Print();
}
void CImgAnaDetailBG::ZoomUpdate_MouseMove2(CPoint point)
{
	if (Mou_Drag_Zoo_Ctrl2)
	{
		if(CRect(m_zoom_in2.rect.right,m_zoom_in2.rect.top,m_zoom_out2.rect.left,m_zoom_out2.rect.bottom).PtInRect(point))
		{

			m_zoom_ctrl2.rect = CRect(point.x-(m_zoom_ctrl2.rect.Width()/2), 
				m_zoom_ctrl2.rect.top,
				point.x+(m_zoom_ctrl2.rect.Width()/2),
				m_zoom_ctrl2.rect.bottom);

			float deltax=(m_zoom_ctrl2.rect.left+m_zoom_ctrl2.rect.left)/2-(m_zoom_in2.rect.right+(m_zoom_out2.rect.left-m_zoom_in2.rect.right)/2);



			if (deltax>0) //zooming out
			{
				Percnt2=deltax*(MaxZoo-100)/(m_zoom_out2.rect.right/2-m_zoom_in2.rect.left/2)+100;				

				CRect rect=m_Frame_graph2.rcWindow;

				m_RectDicom2=rect;
				int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
					m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

				}
				else 
				{
					m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
					m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

				}


				int ratex,ratey;

				ratex=(Percnt2-100)*m_Frame_graph2.size_x/2/100;
				ratey=(Percnt2-100)*m_Frame_graph2.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom2.left-ratex,m_RectDicom2.top-ratey,m_RectDicom2.right+ratex,m_RectDicom2.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom2=rectemp;
				}


			}
			else if (deltax<0)
			{
				Percnt2=deltax*(100-MinZoo)/(m_zoom_out2.rect.right/2-m_zoom_in2.rect.left/2)+100;

				CRect rect=m_Frame_graph2.rcWindow;
				m_RectDicom2=rect;
				int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
					m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

				}
				else 
				{
					m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
					m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

				}

				int ratex,ratey;

				ratex=(Percnt2-100)*m_Frame_graph2.size_x/2/100;
				ratey=(Percnt2-100)*m_Frame_graph2.size_y/2/100;

				CRect rectemp=CRect(m_RectDicom2.left-ratex,m_RectDicom2.top-ratey,m_RectDicom2.right+ratex,m_RectDicom2.bottom+ratey);
				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom2=rectemp;
				}


			}

			else if (deltax==0)
			{
				Percnt2=100;
				CRect rect=m_Frame_graph2.rcWindow;
				m_RectDicom2=rect;
				int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph1.nRows;
				if (rect.Width()>=tmp)
				{
					m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
					m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

				}
				else 
				{
					m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
					m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

				}

			}


			char *intStr = new char[10];
			itoa(Percnt,intStr,10);
			PerCap=CString(intStr)+"%";
			delete []intStr;


			RedrawWindow(CRect(m_zoom_out2.rect.left-20,m_zoom_out2.rect.top-20,m_zoom_out2.rect.right+10,m_zoom_out2.rect.top));
			RedrawWindow(CRect(m_zoom_in2.rect.right,m_zoom_in2.rect.top,m_zoom_out2.rect.left,m_zoom_out2.rect.bottom));

			//m_Frame_graph1.RedrawWindow();
			//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

			m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

			m_Frame_graph2.Check_Contrast=TRUE;

			if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
			{
				if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
				{
					m_Frame_graph2.Check_Contrast=FALSE;
				}
			}

		}
	}
}
BOOL CImgAnaDetailBG::ZoomContrl2(CPoint point)
{
	BOOL ChckFlg=FALSE;
	//scale out:100 to 300%
	//scale it:100 to 10 %
	//percent tage:10%

	if(m_zoom_out2.rect.PtInRect(point))
	{
		if(m_zoom_ctrl2.rect.right>m_zoom_in2.rect.left&&(m_zoom_ctrl2.rect.right<m_zoom_out2.rect.left))
		{
			if (Percnt2>=MinZoo&&Percnt2<=MaxZoo-10)
			{
				Percnt2=Percnt2+10;
				if (Percnt2>=100&&Percnt2<=MaxZoo)
				{
					int delx=double((Percnt2-100)/double(MaxZoo-100))*double((m_zoom_out2.rect.left-m_zoom_in2.rect.right)/2);

					m_zoom_ctrl2.rect=CRect(((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+delx,
						m_zoom_in2.rect.top,
						((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+delx+20,
						m_zoom_in2.rect.bottom);

					CRect rect=m_Frame_graph2.rcWindow;
					m_RectDicom2=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}
				}


				if (Percnt2<100&&Percnt2>=MinZoo)
				{	
					int delx=double(-Percnt+100)*((m_zoom_out2.rect.left-m_zoom_in2.rect.right)/2)/(100-MinZoo);
					m_zoom_ctrl2.rect=CRect(((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)-delx,
						m_zoom_in2.rect.top,
						((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+20-delx,
						m_zoom_in2.rect.bottom);

					CRect rect=m_Frame_graph2.rcWindow;

					m_RectDicom2=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}

				}

				char *intStr = new char[10];
				itoa(Percnt2,intStr,10);
				PerCap2=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out2.rect.left-20,m_zoom_out2.rect.top-20,m_zoom_out2.rect.right+10,m_zoom_out2.rect.top));
				RedrawWindow(CRect(m_zoom_in2.rect.right,m_zoom_in2.rect.top,m_zoom_out2.rect.left,m_zoom_out2.rect.bottom));

				if (Percnt2==100)
				{
					CRect rect=m_Frame_graph2.rcWindow;
					m_RectDicom2=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}
				}


				int ratex,ratey;
				ratex=(Percnt2-100)*m_Frame_graph2.size_x/2/100;
				ratey=(Percnt2-100)*m_Frame_graph2.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom2.left-ratex,m_RectDicom2.top-ratey,m_RectDicom2.right+ratex,m_RectDicom2.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom2=rectemp;
				}


				//m_Frame_graph1.RedrawWindow();
				//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);
				ChckFlg=TRUE;

				m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

				m_Frame_graph2.Check_Contrast=TRUE;

				if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
				{
					if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
					{
						m_Frame_graph2.Check_Contrast=FALSE;
					}

				}

				//m_Frame_graph1.RedrawWindow();
			}

		}

	}


	//zoom in
	if(m_zoom_in2.rect.PtInRect(point))
	{
		if(m_zoom_in2.rect.right<m_zoom_ctrl2.rect.left&&(m_zoom_ctrl2.rect.right<m_zoom_out2.rect.right))
		{
			if (Percnt2>=MinZoo+10&&Percnt2<MaxZoo)
			{
				Percnt2=Percnt2-10;
				if (Percnt2>100&&Percnt2<MaxZoo)
				{
					int delx=double(Percnt2-100)/double(MaxZoo-100)*double((m_zoom_out2.rect.left-m_zoom_in2.rect.right)/2);
					m_zoom_ctrl2.rect=CRect(((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+delx,
						m_zoom_in2.rect.top,
						((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+20+delx,
						m_zoom_in2.rect.bottom);


					CRect rect=m_Frame_graph2.rcWindow;
					m_RectDicom2=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}


				}

				if (Percnt2<100&&Percnt2>=10)
				{
					int delx=double(-Percnt2+100)*((m_zoom_out2.rect.left-m_zoom_in2.rect.right)/2)/(100-MinZoo);

					m_zoom_ctrl2.rect=CRect(((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)-delx,
						m_zoom_in2.rect.top,
						((m_zoom_in2.rect.left+m_zoom_in2.rect.right)/2+(m_zoom_out2.rect.right-m_zoom_in2.rect.right)/2)+20-delx,
						m_zoom_in2.rect.bottom);


					CRect rect=m_Frame_graph2.rcWindow;
					m_RectDicom2=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}

				}

				if (Percnt2==100)
				{
					CRect rect=m_Frame_graph2.rcWindow;
					m_RectDicom=rect;
					int tmp=rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows;
					if (rect.Width()>=tmp)
					{
						m_RectDicom2.left=rect.Width()/2-rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;
						m_RectDicom2.right=rect.Width()/2+rect.Height()*m_Frame_graph2.nCols/m_Frame_graph2.nRows/2;

					}
					else 
					{
						m_RectDicom2.top=rect.Height()/2-rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;
						m_RectDicom2.bottom=rect.Height()/2+rect.Width()*m_Frame_graph2.nRows/m_Frame_graph2.nCols/2;

					}
				}


				char *intStr = new char[10];
				itoa(Percnt,intStr,10);
				PerCap=CString(intStr)+"%";
				delete []intStr;

				RedrawWindow(CRect(m_zoom_out2.rect.left-20,m_zoom_out2.rect.top-20,m_zoom_out2.rect.right+10,m_zoom_out2.rect.top));
				RedrawWindow(CRect(m_zoom_in2.rect.right,m_zoom_in2.rect.top,m_zoom_out2.rect.left,m_zoom_out2.rect.bottom));

				int ratex,ratey;

				ratex=(Percnt2-100)*m_Frame_graph2.size_x/2/100;
				ratey=(Percnt2-100)*m_Frame_graph2.size_y/2/100;
				CRect rectemp=CRect(m_RectDicom2.left-ratex,m_RectDicom2.top-ratey,m_RectDicom2.right+ratex,m_RectDicom2.bottom+ratey);

				if (rectemp.Width()>0&&rectemp.Height()>0)
				{
					m_RectDicom2=rectemp;
				}

				//m_Frame_graph1.RedrawWindow();
				//m_Frame_graph1.PlayFrame_Float(m_Frame_graph1.pDatatmp,m_Frame_graph1.nCols,m_Frame_graph1.nRows,0,1,m_RectDicom,0);

				ChckFlg=TRUE;

				m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

				m_Frame_graph2.Check_Contrast=TRUE;

				if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
				{
					if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
					{
						m_Frame_graph2.Check_Contrast=FALSE;
					}

				}

			}
		}

	}

	return ChckFlg;

}
void CImgAnaDetailBG::Gauss_Filter2()
{
	CGaussDlg dlg;
	if (dlg.DoModal()==IDOK&&dlg.m_sigma>0)
	{
		int sizek=0;
		int sigma_1=0;
		if(dlg.m_sigma%2==0)
		{
			sizek=dlg.m_sigma+1;
			sigma_1=double(dlg.m_sigma)/double(2);
		}
		else
		{
			sizek=dlg.m_sigma;
			sigma_1=double(dlg.m_sigma-1)/double(2);
		}

		if (sigma_1>0)
		{
			double **Gkernel;
			Gkernel=new double *[sizek];
			for (int i=0;i<sizek;i++)
			{
				Gkernel[i]=new double [sizek];
			}

			Gkernel=FunctGauss(Gkernel,dlg.m_sigma,sizek);

			for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
			{
				m_Frame_graph2.pDatatmp[i]=0;	
				m_Frame_graph2.pDatatmp1[i]=0;

			}

			double sum1=0;
			int FrmLength=m_Frame_graph2.nCols*m_Frame_graph2.nRows;

			for (int nFrm=0;nFrm<m_Frame_graph2.nFrame;nFrm++)
			{
				for (int i=int(sizek/2);i<m_Frame_graph2.nRows-int(sizek/2);i++)
				{
					for (int j=int(sizek/2);j<m_Frame_graph2.nCols-int(sizek/2);j++)
					{
						int temp=FrmLength*nFrm+i*m_Frame_graph2.nCols+j;
						int cnt=0;

						for (int k=0;k<sizek;k++)
						{
							for (int q=0;q<sizek;q++)
							{
								int temp2=FrmLength*nFrm+(i+int(sizek/2)-k)*m_Frame_graph2.nCols+j+int(sizek/2)-q;

								if (temp2<0||temp2>=m_Frame_graph2.LengthFrm) continue;

								sum1=sum1+(m_Frame_graph2.pData[temp2])*Gkernel[k][q];							
								cnt=cnt+1;
							}
						}						

						m_Frame_graph2.pDatatmp[temp]=(int(sum1));
						m_Frame_graph2.pDatatmp1[temp]=(int(sum1));					
						sum1=0;
					}
				}
			}


			//ROIAna.RedrawWindow();
			m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

			m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

			m_Frame_graph2.Check_Contrast=TRUE;

			if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
			{
				if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
				{
					m_Frame_graph2.Check_Contrast=FALSE;
				}

			}

			for (int i=0;i<sizek;i++) delete []Gkernel[i];
			delete []Gkernel;
			Gkernel=0;

			Pre_Filter2=Curr_Filter2;
			Curr_Filter2=IDB_MENU_GAUSS2;

		}	
	}

}
void CImgAnaDetailBG::Median_Filter2()
{
	CMedianFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
		{
			m_Frame_graph2.pDatatmp[i]=0;	
			m_Frame_graph2.pDatatmp1[i]=0;

		}


		int FrmLength=m_Frame_graph2.nCols*m_Frame_graph2.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph2.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph2.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph2.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph2.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph2.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph2.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph2.pData[temp2]);
							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph2.pDatatmp[temp]=(int(Median_Sort(Gkernel,sizew)));		
					m_Frame_graph2.pDatatmp1[temp]=(int(Median_Sort(Gkernel,sizew)));	

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

		m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph2.Check_Contrast=TRUE;

		if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
		{
			if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph2.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter2=Curr_Filter2;
		Curr_Filter2=IDB_MENU_MED2;

	}

}
void CImgAnaDetailBG::Mean_Filter2()
{	
	CMeanFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
		{
			m_Frame_graph2.pDatatmp[i]=0;	
			m_Frame_graph2.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph2.nCols*m_Frame_graph2.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph2.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph2.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph2.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph2.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph2.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph2.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph2.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph2.pDatatmp[temp]=(int(Mean_Avg(Gkernel,sizew)));
					m_Frame_graph2.pDatatmp1[temp]=(int(Mean_Avg(Gkernel,sizew)));

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp1,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

		m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph2.Check_Contrast=TRUE;

		if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
		{
			if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph2.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter2=Curr_Filter2;
		Curr_Filter2=IDB_MENU_MEAN2;

	}

}
void CImgAnaDetailBG::Max_Filter2()
{
	CMaxFlt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
		{
			m_Frame_graph2.pDatatmp[i]=0;	
			m_Frame_graph2.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph2.nCols*m_Frame_graph2.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph2.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph2.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph2.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph2.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph2.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph2.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph2.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph2.pDatatmp[temp]=(int(Max_Arr(Gkernel,sizew)));	
					m_Frame_graph2.pDatatmp[temp]=(int(Max_Arr(Gkernel,sizew)));	

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

		m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph2.Check_Contrast=TRUE;

		if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
		{
			if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph2.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter2=Curr_Filter2;
		Curr_Filter2=IDB_MENU_MAX2;

	}


}
void CImgAnaDetailBG::Min_Filter2()
{	
	CMinFilt dlg;

	if (dlg.DoModal()==IDOK&&(dlg.m_windown%2)!=0)
	{
		int sizew=dlg.m_windown;

		double *Gkernel;

		Gkernel=new double [sizew*sizew];

		for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
		{
			m_Frame_graph2.pDatatmp[i]=0;	
			m_Frame_graph2.pDatatmp1[i]=0;

		}

		int FrmLength=m_Frame_graph2.nCols*m_Frame_graph2.nRows;

		for (int nFrm=0;nFrm<m_Frame_graph2.nFrame;nFrm++)
		{
			for (int i=int(sizew/2);i<m_Frame_graph2.nRows-int(sizew/2);i++)
			{
				for (int j=int(sizew/2);j<m_Frame_graph2.nCols-int(sizew/2);j++)
				{
					int temp=FrmLength*nFrm+i*m_Frame_graph2.nCols+j;
					int cnt=0;
					for (int k=0;k<sizew;k++)
					{
						for (int q=0;q<sizew;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizew/2)-k)*m_Frame_graph2.nCols+j+int(sizew/2)-q;

							if (temp2<0||temp2>=m_Frame_graph2.LengthFrm) continue;

							//sum1=sum1+Char2Int(DisGraph.pData[DisGraph.ImgSelect1][temp2])*Gkernel[k][q];
							Gkernel[k*sizew+q]=(m_Frame_graph2.pData[temp2]);

							cnt=cnt+1;

						}
					}


					if (cnt<sizew*sizew) continue;	

					m_Frame_graph2.pDatatmp[temp]=(int(Min_Arr(Gkernel,sizew)));	
					m_Frame_graph2.pDatatmp[temp]=(int(Min_Arr(Gkernel,sizew)));		

				}
			}
		}

		//ROIAna.RedrawWindow();
		m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

		m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

		m_Frame_graph2.Check_Contrast=TRUE;

		if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
		{
			if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
			{
				m_Frame_graph2.Check_Contrast=FALSE;
			}

		}

		delete []Gkernel;
		Gkernel=0;

		Pre_Filter2=Curr_Filter2;
		Curr_Filter2=IDB_MENU_MIN2;
	}


}
void CImgAnaDetailBG::None_Filter2()
{
	for (int i=0;i<m_Frame_graph2.LengthFrm;i++)
	{
		m_Frame_graph2.pDatatmp[i]=m_Frame_graph2.pData[i];	
		m_Frame_graph2.pDatatmp1[i]=m_Frame_graph2.pData[i];

	}
	m_Frame_graph2.PlayFrame_Float(m_Frame_graph2.pDatatmp,m_Frame_graph2.nCols,m_Frame_graph2.nRows,0,1,m_RectDicom2,0);

	m_Frame_graph2.Chck_Redraw_Wnd=TRUE;	

	m_Frame_graph2.Check_Contrast=TRUE;

	if (m_Frame_graph2.NoPoly>0||m_Frame_graph2.NoRoiCir>0||m_Frame_graph2.NoRoiRect>0)
	{
		if (m_Frame_graph2.Vertex_Rect_Pre>=0||m_Frame_graph2.Vertex_Cir_Pre>=0||m_Frame_graph2.Vertex_Poly_Pre>=0)
		{
			m_Frame_graph2.Check_Contrast=FALSE;
		}

	}

}