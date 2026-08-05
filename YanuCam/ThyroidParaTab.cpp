// ThyroidParaTab.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ThyroidParaTab.h"


// CThyroidParaTab dialog

IMPLEMENT_DYNAMIC(CThyroidParaTab, CWnd)

CThyroidParaTab::CThyroidParaTab()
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

	m_check1=FALSE;
	m_check2=FALSE;

	RevMethod=2;


}

CThyroidParaTab::~CThyroidParaTab()
{
}

void CThyroidParaTab::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
	
}


BEGIN_MESSAGE_MAP(CThyroidParaTab,CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_CREATE()
	ON_WM_MOVE()
	//ON_BN_CLICKED(1006, &CThyroidParaTab::OnCheckUniform)
	ON_BN_CLICKED(1007, &CThyroidParaTab::ONBTN_USBCK)
	ON_BN_CLICKED(1008, &CThyroidParaTab::ONBTN_ETHERNETCK)
END_MESSAGE_MAP()


// CThyroidParaTab message handlers
void CThyroidParaTab::OnPaint()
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

	//_G->DrawImage(&Image(m_img_cam_pre),m_MainRect.Width()*0.1-10,(m_MainRect.Height()*0.1),m_MainRect.Width()*0.1+500,(m_MainRect.Height()*0.1)+400);

	//draw text in here
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleRegular,UnitPixel);
	CString text_infor;



	text_infor.Format(_T("%s"),_T("Matrix Size"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.1)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Zoom"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.25)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Camera Preset"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.4)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Detector"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.55)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Orientation"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.7)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("degree"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.45+20, (m_MainRect.Height()*0.7)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("Received Method"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.Width()*0.6, (m_MainRect.Height()*0.1)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();


	text_infor.Format(_T("%s"),_T("USB Method"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.6+35, (m_MainRect.Height()*0.2)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Enthernet Method"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.6+35, (m_MainRect.Height()*0.2)+35),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("IP Address"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.6+35, (m_MainRect.Height()*0.3)+50),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Port"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.6+35, (m_MainRect.Height()*0.3)+50+35),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();





	//insert calibration
	//text_infor.Format(_T("%s"),_T("Calibrations"));
	//_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.Width()*0.05, (m_MainRect.Height()*0.725)),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();

	//text_infor.Format(_T("%s"),_T("Apply Uniform Correction"));
//	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF(m_MainRect.Width()*0.05+25, m_MainRect.Height()*0.86),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();
	
	//draw box for calibration
//	Draw_box(_G,CRect(m_MainRect.Width()*0.05-10,m_MainRect.Height()*0.725-10,m_MainRect.Width()*0.45+10,m_MainRect.Height()*0.95));
	

	//insert saving button
	//insert button
	_G->DrawImage(&Image(m_btn_update.Img_now),m_btn_update.rect.left,m_btn_update.rect.top,35,35);

	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}

void CThyroidParaTab::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here


	if (m_ctrl1)
	{
		CPoint m_pt_start;
		m_pt_start.x=m_MainRect.Width()*0.22;
		m_pt_start.y=m_MainRect.Height()*0.1;

		m_ctrl1.MoveWindow(CRect(m_pt_start.x,m_pt_start.y,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+100));

		m_ctrl2.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.14+100));

		m_ctrl3.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*2,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*2+100));

		m_ctrl4.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*3,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*3+100));

		m_ctrl5.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+m_MainRect.Height()*0.15*4,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+m_MainRect.Height()*0.15*4+100));

		//m_uni_ck.MoveWindow(CRect(m_MainRect.Width()*0.05,m_MainRect.Height()*0.86,m_MainRect.Width()*0.05+15,m_MainRect.Height()*0.86+15));

		m_pt_start.x=m_MainRect.Width()*0.6;
		m_pt_start.y=m_MainRect.Height()*0.2;

		usb_method.MoveWindow(CRect(m_pt_start.x,m_pt_start.y,m_pt_start.x+15,m_pt_start.y+15));
		enthernet_method.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+35,m_pt_start.x+15,m_pt_start.y+35+15));

		m_pt_start.x=m_MainRect.Width()*0.7;
		m_pt_start.y=m_MainRect.Height()*0.3;
		m_ipaddress.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+50,m_pt_start.x+180,m_pt_start.y+50+30));

		m_port.MoveWindow(CRect(m_pt_start.x,m_pt_start.y+50+35,m_pt_start.x+45,m_pt_start.y+50+35+25));
// 		m_ip.setsiz
// 			MoveWindow(CRect(m_pt_start.x,m_pt_start.y+35,m_pt_start.x+300,m_pt_start.y+35+50));

	}


	m_btn_update.rect = CRect(m_MainRect.Width()*0.96,
								m_MainRect.Height()*0.5, 
								m_MainRect.Width()*0.96+Image(m_btn_update.Img_now).GetWidth(), 
								m_MainRect.Height()*0.5+Image(m_btn_update.Img_now).GetHeight());

}

void CThyroidParaTab::Draw_box(Graphics *G, CRect Rect)
{
	G->FillRectangle(&SolidBrush(Color(255*0.25,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}

void CThyroidParaTab::OnMouseMove(UINT nFlags, CPoint point)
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

void CThyroidParaTab::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if(m_btn_update.rect.PtInRect(point)) 
	{
		CString m_matrixsize;
		CString m_zoom;
		CString m_cameraPreset;
		CString m_detector;
		CString m_orien;

		UpdateData(TRUE);
		m_ctrl1.GetWindowText(m_matrixsize);
		m_ctrl2.GetWindowText(m_zoom);
		m_ctrl3.GetWindowText(m_cameraPreset);
		m_ctrl4.GetWindowText(m_detector);
		m_ctrl5.GetWindowText(m_orien);

		if (m_matrixsize==""||m_zoom==""||m_cameraPreset==""||m_detector==""||m_orien=="")
		{
			AfxMessageBox("You must set full parameters");
		}
		else
		{
			FILE *f;
			f=fopen("CamParaStt.txt","w");
			fprintf(f,"%s\n",m_matrixsize);
			fprintf(f,"%s\n",m_zoom);
			fprintf(f,"%s\n",m_cameraPreset);
			fprintf(f,"%s\n",m_detector);
			fprintf(f,"%s\n",m_orien);


			fclose(f);

			FILE *f1;
			f1=fopen(_T("ParaSign.txt"),"w");
			fprintf(f1,"%s\n","FALL");
			fclose(f1);

			MessageBox("Saved Successfully","Notification",MB_OK);

		}


		FILE *f;
		f=fopen("ReceivedMethod.txt","w");

		if (usb_method.GetCheck())
		{
			m_check1=TRUE;
		}
		else if(enthernet_method.GetCheck())
		{
			m_check2=TRUE;
		}
		


		if (m_check1==TRUE)
		{
			fprintf(f,"%d\n",1);
		}
		if (m_check2==TRUE)
		{
			fprintf(f,"%d\n",2);
		}

		fclose(f);



		UpdateData(TRUE);

 		BYTE a1,a2,a3,a4;
 		m_ipaddress.GetAddress(a1,a2,a3,a4);	
		

		int m1=a1;
		int m2=a2;
		int m3=a3;
		int m4=a4;

		CString str1;
		CString str2; 
		CString str3; 
		CString str4; 
		str1.Format("%d", a1);
		str2.Format("%d", a2);
		str3.Format("%d", a3);
		str4.Format("%d", a4);

		CString str_ip=str1+"."+str2+"."+str3+"."+str4;

		//int m2=str_ip.GetLength();

		
		f=fopen("ipadress.txt","w");
		fprintf(f,"%s\n",str_ip);
		fclose(f);


		

		m_port.GetWindowText(str_ip);
		
		f=fopen("ip_port.txt","w");
		fprintf(f,"%s\n",str_ip);
		fclose(f);



// 		int m=-10;

// 
// 		FILE *f;
// 		f=fopen("UniformFlg.txt","w");
// 		BOOL mck=m_uni_ck.GetCheck();
// 		if (mck==TRUE)
// 		{
// 			fprintf(f,"%s\n","TRUE");
// 		}
// 		else if (mck==FALSE)
// 		{
// 			fprintf(f,"%s\n","FALSE");
// 		}
// 		fclose(f);
		

	}



	CWnd::OnLButtonUp(nFlags, point);
}



int CThyroidParaTab::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_ctrl1.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1001);
	m_ctrl2.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1002);
	m_ctrl3.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1003);
	m_ctrl4.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1004);
	m_ctrl5.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1005);
	//m_uni_ck.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1006);


	usb_method.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1007);
	enthernet_method.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1008);

	//m_ip.Create(WS_VISIBLE | WS_CHILD | WS_BORDER | WS_TABSTOP,CRect(0,0,0,0),this,1009);
	m_ipaddress.Create(WS_CHILD | WS_VISIBLE | WS_BORDER,CRect(470,40,650,65), this, 1009);

	m_port.Create(WS_CHILD|WS_VISIBLE,CRect(0,0,0,0),this,1010);
	

	//read

	ReadIPandPort();	
// 	DWORD address = (DWORD) IP_adress.GetBuffer(IP_adress.GetLength());

 	m_ipaddress.SetWindowText(IP_adress);
 	m_port.SetWindowText(IP_Port);

	if (RevMethod==1)
	{
		enthernet_method.SetCheck(0);
		usb_method.SetCheck(1);
	}
	if (RevMethod==2)
	{
		enthernet_method.SetCheck(1);
		usb_method.SetCheck(0);
	}



	
	



	UpdateData(TRUE);

	SetDropDownHeight(&m_ctrl1,10);
	m_ctrl1.SetDroppedWidth(10);
	int m=m_ctrl1.GetDroppedWidth();
	//m_ctrl1.AddString(_T("64x64"));
	//m_ctrl1.AddString(_T("128x128"));
	m_ctrl1.AddString(_T("260x160"));

	if (m_StringCamPara[0])
	{
			m_ctrl1.SetWindowText(m_StringCamPara[0]);
	}
	else m_ctrl1.SetCurSel(0);


	m_ctrl2.SetDroppedWidth(10);
	m_ctrl2.AddString(_T("1.00"));
	//m_ctrl2.AddString(_T("2.00"));

	if (m_StringCamPara[1])
	{
		m_ctrl2.SetWindowText(m_StringCamPara[1]);
	}

	else m_ctrl2.SetCurSel(0);


	m_ctrl4.SetDroppedWidth(10);
	m_ctrl4.AddString(_T("Detector 1"));
	m_ctrl4.AddString(_T("Detector 2"));
	m_ctrl4.AddString(_T("Both Detectors"));
	m_ctrl4.SetCurSel(0);

	if (m_StringCamPara[3])
	{
		m_ctrl4.SetWindowText(m_StringCamPara[3]);
	}

	else m_ctrl4.SetCurSel(0);



	m_ctrl5.SetDroppedWidth(10);
	m_ctrl5.AddString(_T("-90"));
	m_ctrl5.AddString(_T("0"));
	m_ctrl5.AddString(_T("90"));
	m_ctrl5.AddString(_T("180"));
	m_ctrl5.SetCurSel(1);

	if (m_StringCamPara[4])
	{
		m_ctrl5.SetWindowText(m_StringCamPara[4]);
	}

	else m_ctrl5.SetCurSel(1);


	//about camera preset
	CamPreFrmDB();
	KeepStt();

	

	UpdateData(FALSE);


	
	return 0;
}
void CThyroidParaTab::CamPreFrmDB()
{


	m_ctrl3.ResetContent();
	//open database
	OpenDB();

	/**end*********************************************************************/

	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));

	try
	{
		rs.Open(CRecordset::dynaset,"SELECT * FROM Isotope1");
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
	}

	while (rs.IsEOF()==FALSE)
	{
		CString pre_temp;
		rs.GetFieldValue("prename1",pre_temp);
		m_ctrl3.AddString(pre_temp);

		rs.MoveNext(); 


	}
	rs.Close();
	db.Close();

	

	if (m_StringCamPara[2])
	{
		m_ctrl3.SetWindowText(m_StringCamPara[2]);
	}

	else m_ctrl3.SetCurSel(0);


}

void CThyroidParaTab::OnMove(int x, int y)
{

	CWnd::OnMove(x, y);

	tempRect.left = x;
	tempRect.top = y;

		// TODO: Add your message handler code here
	
}
void CThyroidParaTab::SetDropDownHeight(CComboBox* pMyComboBox, int itemsToShow)
{
	//Get rectangles
	CRect rctComboBox, rctDropDown;
	//Combo rect
	pMyComboBox->GetClientRect(&rctComboBox); 
	//DropDownList rect
	pMyComboBox->GetDroppedControlRect(&rctDropDown); 

	//Get Item height
	int itemHeight = pMyComboBox->GetItemHeight(-1); 
	//Converts coordinates
	pMyComboBox->GetParent()->ScreenToClient(&rctDropDown); 
	//Set height
	rctDropDown.bottom = rctDropDown.top + rctComboBox.Height() + itemHeight*itemsToShow; 
	//apply changes
	pMyComboBox->MoveWindow(&rctDropDown); 
}

HBRUSH CThyroidParaTab::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==1006)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}

	return hbr;
}
void CThyroidParaTab::OnCheckUniform()
{
// 	BOOL mck=m_uni_ck.GetCheck();
// 	if (mck==TRUE)
// 	{
// 		m_uni_ck.SetCheck(0);
// 	}
// 	else if (mck==FALSE)
// 	{
// 		m_uni_ck.SetCheck(1);
// 	}

}
void CThyroidParaTab::KeepStt()
{
	FILE *f1;
	f1=fopen(_T("CamParaStt.txt"),"r");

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


	//matrix size
	for(int i=0;i<m_ctrl1.GetCount();i++)
	{
		CString str;
		m_ctrl1.GetLBText(i,str);
		if (StrCmp(str,str_temp[0])==0)		
			m_ctrl1.SetCurSel(i);
	}

	for(int i=0;i<m_ctrl2.GetCount();i++)
	{
		CString str;
		m_ctrl2.GetLBText(i,str);
		if (StrCmp(str,str_temp[1])==0)		
			m_ctrl2.SetCurSel(i);
	}

	for(int i=0;i<m_ctrl3.GetCount();i++)
	{
		CString str;
		m_ctrl3.GetLBText(i,str);
		if (StrCmp(str,str_temp[2])==0)		
			m_ctrl3.SetCurSel(i);
	}


	for(int i=0;i<m_ctrl4.GetCount();i++)
	{
		CString str;
		m_ctrl4.GetLBText(i,str);
		if (StrCmp(str,str_temp[3])==0)		
			m_ctrl4.SetCurSel(i);
	}

	for(int i=0;i<m_ctrl5.GetCount();i++)
	{
		CString str;
		m_ctrl5.GetLBText(i,str);
		if (StrCmp(str,str_temp[4])==0)		
			m_ctrl5.SetCurSel(i);
	}

	delete []str1;
	delete []str_temp;

	//update uniform check
	f1=fopen(_T("UniformFlg.txt"),"r");
	str_temp=new CString [1];
	cnt=0;	str1=new char[1000];

	while(fgets(str1,1000,f1))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}
	fclose(f1);	
	//if (str_temp[0]=="TRUE") m_uni_ck.SetCheck(1);

	delete []str1;
	delete []str_temp;
	
}

void CThyroidParaTab::ONBTN_USBCK()
{

	if (usb_method.GetCheck())
	{
		m_check1=FALSE;
		usb_method.SetCheck(0);

	}
	else 
	{
		m_check1=TRUE;
		usb_method.SetCheck(1);
		m_check2=FALSE;
		enthernet_method.SetCheck(0);
	}

}	

void CThyroidParaTab::ONBTN_ETHERNETCK()
{

	if (enthernet_method.GetCheck())
	{
		m_check2=FALSE;
		enthernet_method.SetCheck(0);

	}
	else 
	{
		m_check2=TRUE;
		enthernet_method.SetCheck(1);
		m_check1=FALSE;
		usb_method.SetCheck(0);	

	}


}

void CThyroidParaTab::ReadIPandPort()
{
	CString  tmp;
	// from 1=USB	
	FILE *f;
	char* str1=new char[1000];
	f=fopen(_T("ipadress.txt"),"r");
	str1=new char[100];
	fgets(str1,1000,f);
	tmp=CString(str1);	
	fclose(f);
	delete []str1;

	IP_adress=tmp.Left(tmp.GetLength()-1);

	str1=new char[1000];
	f=fopen(_T("ip_port.txt"),"r");
	str1=new char[100];
	fgets(str1,1000,f);
	tmp=CString(str1);	
	fclose(f);
	delete []str1;


	CString stp1=tmp.Left(tmp.GetLength()-1);

	IP_Port=stp1;


	//

	
	str1=new char[1000];
	f=fopen(_T("ReceivedMethod.txt"),"r");
	str1=new char[100];
	fgets(str1,1000,f);
	RevMethod=atoi(str1);
	fclose(f);
	delete []str1;



	str1=new char[1000];

	f=fopen(_T("CamParaStt.txt"),"r");

	int count=0;

	while(fgets(str1,1000,f))
	{
		m_StringCamPara[count]=str1;
		m_StringCamPara[count]=m_StringCamPara[count].Left(m_StringCamPara[count].GetLength()-1);
		count=count+1;
	}
	fclose(f);





}