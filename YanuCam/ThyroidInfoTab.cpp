// ThyroidInfoTab.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidInfoTab.h"


// CThyroidInfoTab dialog

IMPLEMENT_DYNAMIC(CThyroidInfoTab, CWnd)

CThyroidInfoTab::CThyroidInfoTab()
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

	First=TRUE;



}

CThyroidInfoTab::~CThyroidInfoTab()
{
	DestroyWindow();
}

void CThyroidInfoTab::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);

}


BEGIN_MESSAGE_MAP(CThyroidInfoTab, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_CREATE()
	ON_WM_MOVE()
	ON_CBN_SELCHANGE(1006,OnSelchange)
END_MESSAGE_MAP()


// CThyroidInfoTab message handlers
void CThyroidInfoTab::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here



	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가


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



	text_infor.Format(_T("%s"),_T("Series"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.1)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Technologist"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.25)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Reading Physician"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.4)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Referring Physician"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.55)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Organ"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.7)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	/*
	//insert Radiopharmaceutical
	text_infor.Format(_T("%s"),_T("Radiopharmaceutical"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.5), (m_MainRect.Height()*0.05)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Isotope:"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.5+50), (m_MainRect.Height()*0.135)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Dose:"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.8), (m_MainRect.Height()*0.065)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Pharmacertical:"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.78), (m_MainRect.Height()*0.25)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	//interventional drug
 	text_infor.Format(_T("%s"),_T("Interventional Drug"));
 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.5), (m_MainRect.Height()*0.5)),&SolidBrush(Color(200,200,200))); 
 	text_infor.ReleaseBuffer();
 
 	text_infor.Format(_T("%s"),_T("Interventional Drug:"));
 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.55), (m_MainRect.Height()*0.6)),&SolidBrush(Color(200,200,200))); 
 	text_infor.ReleaseBuffer();

 
 	text_infor.Format(_T("%s"),_T("Injection Time(hh:mm:ss):"));
 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.55), (m_MainRect.Height()*0.72)),&SolidBrush(Color(200,200,200))); 
 	text_infor.ReleaseBuffer();
 
 	text_infor.Format(_T("%s"),_T("Dose(mg):"));
 	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.55), (m_MainRect.Height()*0.84)),&SolidBrush(Color(200,200,200))); 
 	text_infor.ReleaseBuffer();

	//insert double dot between hour box and 
	text_infor.Format(_T("%s"),_T(":"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.7+20), (m_MainRect.Height()*0.72)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T(":"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.7+20+10+20), (m_MainRect.Height()*0.72)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();



	//draw box for Radiopharmecetical and Ineterventional Drug
	Draw_box(_G,CRect(m_MainRect.Width()*0.5-10,m_MainRect.Height()*0.05-10,m_MainRect.Width()*0.9+20+10,m_MainRect.Height()*0.45));

	Draw_box(_G,CRect(m_MainRect.Width()*0.5-10,m_MainRect.Height()*0.45+10,m_MainRect.Width()*0.9+20+10,m_MainRect.Height()*0.84+30));
	
	*/
	//insert saving button
	//insert button
	_G->DrawImage(&Image(m_btn_update.Img_now),m_btn_update.rect.left,m_btn_update.rect.top,35,35);

	//http://dev.heartlightpharmacy.com/products/

	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}

void CThyroidInfoTab::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here


	if (m_ctrl1)
	{
		CPoint m_pt_start;
		m_pt_start.x=m_MainRect.Width()*0.22;
		m_pt_start.y=m_MainRect.Height()*0.1;

		m_ctrl1.MoveWindow(CRect(m_pt_start.x,m_pt_start.y,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+20));

		m_ctrl2.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15+20));
	
		m_ctrl3.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*2,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*2+20));
	
		m_ctrl4.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*3,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*3+20));

		m_ctrl5.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*4,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*4+20));
	
/*
		m_iso.MoveWindow(CRect(m_MainRect.Width()*0.5,m_MainRect.Height()*0.2,m_MainRect.Width()*0.5+m_MainRect.Width()*0.15,m_MainRect.Height()*0.2+100));
		
		m_iso_dose.MoveWindow(CRect(m_MainRect.Width()*0.7,m_MainRect.Height()*0.15,m_MainRect.Width()*0.7+m_MainRect.Width()*0.1,m_MainRect.Height()*0.15+20));

		m_iso_unit.MoveWindow(CRect(m_MainRect.Width()*0.7+m_MainRect.Width()*0.1+20,
									m_MainRect.Height()*0.15,
									m_MainRect.Width()*0.7+m_MainRect.Width()*0.1+20+m_MainRect.Width()*0.1,
									m_MainRect.Height()*0.15+100));
	
		m_pharm.MoveWindow(CRect(m_MainRect.Width()*0.7,
									m_MainRect.Height()*0.35,
									m_MainRect.Width()*0.7+m_MainRect.Width()*0.1+20+m_MainRect.Width()*0.1,
									m_MainRect.Height()*0.35+100));

		m_inter_drug.MoveWindow(CRect(m_MainRect.Width()*0.7,
									  m_MainRect.Height()*0.6,
									  m_MainRect.Width()*0.9+20,
									  m_MainRect.Height()*0.6+20));

		m_inject_hour.MoveWindow(CRect(m_MainRect.Width()*0.7,
									m_MainRect.Height()*0.72,
								      m_MainRect.Width()*0.7+20,
			                         m_MainRect.Height()*0.72+20));


		m_inject_min.MoveWindow(CRect(m_MainRect.Width()*0.7+20+10,
										m_MainRect.Height()*0.72,
										m_MainRect.Width()*0.7+20+10+20,
										m_MainRect.Height()*0.72+20));


		m_inject_sec.MoveWindow(CRect(m_MainRect.Width()*0.7+20+10+20+10,
										m_MainRect.Height()*0.72,
										m_MainRect.Width()*0.7+20+10+20+10+20,
										m_MainRect.Height()*0.72+20));

		m_inter_dose.MoveWindow(CRect(m_MainRect.Width()*0.7,
			m_MainRect.Height()*0.84,
			m_MainRect.Width()*0.7+20+10+20+10+20,
			m_MainRect.Height()*0.84+20));

			*/

	}


		m_btn_update.rect = CRect(m_MainRect.Width()*0.96,
								m_MainRect.Height()*0.5, 
								m_MainRect.Width()*0.96+Image(m_btn_update.Img_now).GetWidth(),
								m_MainRect.Height()*0.5+Image(m_btn_update.Img_now).GetHeight());


}
void CThyroidInfoTab::Draw_box(Graphics *G, CRect Rect)
{
	G->FillRectangle(&SolidBrush(Color(255*0.25,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}


void CThyroidInfoTab::OnMouseMove(UINT nFlags, CPoint point)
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


	CWnd::OnMouseMove(nFlags, point);
}

void CThyroidInfoTab::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_btn_update.rect.PtInRect(point)) 
	{
		CString m_seriesInfoTab="";
		CString m_techInfoTab="";
		CString m_readingInfoTab="";
		CString m_referInforTab="";
		CString m_organInfotab="";

		UpdateData(TRUE);
	
		m_ctrl1.GetWindowText(m_seriesInfoTab);
		m_ctrl2.GetWindowText(m_techInfoTab);
		m_ctrl3.GetWindowText(m_readingInfoTab);
		m_ctrl4.GetWindowText(m_referInforTab);
		m_ctrl5.GetWindowText(m_organInfotab);
	//m_ctrl1.GetDlgItemText(1001,m_seriesInfoTab);
		int length=m_referInforTab.GetLength();

		FILE *f;
		f=fopen(_T("SeriesInforTabStt.txt"),"w");
		fprintf(f,"%s\n",m_seriesInfoTab);
		fprintf(f,"%s\n",m_techInfoTab);
		fprintf(f,"%s\n",m_readingInfoTab);
		fprintf(f,"%s\n",m_referInforTab);
		fprintf(f,"%s\n",m_organInfotab);
		fclose(f);

		//Create file 
		FILE *f1;
		f1=fopen(_T("InforSign.txt"),"w");
		fprintf(f1,"%s\n","FALL");
		fclose(f1);
	/*
		//insert 
		CString m_iso_val="";
		CString m_isodose_val="";
		CString m_dose_unit_val="";
		CString m_pharm_val="";
		CString m_inter_drug_val="";
		CString m_inject_hour_val="";
		CString m_inject_min_val="";
		CString m_inject_sec_val="";
		CString m_inter_dose_val="";

		m_iso.GetWindowText(m_iso_val);
		m_iso_unit.GetWindowText(m_dose_unit_val);
		m_iso_dose.GetWindowText(m_isodose_val);
		m_pharm.GetWindowText(m_pharm_val);
		m_inter_drug.GetWindowText(m_inter_drug_val);
		m_inject_hour.GetWindowText(m_inject_hour_val);
		m_inject_min.GetWindowText(m_inject_min_val);
		m_inject_sec.GetWindowText(m_inject_sec_val);
		m_inter_dose.GetWindowText(m_inter_dose_val);


		f=fopen(_T("Radiopharm.txt"),"w");
		fprintf(f,"%s\n",m_iso_val);
		fprintf(f,"%s\n",m_isodose_val);
		fprintf(f,"%s\n",m_dose_unit_val);
		fprintf(f,"%s\n",m_pharm_val);
		fprintf(f,"%s\n",m_inter_drug_val);
		fprintf(f,"%s\n",m_inject_hour_val);
		fprintf(f,"%s\n",m_inject_min_val);
		fprintf(f,"%s\n",m_inject_sec_val);
		fprintf(f,"%s\n",m_inter_dose_val);
		fclose(f);		


		*/
		MessageBox("Saved Successfully","Notification",MB_OK);

	}


	CWnd::OnLButtonUp(nFlags, point);
}

int CThyroidInfoTab::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	
		m_ctrl1.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1001);
		m_ctrl2.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1002);
		m_ctrl3.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1003);
		m_ctrl4.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1004);
		m_ctrl5.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1005);

/*		m_iso.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST|CBN_SELCHANGE,CRect(0,0,0,0),this,1006);
		m_iso_unit.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1007); 
		m_iso_dose.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1008);	

		m_pharm.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1009); 

		m_inter_drug.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1010);
		m_inject_hour.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1011);
		m_inject_min.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1012);
		m_inject_sec.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1013);
		m_inter_dose.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1014);

				
		
		UpdateData(TRUE);
		m_iso.SetDroppedWidth(4);
		m_iso.AddString(_T("Tc-99m"));
		m_iso.AddString(_T("I-31"));
		m_iso.AddString(_T("In-111"));
		m_iso.AddString(_T("Other"));
		m_iso.SetCurSel(0);

		CString str;
		m_iso.GetWindowText(str);
		if (str=="I-31")
		{
			for (int i = m_pharm.GetCount()-1; i >= 0; i--)
			{
				m_pharm.DeleteString(i);
			}

			m_pharm.SetDroppedWidth(4);
			m_pharm.AddString(_T("Bexxar Therapy"));		
			m_pharm.AddString(_T("Therapy Capsules"));
			m_pharm.AddString(_T("Other"));
			m_pharm.SetCurSel(0);
		}

		else if (str=="Tc-99m")
		{
			for (int i = m_pharm.GetCount()-1; i >= 0; i--)
			{
				m_pharm.DeleteString(i);
			}

			m_pharm.SetDroppedWidth(20);			
			m_pharm.AddString(_T("Cardiolite"));
			m_pharm.AddString(_T("Sestamibi"));
			m_pharm.AddString(_T("Choletec"));
			m_pharm.AddString(_T("Mebrofenin"));
			m_pharm.AddString(_T("MAG-3"));
			m_pharm.AddString(_T("Hepatolite"));
			m_pharm.AddString(_T("MDP and HDP"));
			m_pharm.AddString(_T("MAA"));
			m_pharm.AddString(_T("Gluceptate"));	

			m_pharm.AddString(_T("Other"));
			m_pharm.SetCurSel(0);
		}

		else if (str=="In-111")
		{
			for (int i = m_pharm.GetCount()-1; i >= 0; i--)
			{
				m_pharm.DeleteString(i);
			}

			m_pharm.SetDroppedWidth(4);
			m_pharm.AddString(_T("Prostascint"));			
			m_pharm.AddString(_T("Octreoscan"));
			m_pharm.AddString(_T("Oxine"));
			m_pharm.AddString(_T("Other"));
			m_pharm.SetCurSel(0);
		}
	
		else if (str=="Other")
		{
			for (int i = m_pharm.GetCount()-1; i >= 0; i--)
			{
				m_pharm.DeleteString(i);
			}

			m_pharm.AddString(_T("Other"));
			m_pharm.SetCurSel(0);
		
		}



	

		m_iso_unit.SetDroppedWidth(2);
		m_iso_unit.AddString(_T("mCi"));
		m_iso_unit.AddString(_T("Ci"));
		m_iso_unit.AddString(_T("MBq"));
		m_iso_unit.SetCurSel(0);

	
		m_iso_dose.SetWindowText("0");
		m_inject_hour.SetWindowText("0");
		m_inject_min.SetWindowText("0");
		m_inject_sec.SetWindowText("0");
		m_inter_dose.SetWindowText("0");
		UpdateData(FALSE);

		*/

		KeepStt();
	
	// TODO:  Add your specialized creation code here

	return 0;
}

void CThyroidInfoTab::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;

	// TODO: Add your message handler code here
}

void CThyroidInfoTab::OnSelchange()
{
	CString str;
	m_iso.GetWindowText(str);
	if (str=="I-31")
	{
		for (int i = m_pharm.GetCount()-1; i >= 0; i--)
		{
			m_pharm.DeleteString(i);
		}

		m_pharm.SetDroppedWidth(4);
		m_pharm.AddString(_T("Bexxar Therapy"));		
		m_pharm.AddString(_T("Therapy Capsules"));
		m_pharm.AddString(_T("Other"));
		m_pharm.SetCurSel(0);
	}

	else if (str=="Tc-99m")
	{
		for (int i = m_pharm.GetCount()-1; i >= 0; i--)
		{
			m_pharm.DeleteString(i);
		}

		m_pharm.SetDroppedWidth(20);			
		m_pharm.AddString(_T("Cardiolite"));
		m_pharm.AddString(_T("Sestamibi"));
		m_pharm.AddString(_T("Choletec"));
		m_pharm.AddString(_T("Mebrofenin"));
		m_pharm.AddString(_T("MAG-3"));
		m_pharm.AddString(_T("Hepatolite"));
		m_pharm.AddString(_T("MDP and HDP"));
		m_pharm.AddString(_T("MAA"));
		m_pharm.AddString(_T("Gluceptate"));	

		m_pharm.AddString(_T("Other"));
		m_pharm.SetCurSel(0);
	}

	else if (str=="In-111")
	{
		for (int i = m_pharm.GetCount()-1; i >= 0; i--)
		{
			m_pharm.DeleteString(i);
		}

		m_pharm.SetDroppedWidth(4);
		m_pharm.AddString(_T("Prostascint"));			
		m_pharm.AddString(_T("Octreoscan"));
		m_pharm.AddString(_T("Oxine"));
		m_pharm.AddString(_T("Other"));
		m_pharm.SetCurSel(0);
	}

	else if (str=="Other")
	{
		for (int i = m_pharm.GetCount()-1; i >= 0; i--)
		{
			m_pharm.DeleteString(i);
		}

		m_pharm.AddString(_T("Other"));
		m_pharm.SetCurSel(0);

	}

}

void CThyroidInfoTab::KeepStt()
{
	//read file and show file
	//first:read file and show when starting
	FILE *f1;
	f1=fopen(_T("SeriesInforTabStt.txt"),"r");

	CString *str_temp=new CString [5];
	int cnt=0;
	char* str1=new char[1000];
	while(fgets(str1,1000,f1))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f1);		

	//adding when initially
	m_ctrl1.SetWindowText(str_temp[0]);
	m_ctrl2.SetWindowText(str_temp[1]);
	m_ctrl3.SetWindowText(str_temp[2]);
	m_ctrl4.SetWindowText(str_temp[3]);
	m_ctrl5.SetWindowText(str_temp[4]);
	
	delete []str1;
	delete []str_temp;
	/*
	//2nd: Read file Radiopharm.txt
	f1=fopen(_T("Radiopharm.txt"),"r");
	str_temp=new CString [9];

	str1=new char[1000];
	cnt=0;
	while(fgets(str1,1000,f1))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f1);	
	
	if (cnt>0)
	{
		//isotope
		for(int i=0;i<m_iso.GetCount();i++)
		{
			CString str;
			m_iso.GetLBText(i,str);
			if (StrCmp(str,str_temp[0])==0)		
				m_iso.SetCurSel(i);
		}
		m_iso_dose.SetWindowText(str_temp[1]);

		for (int i=0;i<m_iso_unit.GetCount();i++)
		{
			CString str;
			m_iso_unit.GetLBText(i,str);
			if (StrCmp(str,str_temp[2])==0)		
				m_iso_unit.SetCurSel(i);
		}

		OnSelchange();
		//pharmarcetical
		for (int i=0;i<m_pharm.GetCount();i++)
		{
			CString str;
			m_pharm.GetLBText(i,str);
			if (StrCmp(str,str_temp[3])==0)		
				m_pharm.SetCurSel(i);
		}

		
		//interventional drug
		m_inter_drug.SetWindowText(str_temp[4]);
		m_inject_hour.SetWindowText(str_temp[5]);
		m_inject_min.SetWindowText(str_temp[6]);
		m_inject_sec.SetWindowText(str_temp[7]);
		m_inter_dose.SetWindowText(str_temp[8]);

	}
	
	delete []str1;
	delete []str_temp;

	*/

}
