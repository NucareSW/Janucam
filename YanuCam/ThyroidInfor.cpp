// ThyroidInfor.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
// CThyroidInfor dialog

IMPLEMENT_DYNAMIC(CThyroidInfor, CWnd)

CThyroidInfor::CThyroidInfor()
{
	m_img_bg = GetPngResource(IDB_BG_STUDY);
	
	m_img_infor_bg1 = GetPngResource(IDB_BG_INFOR_BOX);
	m_img_infor_bg2 = GetPngResource(IDB_BG_INFOR_BOX2);
	m_img_infor_bg3 = GetPngResource(IDB_BG_INFOR_BOX3);

	m_img_person = GetPngResource(IDB_ICON_PERSON);
	m_img_film = GetPngResource(IDB_ICN_FILM);
	m_img_folder = GetPngResource(IDB_ICN_FOLDER);
	m_img_top_line = GetPngResource(IDB_STUDY_TOP_LINE);


	m_btn_edit.IsMouse_on= false;
	m_btn_edit.IsMouse_Clicked= false;
	m_btn_edit.Img_bg = GetPngResource(IDB_BTN_EDIT);
	m_btn_edit.Img_Mouse_On = GetPngResource(IDB_BTN_EDIT_ON);
	m_btn_edit.Img_now = m_btn_edit.Img_bg;
	//m_btn_edit.rect = CRect(20, 10 , Image(m_btn_edit.Img_now).GetWidth()+20, Image(m_btn_edit.Img_now).GetHeight()+10);


 	m_btn_save.IsMouse_on= false;
 	m_btn_save.IsMouse_Clicked= false;
 	m_btn_save.Img_bg = GetPngResource(IDB_BTN_SAVE);
 	m_btn_save.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_ON);
 	m_btn_save.Img_now = m_btn_save.Img_bg;


	m_btn_db.IsMouse_on= false;
	m_btn_db.IsMouse_Clicked= false;
	m_btn_db.Img_bg = GetPngResource(IDB_BTN_SAVE);
	m_btn_db.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_ON);
	m_btn_db.Img_now = m_btn_db.Img_bg;



	m_btn_img.IsMouse_on= false;
	m_btn_img.IsMouse_Clicked= false;
	m_btn_img.Img_bg = GetPngResource(IDB_BTN_SAVE);
	m_btn_img.Img_Mouse_On = GetPngResource(IDB_BTN_SAVE_ON);
	m_btn_img.Img_now = m_btn_img.Img_bg;


}

CThyroidInfor::~CThyroidInfor()
{
}

void CThyroidInfor::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CThyroidInfor, CWnd)
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


// CThyroidInfor message handlers

BOOL CThyroidInfor::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	//CDialog::OnEraseBkgnd(pDC);

	//GetClientRect(&rect);
	//SBitDraw(pDC,IDB_BG_INFOR_RIGHT,rect);

	return TRUE;
}
BOOL CThyroidInfor::SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient)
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

	delete m_bitmap;

	return TRUE;
}
 void CThyroidInfor::OnSize(UINT nType, int cx, int cy)
 {
 	CWnd::OnSize(nType, cx, cy);
 	
	CRect rect;
	GetClientRect(&m_MainRect);

	//m_btn_edit.rect = CRect(m_MainRect.Width()*0.13+700,m_MainRect.Height()*0.2+30 , (m_MainRect.Width()*0.13+700)+Image(m_btn_edit.Img_now).GetWidth(), (m_MainRect.Height()*0.2+30)+Image(m_btn_edit.Img_now).GetHeight());
	m_btn_save.rect = CRect(m_MainRect.Width()*0.13+700,m_MainRect.Height()*0.2+55 , (m_MainRect.Width()*0.13+700)+Image(m_btn_edit.Img_now).GetWidth(), (m_MainRect.Height()*0.2+55)+Image(m_btn_edit.Img_now).GetHeight());

	m_btn_db.rect = CRect(m_MainRect.Width()*0.13+700,m_MainRect.Height()*0.5+5, (m_MainRect.Width()*0.13+700)+Image(m_btn_edit.Img_now).GetWidth(), (m_MainRect.Height()*0.5+5)+Image(m_btn_edit.Img_now).GetHeight());

	m_btn_img.rect = CRect(m_MainRect.Width()*0.13+700,m_MainRect.Height()*0.7+5, (m_MainRect.Width()*0.13+700)+Image(m_btn_edit.Img_now).GetWidth(), (m_MainRect.Height()*0.7+5)+Image(m_btn_edit.Img_now).GetHeight());


 	//rect.DeflateRect(50,50,50,50);
	RedrawWindow();
	// TODO: Add your message handler code here
 }

 void CThyroidInfor::OnPaint()
 {
	USES_CONVERSION;

	 CBufferDC dc(this); // device context for painting
	
	 Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	 Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	 _G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	 _G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱
	 //SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);

	 CRect rect;
	 GetParent()->GetClientRect(&rect);
	 GetWindowRect(&rect);
	 rect.top = rect.top - 30;
//	 CWnd super= GetParent();

	 SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	 //-------------------------------------------------------------------------------------
	 //_G->DrawImage(&Image(m_img_bg),-1,-1,m_MainRect.Width()+1,m_MainRect.Height()+1);
	 _G->DrawImage(&Image(m_img_top_line),-100,23,m_MainRect.Width()+100,Image(m_img_top_line).GetHeight());
	 
	 _G->DrawImage(&Image(m_img_infor_bg1),(int)m_MainRect.Width()*0.13,(int)m_MainRect.Height()*0.2,(int)Image(m_img_infor_bg1).GetWidth(),(int)Image(m_img_infor_bg1).GetHeight());
	 _G->DrawImage(&Image(m_img_person),(int)(m_MainRect.Width()*0.13)+20,(int)(m_MainRect.Height()*0.2)-30,(int)Image(m_img_person).GetWidth(),(int)Image(m_img_person).GetHeight());

	 _G->DrawImage(&Image(m_img_infor_bg2),(int)m_MainRect.Width()*0.13,(int)m_MainRect.Height()*0.5,(int)Image(m_img_infor_bg2).GetWidth(),(int)Image(m_img_infor_bg2).GetHeight());
	 _G->DrawImage(&Image(m_img_folder),(int)(m_MainRect.Width()*0.13)+20,(int)(m_MainRect.Height()*0.5)-30,(int)Image(m_img_folder).GetWidth(),(int)Image(m_img_folder).GetHeight());

	 _G->DrawImage(&Image(m_img_infor_bg3),(int)m_MainRect.Width()*0.13,(int)m_MainRect.Height()*0.7,(int)Image(m_img_infor_bg2).GetWidth(),(int)Image(m_img_infor_bg2).GetHeight());
	 _G->DrawImage(&Image(m_img_film),(int)(m_MainRect.Width()*0.13)+20,(int)(m_MainRect.Height()*0.7)-30,(int)Image(m_img_film).GetWidth(),(int)Image(m_img_film).GetHeight());


	 FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	 Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	 Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	 Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	 CString text_infor;

	 Gdiplus::Font smallTitle1(&fontFamily,10,FontStyleBold,UnitPixel);


	 text_infor.Format(_T("%s"),_T("Patient Information"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.13)+45, (m_MainRect.Height()*0.2)-25),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Database"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.13)+53, (m_MainRect.Height()*0.5)-25),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Image"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.13)+53, (m_MainRect.Height()*0.7)-25),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Information"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.right-100, m_MainRect.top+10),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 

	 //draw text
	 text_infor.Format(_T("%s"),_T("Patient Name"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40, (m_MainRect.Height()*0.2)+15),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Study Name"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420, (m_MainRect.Height()*0.2)+15),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Patient ID"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40, (m_MainRect.Height()*0.2)+65),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Study Date"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420, (m_MainRect.Height()*0.2)+65),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Date of Birth"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40, (m_MainRect.Height()*0.2)+105),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),_T("Series"));
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420, (m_MainRect.Height()*0.2)+105),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();



	 text_infor.Format(_T("%s"),m_name);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40+100, (m_MainRect.Height()*0.2)+15),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),m_studyname);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420+100, (m_MainRect.Height()*0.2)+15),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),m_id);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40+100, (m_MainRect.Height()*0.2)+65),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),m_studydate);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420+100, (m_MainRect.Height()*0.2)+65),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),m_dob);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+40+100, (m_MainRect.Height()*0.2)+105),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),m_series);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&font,PointF((m_MainRect.Width()*0.13)+420+100, (m_MainRect.Height()*0.2)+105),&SolidBrush(Color(230,230,230))); text_infor.ReleaseBuffer();

	
	 text_infor.Format(_T("%s"),DirDB);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF((m_MainRect.Width()*0.13)+40, (m_MainRect.Height()*0.5)+20),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	 text_infor.Format(_T("%s"),Diredit);
	 _G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF((m_MainRect.Width()*0.13)+40, (m_MainRect.Height()*0.7)+20),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	 //_G->DrawImage(&Image(m_btn_edit.Img_now),m_btn_edit.rect.left,m_btn_edit.rect.top,35,35);

	 _G->DrawImage(&Image(m_btn_save.Img_now),m_btn_save.rect.left,m_btn_save.rect.top,35,35);

	  _G->DrawImage(&Image(m_btn_db.Img_now),m_btn_db.rect.left,m_btn_db.rect.top,35,35);

	  _G->DrawImage(&Image(m_btn_img.Img_now),m_btn_img.rect.left,m_btn_img.rect.top,35,35);



	 //-------------------------------------------------------------------------------------
	 Graphics G(dc.GetSafeHdc()); //진짜 Draw
	 G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	 //insert button	
	 

	 delete _G;
 }

 BOOL CThyroidInfor::OnInitDialog()
 {
	// CWnd::OnInitDialog();

	 // TODO:  Add extra initialization here
	UpdateData(TRUE);

	FILE *f;
	f=fopen(_T("PatientInfor.txt"),"r");
	
	CString *str;
	str=new CString[10]; 

	char* str1=new char[1000];
	int count=0;

	while(fgets(str1,1000,f))
	{
		str[count]=str1;
		count=count+1;
	}

	fclose(f);
	delete []str1;

	m_id=str[0];
	m_name=str[1];
	m_studyname=str[2];
	m_series=str[4];
	m_studydate=str[3];
	m_dob=str[5];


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

	DirDB=dir2;

 	CString dir1;

 	f=fopen("ImageDir.txt","r");
 	char buf1;
 	while(!feof(f))
 	{
 
 		fscanf(f,"%c",&buf1);
 		if(feof(f))break;
 		dir1=dir1+buf1;
 
 	} 
 	fclose(f);


	Diredit=dir1.Left(dir1.GetLength()-1);
	 

	 return TRUE;  // return TRUE unless you set the focus to a control
	 // EXCEPTION: OCX Property Pages should return FALSE
 }

 void CThyroidInfor::OnMouseMove(UINT nFlags, CPoint point)
 {
	 // TODO: Add your message handler code here and/or call default
// 	 if(m_btn_edit.rect.PtInRect(point)) 
// 	 {
// 		 if(m_btn_edit.IsMouse_on == false)
// 		 {
// 			 m_btn_edit.Img_now = m_btn_edit.Img_Mouse_On;
// 			 m_btn_edit.IsMouse_on = true;
// 			 RedrawWindow(m_btn_edit.rect);
// 		 }
// 	 }
// 	 else if(m_btn_edit.IsMouse_on == true)
// 	 {
// 		 m_btn_edit.Img_now = m_btn_edit.Img_bg;
// 		 m_btn_edit.IsMouse_on = false;
// 		 RedrawWindow(m_btn_edit.rect);
// 	 }

	 //button save database
	 if(m_btn_save.rect.PtInRect(point)) 
	 {
		 if(m_btn_save.IsMouse_on == false)
		 {
			 m_btn_save.Img_now = m_btn_save.Img_Mouse_On;
			 m_btn_save.IsMouse_on = true;
			 RedrawWindow(m_btn_save.rect);
		 }
	 }
	 else if(m_btn_save.IsMouse_on == true)
	 {
		 m_btn_save.Img_now = m_btn_save.Img_bg;
		 m_btn_save.IsMouse_on = false;
		 RedrawWindow(m_btn_save.rect);
	 }

	 //button database save
	 if(m_btn_db.rect.PtInRect(point)) 
	 {
		 if(m_btn_db.IsMouse_on == false)
		 {
			 m_btn_db.Img_now = m_btn_db.Img_Mouse_On;
			 m_btn_db.IsMouse_on = true;
			 RedrawWindow(m_btn_db.rect);
		 }
	 }
	 else if(m_btn_db.IsMouse_on == true)
	 {
		 m_btn_db.Img_now = m_btn_db.Img_bg;
		 m_btn_db.IsMouse_on = false;
		 RedrawWindow(m_btn_db.rect);
	 }


	 //button database save
	 if(m_btn_img.rect.PtInRect(point)) 
	 {
		 if(m_btn_img.IsMouse_on == false)
		 {
			 m_btn_img.Img_now = m_btn_img.Img_Mouse_On;
			 m_btn_img.IsMouse_on = true;
			 RedrawWindow(m_btn_img.rect);
		 }
	 }
	 else if(m_btn_img.IsMouse_on == true)
	 {
		 m_btn_img.Img_now = m_btn_img.Img_bg;
		 m_btn_img.IsMouse_on = false;
		 RedrawWindow(m_btn_img.rect);
	 }



	 CWnd::OnMouseMove(nFlags, point);
 }

 void CThyroidInfor::OnLButtonUp(UINT nFlags, CPoint point)
 {
	 // TODO: Add your message handler code here and/or call default

// 	 if(m_btn_edit.rect.PtInRect(point)) 
// 	 {
// 		 CEditPatient dlg;
// 		 dlg.DoModal();
// 
// 		 m_name=dlg.m_name;
// 		 m_id=dlg.m_id;
// 
// 		char *intStr = new char [100];
// 		itoa(dlg.m_series,intStr,10);
// 		m_series=CString(intStr);
// 		delete intStr;		 	
// 		m_studyname=dlg.m_studyname;
// 		m_studydate=dlg.m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);
// 		m_dob=dlg.m_dob.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);
// 		

// 		UpdateData(FALSE);
// 	
// 
// 	 }

	 if(m_btn_save.rect.PtInRect(point)) 
	 {
		AfxMessageBox(_T("Patient Information is saved database."));

	 }
	 
	 if(m_btn_db.rect.PtInRect(point)) 
	 {
		 CString b;
		 ITEMIDLIST *pidiBros;
		 char pszPathname[260];
		 BROWSEINFO Brinfo;
		 Brinfo.hwndOwner=GetSafeHwnd();
		 Brinfo.pidlRoot=NULL;
		 memset(&Brinfo,0,sizeof(Brinfo));
		 pidiBros= ::SHBrowseForFolder(&Brinfo);

		 if(pidiBros!=NULL)
		 {
			 SHGetPathFromIDList(pidiBros,pszPathname);
			 UpdateData(FALSE);
		 }else{
			 return;
		 }

		 DirDB=pszPathname;
		 RedrawWindow();
		 UpdateData(FALSE);

	 }

	 if(m_btn_img.rect.PtInRect(point)) 
	 {
		 CString b;
		 ITEMIDLIST *pidiBros;
		 char pszPathname[260];
		 BROWSEINFO Brinfo;
		 Brinfo.hwndOwner=GetSafeHwnd();
		 Brinfo.pidlRoot=NULL;
		 memset(&Brinfo,0,sizeof(Brinfo));
		 pidiBros= ::SHBrowseForFolder(&Brinfo);

		 if(pidiBros!=NULL)
		 {
			 SHGetPathFromIDList(pidiBros,pszPathname);
			 UpdateData(FALSE);
		 }else{
			 return;
		 }

		 Diredit=pszPathname;
		 RedrawWindow();
		 UpdateData(FALSE);
		 
		 //write directory into file which used for saving as well as reading image in acqusition and analysis
		FILE *f;

		f=fopen("ImageDir.txt","wb");
		fprintf(f,"%s\n",Diredit);	
		fclose(f);



	 }



	 CWnd::OnLButtonUp(nFlags, point);
 }
