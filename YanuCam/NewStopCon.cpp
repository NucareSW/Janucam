// NewStopCon.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "NewStopCon.h"


// CNewStopCon dialog

IMPLEMENT_DYNAMIC(CNewStopCon, CWnd)

CNewStopCon::CNewStopCon()
{
	m_img_bg = GetPngResource(IDB_BG_STUDY);
	m_img_bg_bottom = GetPngResource(IDB_BG_STD_ACQ);
	m_img_bg_bottomL = GetPngResource(IDB_BG_STD_ACQ_L);
	m_img_bg_bottomR = GetPngResource(IDB_BG_STD_ACQ_R);

	m_btn_update.IsMouse_on= false;
	m_btn_update.IsMouse_Clicked= false;
	m_btn_update.Img_bg = GetPngResource(IDB_BITMAP_UPDATE1);
	m_btn_update.Img_Mouse_On = GetPngResource(IDB_BITMAP_UPDATE2);
	m_btn_update.Img_now = m_btn_update.Img_bg;


	m_btn_Add.IsMouse_on= false;
	m_btn_Add.IsMouse_Clicked= false;
	m_btn_Add.Img_bg = GetPngResource(IDB_BTN_ADD);
	m_btn_Add.Img_Mouse_On = GetPngResource(IDB_BTN_ADD_ON);
	m_btn_Add.Img_now = m_btn_Add.Img_bg;
	

	m_btn_Delete.IsMouse_on= false;
	m_btn_Delete.IsMouse_Clicked= false;
	m_btn_Delete.Img_bg = GetPngResource(IDB_BTN_DEL);
	m_btn_Delete.Img_Mouse_On = GetPngResource(IDB_BTN_DEL_ON);
	m_btn_Delete.Img_now = m_btn_Delete.Img_bg;

	cnt_view_det1=0;
	cnt_view_det2=0;


	First=TRUE;

}

CNewStopCon::~CNewStopCon()
{
	DestroyWindow();
}

void CNewStopCon::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);	
}


BEGIN_MESSAGE_MAP(CNewStopCon, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(1001, &CNewStopCon::OnBnCheck1)
	ON_BN_CLICKED(1002, &CNewStopCon::OnBnCheck2)
	//ON_BN_CLICKED(1003, &CNewStopCon::OnBnCheck3)
	ON_BN_CLICKED(1008, &CNewStopCon::OnBnDet1)
	ON_BN_CLICKED(1009, &CNewStopCon::OnBnDet2)
	ON_BN_CLICKED(1010, &CNewStopCon::OnBnViewCount)
	ON_BN_CLICKED(1011, &CNewStopCon::OnBnViewDet1)
	ON_BN_CLICKED(1012, &CNewStopCon::OnBnViewDet2)
	ON_BN_CLICKED(1014, &CNewStopCon::OnBnStaticMode)
	ON_BN_CLICKED(1015, &CNewStopCon::OnBnDynamicMode)
	ON_EN_CHANGE(1016,&CNewStopCon::OnTimeFrameChange)
	ON_NOTIFY(NM_CLICK, 1013, &CNewStopCon::OnNMClickList1)
	ON_NOTIFY(NM_CUSTOMDRAW, 1013, &CNewStopCon::OnNMCustomdraw)
	ON_WM_CREATE()
	ON_WM_MOVE()
END_MESSAGE_MAP()


// CNewStopCon message handlers
void CNewStopCon::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here


	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);
	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가

		SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	//-------------------------------------------------------------------------------------
		_G->DrawImage(&Image(m_img_bg_bottomL),0,0,Image(m_img_bg_bottomL).GetWidth(),m_MainRect.Height());
		_G->DrawImage(&Image(m_img_bg_bottom),Image(m_img_bg_bottomL).GetWidth(),0,m_MainRect.Width()-(Image(m_img_bg_bottomL).GetWidth()*2),m_MainRect.Height());
		_G->DrawImage(&Image(m_img_bg_bottomR),m_MainRect.Width()-Image(m_img_bg_bottomR).GetWidth(),0,Image(m_img_bg_bottomR).GetWidth(),m_MainRect.Height());

	//draw text in here
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleRegular,UnitPixel);
	CString text_infor;



	text_infor.Format(_T("%s"),_T("Stop Conditions"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.05)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Detector 1"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1+35), (m_MainRect.Height()*0.15)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

// 	text_infor.Format(_T("%s"),_T("Detector 2"));
// 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1+35), (m_MainRect.Height()*0.25)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Time"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15+35), (m_MainRect.Height()*0.25)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Counts"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15+35), (m_MainRect.Height()*0.35)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


// 	text_infor.Format(_T("%s"),_T("Time and Counts"));
// 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15+35), (m_MainRect.Height()*0.55)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Setting Time"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15), (m_MainRect.Height()*0.45)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Setting Counts"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15), (m_MainRect.Height()*0.55)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//text_infor.Format(_T("%s"),_T("First View by Counts"));
	//_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.15+35), (m_MainRect.Height()*0.85)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Acquisition Mode"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.65)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Static Mode"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1+35), (m_MainRect.Height()*0.75)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Dynamic Mode"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1+35), (m_MainRect.Height()*0.85)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Frame Time(s)"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1+150), (m_MainRect.Height()*0.85)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	//view control
	text_infor.Format(_T("%s"),_T("View Control"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.5), (m_MainRect.Height()*0.05)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Name of View"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.5), (m_MainRect.Height()*0.15)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
	
	text_infor.Format(_T("%s"),_T("Detector 1"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.5+35), (m_MainRect.Height()*0.3)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//text_infor.Format(_T("%s"),_T("Detector 2"));
	//_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.75+35), (m_MainRect.Height()*0.3)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//draw box
	Draw_box(_G,CRect(m_MainRect.Width()*0.05-10,m_MainRect.Height()*0.05-10,m_MainRect.Width()*0.3+180,m_MainRect.Height()*0.95));
	Draw_box(_G,CRect(m_MainRect.Width()*0.3+200,m_MainRect.Height()*0.05-10,m_MainRect.Width()*0.9,m_MainRect.Height()*0.95));

	

// 	text_infor.Format(_T("%s"),_T("Frame Rate"));
// 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.8)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
// 
// 	text_infor.Format(_T("%s"),_T("6   Frames/minute"));
// 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.2), (m_MainRect.Height()*0.8)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
// 
	

	//insert saving button
	//insert button
	_G->DrawImage(&Image(m_btn_update.Img_now),m_btn_update.rect.left,m_btn_update.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Add.Img_now),m_btn_Add.rect.left,m_btn_Add.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Delete.Img_now),m_btn_Delete.rect.left,m_btn_Delete.rect.top,35,35);

	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;

}
void CNewStopCon::Draw_box(Graphics *G, CRect Rect)
{
	G->FillRectangle(&SolidBrush(Color(255*0.25,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}

void CNewStopCon::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here


	m_btn_update.rect = CRect(m_MainRect.Width()*0.96,
								m_MainRect.Height()*0.5, 
								m_MainRect.Width()*0.96+Image(m_btn_update.Img_now).GetWidth(),
								m_MainRect.Height()*0.5+Image(m_btn_update.Img_now).GetHeight());
	m_btn_Add.rect = CRect(m_MainRect.Width()*0.6+100+35,
							m_MainRect.Height()*0.15-10,
							m_MainRect.Width()*0.6+100+35+Image(m_btn_update.Img_now).GetWidth(),
							m_MainRect.Height()*0.15-10+Image(m_btn_update.Img_now).GetHeight());
	m_btn_Delete.rect =  CRect(m_MainRect.Width()*0.6+100+35+50,
								m_MainRect.Height()*0.15-10,
								m_MainRect.Width()*0.6+100+35+50+Image(m_btn_update.Img_now).GetWidth(),
								m_MainRect.Height()*0.15-10+Image(m_btn_update.Img_now).GetHeight());

	if (m_ctrlck1)
	{
	
		m_box_det1.MoveWindow(CRect(m_MainRect.Width()*0.1,m_MainRect.Height()*0.15,m_MainRect.Width()*0.1+15,m_MainRect.Height()*0.15+15));

		m_box_det2.MoveWindow(CRect(m_MainRect.Width()*0.1,m_MainRect.Height()*0.25,m_MainRect.Width()*0.1+15,m_MainRect.Height()*0.25+15));

		m_ctrlck1.MoveWindow(CRect(m_MainRect.Width()*0.15,m_MainRect.Height()*0.25,m_MainRect.Width()*0.15+15,m_MainRect.Height()*0.25+15));

		m_ctrlck2.MoveWindow(CRect(m_MainRect.Width()*0.15,m_MainRect.Height()*0.35,m_MainRect.Width()*0.15+15,m_MainRect.Height()*0.35+15));

		//m_ctrlck3.MoveWindow(CRect(m_MainRect.Width()*0.15,m_MainRect.Height()*0.55,m_MainRect.Width()*0.15+15,m_MainRect.Height()*0.55+15));

		m_ctrl4.MoveWindow(CRect(m_MainRect.Width()*0.3,m_MainRect.Height()*0.45,m_MainRect.Width()*0.3+70,m_MainRect.Height()*0.45+20));

		m_ctrl5.MoveWindow(CRect(m_MainRect.Width()*0.3+100,m_MainRect.Height()*0.45,m_MainRect.Width()*0.3+170,m_MainRect.Height()*0.45+100));

		m_ctrl6.MoveWindow(CRect(m_MainRect.Width()*0.3,m_MainRect.Height()*0.55,m_MainRect.Width()*0.3+70,m_MainRect.Height()*0.55+20));

		m_ctrl7.MoveWindow(CRect(m_MainRect.Width()*0.3+100,m_MainRect.Height()*0.55,m_MainRect.Width()*0.3+170,m_MainRect.Height()*0.55+100));

		m_static_mode.MoveWindow(CRect(m_MainRect.Width()*0.1,m_MainRect.Height()*0.75,m_MainRect.Width()*0.1+15,m_MainRect.Height()*0.75+15));

		m_dynamic_mode.MoveWindow(CRect(m_MainRect.Width()*0.1,m_MainRect.Height()*0.85,m_MainRect.Width()*0.1+15,m_MainRect.Height()*0.85+15));

		m_Frame_time_box.MoveWindow(CRect(m_MainRect.Width()*0.1+250,m_MainRect.Height()*0.85,m_MainRect.Width()*0.1+250+70,m_MainRect.Height()*0.85+20));

		/*m_box_view.MoveWindow(CRect(m_MainRect.Width()*0.15,
									m_MainRect.Height()*0.85,
									m_MainRect.Width()*0.15+15,
									m_MainRect.Height()*0.85+15));

									*/
		m_name_view.MoveWindow(CRect(m_MainRect.Width()*0.6,
										m_MainRect.Height()*0.15,
										m_MainRect.Width()*0.6+100,
										m_MainRect.Height()*0.15+20));
		m_view_det1.MoveWindow(CRect(m_MainRect.Width()*0.5,
									m_MainRect.Height()*0.3,
									m_MainRect.Width()*0.5+15,
									m_MainRect.Height()*0.3+15));
// 		m_view_det2.MoveWindow(CRect(m_MainRect.Width()*0.75,
// 										m_MainRect.Height()*0.3,
// 										m_MainRect.Width()*0.75+15,
// 										m_MainRect.Height()*0.3+15));

		CRect rect1=CRect(m_MainRect.Width()*0.5,
							m_MainRect.Height()*0.4,
							m_MainRect.Width()*0.95,
							m_MainRect.Height()*0.95);

		m_list_det1.MoveWindow(rect1);




		int m_width=rect1.Width();	
		m_list_det1.SetColumnWidth(0,m_width*1/5);
		m_list_det1.SetColumnWidth(1,m_width*2/5);
		m_list_det1.SetColumnWidth(2,m_width*2/5);
		


// 		m_list_det2.MoveWindow(CRect(m_MainRect.Width()*0.75,
// 									m_MainRect.Height()*0.4,
// 									m_MainRect.Width()*0.95,
// 									m_MainRect.Height()*0.8));

		m_width=m_MainRect.Width()*0.7-m_MainRect.Width()*0.5;
// 		m_list_det2.SetColumnWidth(0,m_width*1/5);
// 		m_list_det2.SetColumnWidth(1,m_width*2/5);
// 		m_list_det2.SetColumnWidth(2,m_width*2/5);

	}
}



void CNewStopCon::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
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
	//add button

	if(m_btn_Add.rect.PtInRect(point)) 
	{
		if(m_btn_Add.IsMouse_on == false)
		{
			m_btn_Add.Img_now = m_btn_Add.Img_Mouse_On;
			m_btn_Add.IsMouse_on = true;
			RedrawWindow(m_btn_Add.rect);
		}
	}

	else if(m_btn_Add.IsMouse_on == true)
	{
		m_btn_Add.Img_now = m_btn_Add.Img_bg;
		m_btn_Add.IsMouse_on = false;
		RedrawWindow(m_btn_Add.rect);
	}

	//delete button
	if(m_btn_Delete.rect.PtInRect(point)) 
	{
		if(m_btn_Delete.IsMouse_on == false)
		{
			m_btn_Delete.Img_now = m_btn_Delete.Img_Mouse_On;
			m_btn_Delete.IsMouse_on = true;
			RedrawWindow(m_btn_Delete.rect);
		}
	}

	else if(m_btn_Delete.IsMouse_on == true)
	{
		m_btn_Delete.Img_now = m_btn_Delete.Img_bg;
		m_btn_Delete.IsMouse_on = false;
		RedrawWindow(m_btn_Delete.rect);
	}



	CWnd::OnMouseMove(nFlags, point);
}

void CNewStopCon::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_btn_update.rect.PtInRect(point)) 
	{
		if (FileWritingStop("StopDet1.txt")==TRUE)
		{
			FILE *f;
			f=fopen("StopAllInfor.txt","w");
			fclose(f);

			//writing file to keep same value when changing tab
			//FILE *f;
			f=fopen("StopAllInfor.txt","w");

			int m1=m_box_det1.GetCheck();
			int m2=m_box_det2.GetCheck();

			fprintf(f,"%d\n",m_box_det1.GetCheck()); //box check Det1 condition 
			fprintf(f,"%d\n",m_box_det2.GetCheck()); //box check Det2 condition
			fprintf(f,"%d\n",m_ctrlck1.GetCheck()); //time check
			fprintf(f,"%d\n",m_ctrlck2.GetCheck()); //count check
			fprintf(f,"%d\n",0/*m_ctrlck3.GetCheck()*/); //time and counts check
			CString str;
			m_ctrl4.GetWindowText(str);
			fprintf(f,"%s\n",str); //window text of Time
			m_ctrl5.GetWindowText(str);
			fprintf(f,"%s\n",str); //window text of Time unit
			m_ctrl6.GetWindowText(str);
			fprintf(f,"%s\n",str); //window text of count
			m_ctrl7.GetWindowText(str);
			fprintf(f,"%s\n",str); //window text of count unit			
			fprintf(f,"%d\n",0); //first by view check box
			fprintf(f,"%d\n",m_view_det1.GetCheck()); //detector 1 view box check
			fprintf(f,"%d\n",0); //detector 2 view box check
			fclose(f);

			MessageBox("Saved Successfully","Notification",MB_OK);
			//structure of ViewDet.text
			//line 1:view
			//line 2:detector1
			//line 3:stop condition

			f=fopen("ViewDet1.txt","w");
			for (int i=0;i<m_list_det1.GetItemCount();i++)
			{
				fprintf(f,"%s\n",m_list_det1.GetItemText(i,0));
				fprintf(f,"%s\n",m_list_det1.GetItemText(i,1));
				fprintf(f,"%s\n",m_list_det1.GetItemText(i,2));

			}
			fclose(f);

			
			CString tmp;
			m_name_view.GetWindowText(tmp);
			if (tmp!="")
			{
				f=fopen("NameViewDet1.txt","w");
				fprintf(f,"%s\n",tmp);

				fclose(f);

			}
			

	
		}

		else AfxMessageBox("You should put full information.");


	
	}
	if (m_btn_Add.rect.PtInRect(point))
	{
		if (m_view_det1.GetCheck()==TRUE)
		{
			if (FileWritingStop("StopDet1.txt")==TRUE)
			{
				FILE *f;
				char* str1=new char[1000];
				f=fopen(_T("ViewDet1.txt"),"r");
				int cnt1=0;				
				while(fgets(str1,1000,f))
				{
					cnt1=cnt1+1;
				}
				fclose(f);

				if (cnt1>=3)
				{
					cnt_view_det1=double(cnt1)/double(3);
				}			


				InsertViewDet1();	

				CString tmp;
				m_name_view.GetWindowText(tmp);
				if (tmp!="")
				{
					f=fopen("NameViewDet1.txt","w");
					fprintf(f,"%s\n",tmp);

					fclose(f);

				}


				

				f=fopen("ViewDet1.txt","w");
				for (int i=0;i<m_list_det1.GetItemCount();i++)
				{
					fprintf(f,"%s\n",m_list_det1.GetItemText(i,0));
					fprintf(f,"%s\n",m_list_det1.GetItemText(i,1));
					fprintf(f,"%s\n",m_list_det1.GetItemText(i,2));

				}
				fclose(f);


				m_list_det1.DeleteAllItems();
				KeepStatus();




			}
			else AfxMessageBox("You should put full information.");
								
		}


	}

	if (m_btn_Delete.rect.PtInRect(point))
	{
		//if (cnt_view_det1>0)
		{
			for (int nItem = 0; nItem < m_list_det1.GetItemCount(); nItem++)
			{
				if (m_list_det1.GetItemState(nItem, LVIS_SELECTED) == LVIS_SELECTED)
				{
					m_list_det1.DeleteItem(nItem);
					cnt_view_det1--;
				}
			}
		}


		FILE *f;

		f=fopen("ViewDet1.txt","w");
		for (int i=0;i<m_list_det1.GetItemCount();i++)
		{
			fprintf(f,"%s\n",m_list_det1.GetItemText(i,0));
			fprintf(f,"%s\n",m_list_det1.GetItemText(i,1));
			fprintf(f,"%s\n",m_list_det1.GetItemText(i,2));

		}
		fclose(f);
		
		cnt_view_det1=0;
		m_list_det1.DeleteAllItems();
		KeepStatus();



	}


	CWnd::OnLButtonUp(nFlags, point);
}


HBRUSH CNewStopCon::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==1001||pWnd->GetDlgCtrlID()==1002||pWnd->GetDlgCtrlID()==1003||pWnd->GetDlgCtrlID()==1008||
		pWnd->GetDlgCtrlID()==1009||pWnd->GetDlgCtrlID()==1010||pWnd->GetDlgCtrlID()==1011||pWnd->GetDlgCtrlID()==1012)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}

	return hbr;
}

void CNewStopCon::OnBnDet1()
{

	if (m_box_det1.GetCheck())
	{
		m_box_det1.SetCheck(0);	

		if (m_box_det2.GetCheck()==FALSE)
		{
			m_ctrlck1.EnableWindow(FALSE);
			m_ctrlck2.EnableWindow(FALSE);
			//m_ctrlck3.EnableWindow(FALSE);
			m_ctrlck1.SetCheck(0);
			m_ctrlck2.SetCheck(0);
		//	m_ctrlck3.SetCheck(0);
		}

	}
	else 
	{
		m_box_det1.SetCheck(1);
		m_ctrlck1.EnableWindow(TRUE);
		m_ctrlck2.EnableWindow(TRUE);
		//m_ctrlck3.EnableWindow(TRUE);

	}

}
void CNewStopCon::OnBnDet2()
{
	if (m_box_det2.GetCheck())
	{
		m_box_det2.SetCheck(0);

		if (m_box_det1.GetCheck()==FALSE)
		{
			m_ctrlck1.EnableWindow(FALSE);
			m_ctrlck2.EnableWindow(FALSE);
			//m_ctrlck3.EnableWindow(FALSE);
			m_ctrlck1.SetCheck(0);
			m_ctrlck2.SetCheck(0);
			//m_ctrlck3.SetCheck(0);
		}
	}
	else 
	{
		m_box_det2.SetCheck(1);
		m_ctrlck1.EnableWindow(TRUE);
		m_ctrlck2.EnableWindow(TRUE);
	//	m_ctrlck3.EnableWindow(TRUE);


	}


}

void CNewStopCon::OnBnViewCount()
{
/*	if (m_ctrlck3.GetCheck())
	{
		if (m_box_view.GetCheck())
		{
			m_box_view.SetCheck(0);

		}
		else 
		{
			m_box_view.SetCheck(1);

		}

	}

	*/
}

void CNewStopCon::OnBnCheck1()
{
	if (m_box_det1.GetCheck()||m_box_det2.GetCheck())
	{	
		if (m_ctrlck1.GetCheck())
		{	
			m_check1=FALSE;
			m_ctrlck1.SetCheck(0);
			m_ctrl4.EnableWindow(FALSE);
			m_ctrl5.EnableWindow(FALSE);
		}

		else
		{
			m_ctrlck1.SetCheck(1);
			m_check1=TRUE;
			m_check2=FALSE;
			//m_check3=FALSE;

	 		m_ctrl4.EnableWindow(TRUE);
	 		m_ctrl5.EnableWindow(TRUE);
	 		m_ctrl6.EnableWindow(FALSE);
	 		m_ctrl7.EnableWindow(FALSE);
	 
	 
	 		if (m_ctrlck2.GetCheck())
	 		{
	 			m_check2=FALSE;
	 			m_ctrlck2.SetCheck(0);
	 
	 		}
	 
// 	 		if (m_ctrlck3.GetCheck())
// 	 		{
// 	 			m_check3=FALSE;
// 	 			m_ctrlck3.SetCheck(0);
// 	 
// 	 		}
		}

	}

}

void CNewStopCon::OnBnCheck2()
{
	// TODO: Add your control notification handler code here
	if (m_box_det1.GetCheck()||m_box_det2.GetCheck())
	{
 		if (m_ctrlck2.GetCheck())
 		{
 			m_check2=FALSE;
 			m_ctrlck2.SetCheck(0);
	 
 			m_ctrl6.EnableWindow(FALSE);
 			m_ctrl7.EnableWindow(FALSE);
	 
 		}
 		else
 		{
 			m_check2=TRUE;
 			m_check1=FALSE;
 			
			
			//m_check3=FALSE;
	 
 			m_ctrlck2.SetCheck(1);
	 
 			m_ctrl4.EnableWindow(FALSE);
 			m_ctrl5.EnableWindow(FALSE);
 			m_ctrl6.EnableWindow(TRUE);
 			m_ctrl7.EnableWindow(TRUE);
	 
 			if (m_ctrlck1.GetCheck())
 			{
 				m_check1=FALSE;
 				m_ctrlck1.SetCheck(0);
	 
 			}
	 
//  			if (m_ctrlck3.GetCheck())
//  			{
//  				m_check3=FALSE;
//  				m_ctrlck3.SetCheck(0);
// 
// 	 
//  			}
	 
 		}
	}
}

// void CNewStopCon::OnBnCheck3()
// {
// 	// TODO: Add your control notification handler code here
// 	if (m_box_det1.GetCheck()||m_box_det2.GetCheck())
// 	{
//  		if (m_ctrlck3.GetCheck())
//  		{
//  			m_check3=FALSE;
//  			m_ctrlck3.SetCheck(0);
// 	 
//  			m_ctrl4.EnableWindow(FALSE);
//  			m_ctrl5.EnableWindow(FALSE);
//  			m_ctrl6.EnableWindow(FALSE);
//  			m_ctrl7.EnableWindow(FALSE);
// // 			m_box_view.EnableWindow(FALSE);
// // 			m_box_view.SetCheck(0);
// 	 
// 	 
//  		}
//  		else
//  		{
//  			m_check3=TRUE;
//  			m_check1=FALSE;
//  			m_check2=FALSE;
// 	 		
// 	 
//  			m_ctrlck3.SetCheck(1);
// 
// 			//m_box_view.EnableWindow(TRUE);
// 	 
//  			m_ctrl4.EnableWindow(TRUE);
//  			m_ctrl5.EnableWindow(TRUE);
//  			m_ctrl6.EnableWindow(TRUE);
//  			m_ctrl7.EnableWindow(TRUE);
// 	 
//  			if (m_ctrlck2.GetCheck())
//  			{
//  				m_check2=FALSE;
//  				m_ctrlck2.SetCheck(0);
// 	 
//  			}
// 	 
//  			if (m_ctrlck1.GetCheck())
//  			{
//  				m_check1=FALSE;
//  				m_ctrlck1.SetCheck(0);
// 	 
//  			}
// 	 
//  		}
// 	}
// }
void CNewStopCon::OnBnViewDet1()
{
	if (m_view_det1.GetCheck())
	{
		m_view_det1.SetCheck(0);
	}
	else
	{
		m_view_det1.SetCheck(1);
	}
}
void CNewStopCon::OnBnViewDet2()
{
// 	if (m_view_det2.GetCheck())
// 	{
// 		m_view_det2.SetCheck(0);
// 	}
// 	else
// 	{
// 		m_view_det2.SetCheck(1);
// 	}

}

int CNewStopCon::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_ctrlck1.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1001);
	m_ctrlck2.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1002);
	//m_ctrlck3.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1003);
	
	m_ctrl4.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1004);
	m_ctrl5.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1005);
	m_ctrl6.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1006);
	m_ctrl7.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1007);


	m_box_det1.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1008);
	m_box_det2.Create(NULL,WS_CHILD|/*WS_VISIBLE|*/BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1009);	
	//m_box_view.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1010);
	m_view_det1.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1011);
	//m_view_det2.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1012);	
	m_name_view.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1013);

// CBS_DROPDOWNLIST|  WS_VSCROLL | WS_TABSTOP|WS_VISIBLE|WS_CHILD
	m_list_det1.Create(WS_VISIBLE|WS_CHILD|LVS_REPORT|LVS_SHOWSELALWAYS|LVS_EX_GRIDLINES|WS_EX_STATICEDGE ,CRect(0,0,0,0),this,1013);
/*	m_list_det1.SetBkColor(RGB(128,128,128));*/


	m_static_mode.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1014);
	m_dynamic_mode.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1015);	
	m_Frame_time_box.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1016);

	
//	m_list_det2.Create(WS_VISIBLE|WS_CHILD|LVS_REPORT,CRect(0,0,0,0),this,1014);

 	UpdateData(TRUE);
 	m_ctrl5.SetDroppedWidth(1);
 	m_ctrl5.AddString(_T("mins"));
 	m_ctrl5.SetCurSel(0);
 
 	m_ctrl7.SetDroppedWidth(2);
 	m_ctrl7.AddString(_T("Kcounts"));
 	m_ctrl7.AddString(_T("Mcounts"));
 	m_ctrl7.SetCurSel(0);
 	
 


	m_list_det1.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_list_det1.InsertColumn(0,_T("View"));
	m_list_det1.InsertColumn(1,_T("Detector 1"));
	m_list_det1.InsertColumn(2,_T("Stop Condition"));

// 	m_list_det2.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
// 	m_list_det2.InsertColumn(0,_T("View"));
// 	m_list_det2.InsertColumn(1,_T("Detector 1"));
// 	m_list_det2.InsertColumn(2,_T("Stop Condition"));
// 


	//default
	if (/*m_check3!=1&&*/m_check2!=1)
	{
		m_box_det1.SetCheck(1);
		m_ctrlck1.SetCheck(1);
		m_view_det1.SetCheck(1);
	}


	KeepStatus();
	UpdateData(FALSE);


	m_check1=FALSE;
	m_check2=FALSE;
	//m_check3=FALSE;
	if (m_ctrlck1.GetCheck())
	{
		m_check1=TRUE;
	}
	if (m_ctrlck2.GetCheck())
	{
		
		m_check2=TRUE;
	}
// 	if (m_ctrlck3.GetCheck())
// 	{
// 		m_check3=TRUE;
// 	}
	

	if (m_check2)
	{
		m_ctrlck2.SetCheck(0);
		m_check2=FALSE;
		
	}
	return 0;
}


void CNewStopCon::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}

void CNewStopCon::InsertViewDet1()
{
	if (m_view_det1.GetCheck()==TRUE&&m_box_det1.GetCheck()==TRUE)
	{
		if (m_ctrlck1.GetCheck()||m_ctrlck2.GetCheck()/*||m_ctrlck3.GetCheck()*/)
		{
			CString m_str; 
			m_name_view.GetWindowText(m_str);
			if (m_str!="")
			{
				m_str.Format("%d",cnt_view_det1+1); 
				m_list_det1.InsertItem(cnt_view_det1,m_str);
				m_name_view.GetWindowText(m_str);
				m_list_det1.SetItemText(cnt_view_det1,1,m_str);

				m_str="";
				if (m_ctrlck1.GetCheck()) //time
				{
					m_ctrl4.GetWindowText(m_str);
					CString m_strunit;
					m_ctrl5.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
				}
				if (m_ctrlck2.GetCheck()) //counts
				{
					m_ctrl6.GetWindowText(m_str);
					CString m_strunit;
					m_ctrl7.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
				}	

// 				if (m_ctrlck3.GetCheck())//time+count
// 				{
// 
// 					m_ctrl4.GetWindowText(m_str);
// 					CString m_strunit;
// 					m_ctrl5.GetWindowText(m_strunit);
// 					m_str=m_str+" "+m_strunit;
// 					m_ctrl6.GetWindowText(m_strunit);
// 					m_str=m_str+" "+m_strunit;
// 					m_ctrl7.GetWindowText(m_strunit);
// 					m_str=m_str+" "+m_strunit;
// 
// 				}

				//adding
				if (m_str!="")
				{
					m_list_det1.SetItemText(cnt_view_det1,2,m_str);
				}
				cnt_view_det1++;
			}
			else MessageBox("Please fill name of view","Notification",MB_OK);
		}
		else MessageBox("Please choose Stop Condition","Notification",MB_OK);		
	}
	else MessageBox("Please choose Stop Condition","Notification",MB_OK);	
}
void CNewStopCon::InsertViewDet2()
{
/*	if (m_view_det2.GetCheck()==TRUE&&m_box_det2.GetCheck()==TRUE)
	{
		if (m_ctrlck1.GetCheck()||m_ctrlck2.GetCheck()||m_ctrlck3.GetCheck())
		{
			CString m_str; 
			m_name_view.GetWindowText(m_str);
			if (m_str!="")
			{
				m_str.Format("%d",cnt_view_det2+1); 
				m_list_det2.InsertItem(cnt_view_det2,m_str);
				m_name_view.GetWindowText(m_str);
				m_list_det2.SetItemText(cnt_view_det2,1,m_str);

				m_str="";
				if (m_ctrlck1.GetCheck()) //time
				{
					m_ctrl4.GetWindowText(m_str);
					CString m_strunit;
					m_ctrl5.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
				}
				if (m_ctrlck2.GetCheck()) //counts
				{
					m_ctrl6.GetWindowText(m_str);
					CString m_strunit;
					m_ctrl7.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
				}	

				if (m_ctrlck3.GetCheck())//time+count
				{

					m_ctrl4.GetWindowText(m_str);
					CString m_strunit;
					m_ctrl5.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
					m_ctrl6.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;
					m_ctrl7.GetWindowText(m_strunit);
					m_str=m_str+" "+m_strunit;

				}

				//adding
				if (m_str!="")
				{
					m_list_det2.SetItemText(cnt_view_det2,2,m_str);
				}
				cnt_view_det2++;
			}
			else MessageBox("Please fill name of view","Notification",MB_OK);
		}
		else MessageBox("Please choose Stop Condition","Notification",MB_OK);		
	}
	else MessageBox("Please choose Stop Condition","Notification",MB_OK);	


	*/
}
void CNewStopCon::OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult)
{

	LPNMITEMACTIVATE pNMItem = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	NM_LISTVIEW *pNMList = (NM_LISTVIEW*)pNMHDR;
	int itemindex= pNMList->iItem;

	CString m_id,m_name,m_study;

	if (itemindex!=-1)
	{
		m_id=m_list_det1.GetItemText(itemindex,0);
		m_name=m_list_det1.GetItemText(itemindex,1);
		m_study=m_list_det1.GetItemText(itemindex,2);
		
	}

	FILE *f;


	f=fopen("SelectedRow.txt","w");
	fprintf(f,"%s\n",m_id);	
	fprintf(f,"%s\n",m_name);	
	fprintf(f,"%s\n",m_study);

	fclose(f);





	*pResult = 0;
	
}
void CNewStopCon::OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVCUSTOMDRAW* pLV = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);

	*pResult = 0;

	switch(pLV->nmcd.dwDrawStage)
	{
	case CDDS_PREPAINT:
		*pResult = CDRF_NOTIFYITEMDRAW;
		break;

	case CDDS_ITEMPREPAINT:
		pLV->clrTextBk = RGB(128, 128, 128);
		*pResult = CDRF_DODEFAULT;
		break;
	}
}
BOOL CNewStopCon::FileWritingStop(CString FileName)
{
	BOOL FirstChck=TRUE;
	int m_time;
	CString m_timeunit;
	int m_count;
	CString m_countunit;
	CString str;

	m_ctrl4.GetWindowText(str);
	m_time=atof(str);
	m_ctrl6.GetWindowText(str);
	m_count=atof(str);

	m_ctrl5.GetWindowText(m_timeunit);
	m_ctrl7.GetWindowText(m_countunit);


	int m_check;
	m_check=0;
	if (m_check1==TRUE)
	{
		m_check=1;
	}
	if (m_check2==TRUE)
	{
		m_check=2;
	}

// 	if (m_check3==TRUE)
// 	{
// 		m_check=3;
// 	}

	// 	FILE *f;
	// 	f=fopen(FileName,"w");


	switch(m_check)
	{
	case 1:
		if (m_time>0&&m_timeunit!="")
		{
			// 			fprintf(f,"%s\n","Time");
			// 			fprintf(f,"%d\n",m_time);
			// 			fprintf(f,"%s\n",m_timeunit);
			// 
			// 			FILE *f1;
			// 			f1=fopen(_T("StopSign.txt"),"w");
			// 			fprintf(f1,"%s\n","FALL");
			// 			fclose(f1);
		}
		else
		{
			//AfxMessageBox("You should put full information.");
			FirstChck=FALSE;
		}

		break;
	case 2:

		if (m_count>0&&m_countunit!="")
		{
			// 			fprintf(f,"%s\n","Count");
			// 			fprintf(f,"%d\n",m_count);
			// 			fprintf(f,"%s\n",m_countunit);
			// 
			// 			FILE *f1;
			// 			f1=fopen(_T("StopSign.txt"),"w");
			// 			fprintf(f1,"%s\n","FALL");
			// 			fclose(f1);
		}
		else {
			//AfxMessageBox("You should put full information.");
			FirstChck=FALSE;
		}


		break;
	case 3:
		if (m_count>0&&m_countunit!=""&&m_time>0&&m_timeunit!="")
		{
			// 			fprintf(f,"%s\n","Time and Count");
			// 			fprintf(f,"%d\n",m_time);
			// 			fprintf(f,"%s\n",m_timeunit);
			// 			fprintf(f,"%d\n",m_count);
			// 			fprintf(f,"%s\n",m_countunit);
			// 			FILE *f1;
			// 			f1=fopen(_T("StopSign.txt"),"w");
			// 			fprintf(f1,"%s\n","FALL");
			// 			fclose(f1);
		}
		else {
			//AfxMessageBox("You should put full information.");
			FirstChck=FALSE;
		}	
		break;

	}

	//open energy window
	FILE *f;
	f=fopen(_T("EnergyWnd.txt"),"r");	
	char* str1=new char[1000];
	fgets(str1,1000,f);
	fclose(f);
	CString Enwnd=str1;
	int m1=atoi(Enwnd);
	//Enwnd=Enwnd.Left(Enwnd.GetLength()-1);
	if (m1==0)
	{
		FirstChck=FALSE;
		AfxMessageBox("Please setting Camera Preset.");
	}
	delete str1;

	//	fclose(f);
	return FirstChck;
}

void CNewStopCon::KeepStatus()
{
// 	FILE *f;
// 	f=fopen("StopAllInfor.txt","w");
// 1	fprintf(f,"%d\n",m_box_det1.GetCheck()); //box check Det1 condition 
// 2	fprintf(f,"%d\n",m_box_det2.GetCheck()); //box check Det2 condition
// 3	fprintf(f,"%d\n",m_ctrlck1.GetCheck()); //time check
// 4	fprintf(f,"%d\n",m_ctrlck2.GetCheck()); //count check
// 5	fprintf(f,"%d\n",m_ctrlck3.GetCheck()); //time and counts check
// 	CString str;
// 	m_ctrl4.GetWindowText(str);
// 	6   fprintf(f,"%s\n",str); //window text of Time
// 	m_ctrl5.GetWindowText(str);
// 7	fprintf(f,"%s\n",str); //window text of Time unit
// 	m_ctrl6.GetWindowText(str);
// 8	fprintf(f,"%s\n",str); //window text of count
// 	m_ctrl7.GetWindowText(str);
// 9	fprintf(f,"%s\n",str); //window text of count unit
// 10	fprintf(f,"%d\n",m_box_view.GetCheck()); //time and counts check
// 	11  fprintf(f,"%d\n",m_view_det1.GetCheck()); //detector 1 view box check
// 12	fprintf(f,"%d\n",m_view_det2.GetCheck()); //detector 2 view box check
// 	fclose(f);
// 
// 	//default
// 	m_box_det1.SetCheck(1);
// 	m_ctrlck1.SetCheck(1);
// 	m_view_det1.SetCheck(1);

	//


	FILE *f;
	f=fopen(_T("StopAllInfor.txt"),"r");
	CString *str_temp=new CString [12];
	int cnt=0;
	char* str1=new char[1000];
	while(fgets(str1,1000,f))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);

	if (str_temp[0]=="1") m_box_det1.SetCheck(1);
	if (str_temp[1]=="1") m_box_det2.SetCheck(1);
	if (str_temp[2]=="1") m_ctrlck1.SetCheck(1);
	if (str_temp[3]=="1") m_ctrlck2.SetCheck(1);
	//if (str_temp[4]=="1") m_ctrlck3.SetCheck(1);
	if (str_temp[5]!="") m_ctrl4.SetWindowText(str_temp[5]);
	if (str_temp[6]!="") m_ctrl5.SetWindowText(str_temp[6]);
	if (str_temp[7]!="") m_ctrl6.SetWindowText(str_temp[7]);
	if (str_temp[8]="Kcounts") m_ctrl7.SetCurSel(0);
	else if(str_temp[8]="Mcounts") m_ctrl7.SetCurSel(1);
	if (str_temp[9]=="1") m_box_view.SetCheck(1);
	if (str_temp[10]=="1") m_view_det1.SetCheck(1);
	if (str_temp[11]=="1") m_view_det2.SetCheck(1);

	if (!m_box_det1.GetCheck()&&!m_box_det2.GetCheck())
	{
		m_ctrlck1.EnableWindow(FALSE);
		m_ctrlck2.EnableWindow(FALSE);
		//m_ctrlck3.EnableWindow(FALSE);
		m_ctrl4.EnableWindow(FALSE);
		m_ctrl5.EnableWindow(FALSE);
		m_ctrl6.EnableWindow(FALSE);
		m_ctrl7.EnableWindow(FALSE);
		//m_box_view.EnableWindow(FALSE);

	}

	if (m_box_det1.GetCheck()||m_box_det2.GetCheck())
	{
		m_ctrlck1.EnableWindow(TRUE);
		m_ctrlck2.EnableWindow(TRUE);
		//m_ctrlck3.EnableWindow(TRUE);
	}
	if (m_ctrlck1.GetCheck())
	{
		m_ctrl4.EnableWindow(TRUE);
		m_ctrl5.EnableWindow(TRUE);
	}

	if (m_ctrlck2.GetCheck())
	{
		m_ctrl6.EnableWindow(TRUE);
		m_ctrl7.EnableWindow(TRUE);
	}
// 	if (m_ctrlck3.GetCheck())
// 	{
// 		
// 		m_ctrl5.EnableWindow(TRUE);
// 		m_ctrl6.EnableWindow(TRUE);
// 		m_ctrl6.EnableWindow(TRUE);
// 		m_ctrl7.EnableWindow(TRUE);
// 		//m_box_view.EnableWindow(TRUE);
// 	}
// 


	delete []str_temp;

	//open "ViewDet1.txt" and keep in file 
	f=fopen(_T("ViewDet1.txt"),"r");
	int cnt1=0;
	cnt=0;
	while(fgets(str1,1000,f))
	{
		cnt1=cnt1+1;
	}
	fclose(f);
	
	if (cnt1>0)
	{
		str_temp=new CString [cnt1];
		f=fopen(_T("ViewDet1.txt"),"r");
		cnt=0;
		
		while(fgets(str1,1000,f))
		{
			str_temp[cnt]=str1;
			str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
			cnt=cnt+1;
		}
		fclose(f);

		//update 
		if (cnt>0)
		{
			int nRows=(cnt)/3;
			for (int i=0;i<nRows;i++)
			{
				CString tmp;
				tmp.Format("%d",i+1);
				m_list_det1.InsertItem(i,tmp);

				m_list_det1.SetItemText(i,1,str_temp[i*3+1]);
				m_list_det1.SetItemText(i,2,str_temp[i*3+2]);
			}

			
			delete []str_temp;
		

			//keep highlight selected row
			int cnt11=0;
			str_temp=new CString [3];
			
			f=fopen("SelectedRow.txt","r");
			
			while(fgets(str1,1000,f))
			{
				str_temp[cnt11]=str1;
				str_temp[cnt11]=str_temp[cnt11].Left(str_temp[cnt11].GetLength()-1);
				cnt11=cnt11+1;
			}

			
			if (cnt11>0)
			{
				LVITEM lvi;
				ZeroMemory(&lvi, sizeof(lvi));
				lvi.mask = LVIF_STATE;
				lvi.state = LVIS_SELECTED;
				lvi.stateMask = LVIS_SELECTED;

				m_list_det1.SetItemState(atoi(str_temp[0])-1, &lvi);

			}
			fclose(f);	
			delete []str_temp;


		}

 		CString tmp;
 		f=fopen(_T("NameViewDet1.txt"),"r");
 		
 		fgets(str1,1000,f);
 		tmp=str1;
 		tmp=tmp.Left(tmp.GetLength()-1);
 
 
 		m_name_view.SetWindowText(tmp);

		//delete []str_temp;		
	}


	f=fopen(_T("AcquisitionMode.txt"),"r");
	CString str2[3];
	for (int i=0;i<3;i++)
	{
		str2[i]="";
	}
	cnt=0;
	char* str2_char=new char[1000];
	while(fgets(str2_char,1000,f))
	{
		str2[cnt]=str2_char;
		str2[cnt]=str2[cnt].Left(str2[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f);



	m_Frame_time_box.SetWindowText(str2[2]);

	if (str2[0]=="0")
	{
		m_static_mode.SetCheck(0);
		m_Frame_time_box.EnableWindow(FALSE);
	}
	else 
	{
		m_static_mode.SetCheck(1);
		m_Frame_time_box.EnableWindow(FALSE);
	}


	if (str2[1]=="0")
	{
		m_dynamic_mode.SetCheck(0);
		m_Frame_time_box.EnableWindow(FALSE);
	}
	else
	{
		m_dynamic_mode.SetCheck(1);
		m_Frame_time_box.EnableWindow(TRUE);
	}







	delete [] str1;
	delete [] str2_char;

}
void CNewStopCon::OnBnStaticMode()
{
	if (m_static_mode.GetCheck())
	{
		m_static_mode.SetCheck(0);	

		FILE *f;
		f=fopen("AcquisitionMode.txt","w");
		fprintf(f,"%s\n","0");
		fprintf(f,"%s\n","0");
		fprintf(f,"%s\n","0");
		fclose(f);


	}
	else 
	{
		FILE *f;
		f=fopen("AcquisitionMode.txt","w");
		fprintf(f,"%s\n","1"); //static mode,1=enable,0=disable
		fprintf(f,"%s\n","0");//dynamic,1=enable,0=disable
		fprintf(f,"%s\n","0"); //frame times
		fclose(f);

		m_static_mode.SetCheck(1);
		m_dynamic_mode.SetCheck(0);
		m_Frame_time_box.EnableWindow(FALSE);
	}
}

void CNewStopCon::OnBnDynamicMode()
{
	if (m_dynamic_mode.GetCheck())
	{
		m_dynamic_mode.SetCheck(0);	
		m_Frame_time_box.EnableWindow(FALSE);
		
		FILE *f;
		f=fopen("AcquisitionMode.txt","w");
		fprintf(f,"%s\n","0");
		fprintf(f,"%s\n","0");
		fprintf(f,"%s\n","0");
		fclose(f);

	}
	else 
	{
		m_dynamic_mode.SetCheck(1);
		m_static_mode.SetCheck(0);
		m_Frame_time_box.EnableWindow(TRUE);

		CString timeframe="";
		m_Frame_time_box.GetWindowText(timeframe);
		if (timeframe!="")
		{
			FILE *f;
			f=fopen("AcquisitionMode.txt","w");
			fprintf(f,"%s\n","0");
			fprintf(f,"%s\n","1");
			fprintf(f,"%s\n",timeframe);
			fclose(f);
		}
		else
		{
			FILE *f;
			f=fopen("AcquisitionMode.txt","w");
			fprintf(f,"%s\n","0");
			fprintf(f,"%s\n","1");
			fprintf(f,"%s\n","0");
			fclose(f);
		}
	}
}
void CNewStopCon::OnTimeFrameChange()
{
	CString timeframe="";
	m_Frame_time_box.GetWindowText(timeframe);

	if (m_dynamic_mode.GetCheck())
	{
		if (timeframe!="")
		{
			FILE *f;
			f=fopen("AcquisitionMode.txt","w");
			fprintf(f,"%s\n","0");
			fprintf(f,"%s\n","1");
			fprintf(f,"%s\n",timeframe);
			fclose(f);
		}
		else
		{
			FILE *f;
			f=fopen("AcquisitionMode.txt","w");
			fprintf(f,"%s\n","0");
			fprintf(f,"%s\n","1");
			fprintf(f,"%s\n","0");
			fclose(f);
		}
	}
	

}