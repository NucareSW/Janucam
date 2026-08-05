// AnalyzerSubTab.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "AnalyzerSubTab.h"


// CAnalyzerSubTab dialog

IMPLEMENT_DYNAMIC(CAnalyzerSubTab, CWnd)

CAnalyzerSubTab::CAnalyzerSubTab()
{
	m_img_bg = GetPngResource(IDB_BG_STUDY);
	m_img_bg_bottom = GetPngResource(IDB_BG_STD_ACQ);
	m_img_bg_bottomL = GetPngResource(IDB_BG_STD_ACQ_L);
	m_img_bg_bottomR = GetPngResource(IDB_BG_STD_ACQ_R);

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

	m_btn_update.IsMouse_on= false;
	m_btn_update.IsMouse_Clicked= false;
	m_btn_update.Img_bg = GetPngResource(IDB_BITMAP_UPDATE1);
	m_btn_update.Img_Mouse_On = GetPngResource(IDB_BITMAP_UPDATE2);
	m_btn_update.Img_now = m_btn_update.Img_bg;


}

CAnalyzerSubTab::~CAnalyzerSubTab()
{

}

void CAnalyzerSubTab::DoDataExchange(CDataExchange* pDX)
{
	CWnd::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAnalyzerSubTab, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(1002, &CAnalyzerSubTab::OnBnDet1)
	ON_BN_CLICKED(1003, &CAnalyzerSubTab::OnBnDet2)
	ON_CBN_SELCHANGE(1001,OnSelchange)
END_MESSAGE_MAP()


// CAnalyzerSubTab message handlers
void CAnalyzerSubTab::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting
	// TODO: Add your message handler code here

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); 
	_G->SetInterpolationMode(InterpolationModeHighQuality);


	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);
	//-------------------------------------------------------------------------------------
	_G->DrawImage(&Image(m_img_bg_bottomL),0,0,Image(m_img_bg_bottomL).GetWidth(),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_bg_bottom),Image(m_img_bg_bottomL).GetWidth(),0,m_MainRect.Width()-(Image(m_img_bg_bottomL).GetWidth()*2),m_MainRect.Height());
	_G->DrawImage(&Image(m_img_bg_bottomR),m_MainRect.Width()-Image(m_img_bg_bottomR).GetWidth(),0,Image(m_img_bg_bottomR).GetWidth(),m_MainRect.Height());

	//_G->DrawImage(&Image(m_img_cam_pre),m_MainRect.Width()*0.1-10,(m_MainRect.Height()*0.1),m_MainRect.Width()*0.1+500,(m_MainRect.Height()*0.1)+400);

	//draw text in here
	FontFamily fontFamily(L"Arial");///ÅØ½ºÆ®-À±°íµñ320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleRegular,UnitPixel);
	CString text_infor;

	//show camera preset
	text_infor.Format(_T("%s"),_T("Camera Presets"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.05), (m_MainRect.Height()*0.05)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();
	
	text_infor.Format(_T("%s"),_T("Select Existing Preset"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.1), (m_MainRect.Height()*0.185)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	//detector status
	text_infor.Format(_T("%s"),_T("Detector Status"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF((m_MainRect.Width()*0.32), (m_MainRect.Height()*0.05)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Detector 1"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.32+20), (m_MainRect.Height()*0.185)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();

	text_infor.Format(_T("%s"),_T("Detector 2"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle,PointF((m_MainRect.Width()*0.32+20), (m_MainRect.Height()*0.32)),&SolidBrush(Color(200,200,200))); 
	text_infor.ReleaseBuffer();


	//insert saving button
	//insert button
	_G->DrawImage(&Image(m_btn_update.Img_now),m_btn_update.rect.left,m_btn_update.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Add.Img_now),m_btn_Add.rect.left,m_btn_Add.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Delete.Img_now),m_btn_Delete.rect.left,m_btn_Delete.rect.top,35,35);
	//get DC then shown image on DC
	Graphics G(dc.GetSafeHdc()); //ÁøÂ¥ Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;
}
void CAnalyzerSubTab::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here
	if (m_cam_preset)
	{
		CPoint m_pt_start;
		m_pt_start.x=m_MainRect.Width()*0.05;
		m_pt_start.y=m_MainRect.Height()*0.25;
		m_cam_preset.MoveWindow(CRect(m_pt_start.x,m_pt_start.y,m_pt_start.x+m_MainRect.Width()*0.23,m_pt_start.y+150));

		m_btn_det1.MoveWindow(CRect(m_MainRect.Width()*0.32,
									m_MainRect.Height()*0.185,
									m_MainRect.Width()*0.32+15,
									m_MainRect.Height()*0.185+15));

		m_btn_det2.MoveWindow(CRect(m_MainRect.Width()*0.32,
									m_MainRect.Height()*0.32,
									m_MainRect.Width()*0.32+15,
									m_MainRect.Height()*0.32+15));
// 
//  		m_det_ctrl.MoveWindow(CRect(m_MainRect.Width()*0.45,
//  									m_MainRect.Height()*0.185,
//  									m_MainRect.Width()*0.93,
//  									m_MainRect.Height()*0.6));


 		int m_width=m_MainRect.Width()*0.93-m_MainRect.Width()*0.45;
// 		m_det_ctrl.SetColumnWidth(0,m_width*2/10);
// 		m_det_ctrl.SetColumnWidth(1,m_width*2/10);
// 		m_det_ctrl.SetColumnWidth(2,m_width*1/10);
// 		m_det_ctrl.SetColumnWidth(3,m_width*1/10);
// 		m_det_ctrl.SetColumnWidth(4,m_width*1/10);
// 		m_det_ctrl.SetColumnWidth(5,m_width*1/10);
// 		m_det_ctrl.SetColumnWidth(6,m_width*1/10);
// 		m_det_ctrl.SetColumnWidth(7,m_width*1/10);		


	
		m_wndow_iso.MoveWindow(CRect(m_MainRect.Width()*0.45,
									m_MainRect.Height()*0.185,
									m_MainRect.Width()*0.93,
									m_MainRect.Height()*0.7));
	
		m_width=m_MainRect.Width()*0.93-m_MainRect.Width()*0.45;
		m_wndow_iso.SetColumnWidth(0,m_width*1/3);
		m_wndow_iso.SetColumnWidth(1,m_width*1/3);
		m_wndow_iso.SetColumnWidth(2,m_width*1/3);
// 		m_wndow_iso.SetColumnWidth(3,m_width*1/5);
// 		m_wndow_iso.SetColumnWidth(4,m_width*1/5);
		
	}

	m_btn_Add.rect=CRect(m_MainRect.Width()*0.1,
						m_MainRect.Height()*0.40,
						m_MainRect.Width()*0.1+Image(m_btn_Add.Img_now).GetWidth(),
						m_MainRect.Height()*0.40+Image(m_btn_Add.Img_now).GetWidth());

	m_btn_Delete.rect=CRect(m_MainRect.Width()*0.2,
							m_MainRect.Height()*0.40,
							m_MainRect.Width()*0.2+Image(m_btn_Add.Img_now).GetWidth(),
							m_MainRect.Height()*0.40+Image(m_btn_Add.Img_now).GetWidth());

	m_btn_update.rect = CRect(m_MainRect.Width()*0.96,
								m_MainRect.Height()*0.5, 
								m_MainRect.Width()*0.96+Image(m_btn_update.Img_now).GetWidth(), 
								m_MainRect.Height()*0.5+Image(m_btn_update.Img_now).GetHeight());

}

void CAnalyzerSubTab::Draw_box(Graphics *G, CRect Rect)
{
	G->FillRectangle(&SolidBrush(Color(255*0.25,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}
void CAnalyzerSubTab::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
}
int CAnalyzerSubTab::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_cam_preset.Create(WS_CHILD|WS_VISIBLE|WS_VSCROLL|CBS_DROPDOWNLIST,CRect(0,0,0,0),this,1001);
	m_btn_det1.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1002);
	m_btn_det2.Create(NULL,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_CHECKBOX,CRect(0,0,0,0),this,1003);
	//m_det_ctrl.Create(WS_VISIBLE|WS_CHILD|LVS_REPORT,CRect(0,0,0,0),this,1004);
	m_wndow_iso.Create(WS_VISIBLE|WS_CHILD|LVS_REPORT,CRect(0,0,0,0),this,1005);


 	m_wndow_iso.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
 	m_wndow_iso.InsertColumn(0,_T("Isotope"));
 	m_wndow_iso.InsertColumn(1,_T("Center(keV)"));
 	m_wndow_iso.InsertColumn(2,_T("Width(%)"));


// 
// 	m_det_ctrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
// 	m_det_ctrl.InsertColumn(0,_T("Dead Time(%)"));
// 	m_det_ctrl.InsertColumn(1,_T("Peak Status"));
// 	m_det_ctrl.InsertColumn(2,_T("1"));
// 	m_det_ctrl.InsertColumn(3,_T("2"));
// 	m_det_ctrl.InsertColumn(4,_T("3"));
// 	m_det_ctrl.InsertColumn(5,_T("4"));
// 	m_det_ctrl.InsertColumn(6,_T("5"));
// 	m_det_ctrl.InsertColumn(7,_T("6"));
// 	


	UpdateData(FALSE);
	
	CamPreFrmDB();
	KeepStt();

	return 0;
}
HBRUSH CAnalyzerSubTab::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==1002||pWnd->GetDlgCtrlID()==1003)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}

	return hbr;
}
void CAnalyzerSubTab::OnMouseMove(UINT nFlags, CPoint point)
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

void CAnalyzerSubTab::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	//update button 
	if (m_btn_update.rect.PtInRect(point))
	{
		//saving file for text file
		FILE *f;
		f=fopen("AnalyzerInf.txt","w");
		fprintf(f,"%d\n",m_btn_det1.GetCheck()); //box check Det1 condition 
		fprintf(f,"%d\n",m_btn_det2.GetCheck()); //box check Det1 condition 
		CString str;
		m_cam_preset.GetWindowText(str);	
		fprintf(f,"%s\n",str); //box check Det2 condition 
		fclose(f);

		MessageBox("Saved Successfully","Notification",MB_OK);
	}
	//add button
	if (m_btn_Add.rect.PtInRect(point))
	{
		CAddCamPre dlg;
		if (dlg.DoModal()==IDOK)
		{
			//delete all current all item
			for(int i=0;i<m_cam_preset.GetCount();i++)
				m_cam_preset.DeleteString(i);
			
			//update new
			CamPreFrmDB();
		}
	}
	if (m_btn_Delete.rect.PtInRect(point))
	{
		CString str;
		m_cam_preset.GetWindowText(str);
		
		if (str!="")
		{
			int m_ck=MessageBox("Are you really sure to delete Camera Preset?", "Confirmation", 
				MB_ICONWARNING|MB_OKCANCEL);

			if ( m_ck==1)
			{
				//delete from database
				//open database
				/**start*********************************************************************/	
				OpenDB();

				/**end*********************************************************************/


				CDatabase db;
				CRecordset rs(&db);


				CString query;
				db.OpenEx(_T("DSN=TESTDB"));
				query.Format("DELETE FROM Isotope1 WHERE prename1='%s'",str);

				db.ExecuteSQL(query);

				rs.Close();
				db.Close();

				//delete data current on window isotope
				CamPreFrmDB();
				for(int i=0;i<m_wndow_iso.GetItemCount();i++)
				{	
					m_wndow_iso.DeleteItem(i);
				}
			}
		}
	}

	CWnd::OnLButtonUp(nFlags, point);
}

void CAnalyzerSubTab::CamPreFrmDB()
{


	m_cam_preset.ResetContent();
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
		m_cam_preset.AddString(pre_temp);

		rs.MoveNext(); 


	}
	rs.Close();
	db.Close();
}
void CAnalyzerSubTab::OnSelchange()
{
 	CString str;
 	m_cam_preset.GetWindowText(str);
 
 	if (str!="")
 	{
 		//read database and show 
 		
 		//first:delete for (int nItem = 0; nItem < m_list_det1.GetItemCount(); nItem++)
 		for(int i=0;i<m_wndow_iso.GetItemCount();i++)
 		{	
 			m_wndow_iso.DeleteItem(i);
 		}
 	
 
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
 
 			if (StrCmp(pre_temp,str)==0)
 			{
 				CString str_tmp;
				CString str_peaken;

				//rs.GetFieldValue("prename1",str_tmp);

 				//rs.GetFieldValue("winno1",str_tmp);

				str_tmp=pre_temp;

 				m_wndow_iso.InsertItem(0,str_tmp);
 				rs.GetFieldValue("en1",str_tmp);
				str_peaken=str_tmp;
 				m_wndow_iso.SetItemText(0,1,str_tmp);
 				rs.GetFieldValue("width1",str_tmp);
				m_wndow_iso.SetItemText(0,2,str_tmp);
				//writing energy window for drawing spectrum
				FILE *f;
				f=fopen(_T("EnergyWnd.txt"),"w");
				fprintf(f,"%s",str_tmp);
				fclose(f);


				//rs.GetFieldValue("prename1",str_tmp);
				f=fopen(_T("Isotope.txt"),"w");
				fprintf(f,"%s",pre_temp);
				fclose(f);

				//rs.GetFieldValue("prename1",str_tmp);
				f=fopen(_T("Peak_center.txt"),"w");
				fprintf(f,"%s",str_peaken);
				fclose(f);

 				
//  				rs.GetFieldValue("shift1",str_tmp);
//  				m_wndow_iso.SetItemText(0,3,str_tmp);
//  				rs.GetFieldValue("type1",str_tmp);
//  				m_wndow_iso.SetItemText(0,4,str_tmp);
 			}
 
 			rs.MoveNext(); 
 
 
 		}
 		rs.Close();
 		db.Close();
 
 	}
 	

}
void CAnalyzerSubTab::OnBnDet1()
{
	if (m_btn_det1.GetCheck())
	{
		m_btn_det1.SetCheck(0);
	}
	else m_btn_det1.SetCheck(1);
}
void CAnalyzerSubTab::OnBnDet2()
{
	if (m_btn_det2.GetCheck())
	{
		m_btn_det2.SetCheck(0);
	}
	else m_btn_det2.SetCheck(1);
}

void CAnalyzerSubTab::KeepStt()
{

	//default
	m_btn_det1.SetCheck(1);

	FILE *f;
	f=fopen(_T("AnalyzerInf.txt"),"r");
	CString *str_temp=new CString [3];
	int cnt=0;
	char* str1=new char[1000];

	while(fgets(str1,1000,f))
	{
		str_temp[cnt]=str1;
		str_temp[cnt]=str_temp[cnt].Left(str_temp[cnt].GetLength()-1);
		cnt=cnt+1;
	}


	fclose(f);
	if (cnt>0)
	{
		if (str_temp[0]=="1") m_btn_det1.SetCheck(1);
		if (str_temp[1]=="1") m_btn_det2.SetCheck(1);

		for(int i=0;i<m_cam_preset.GetCount();i++)
		{
			CString str;
			m_cam_preset.GetLBText(i,str);
			if (StrCmp(str,str_temp[2])==0)
			{
				m_cam_preset.SetCurSel(i);

				OnSelchange();
			}

			
		}
	}

	delete []str1;
	delete []str_temp;
	

}
