// PatientCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "PatientCtrl.h"
#include "MainFrm.h"
#include <direct.h>

// PatientCtrl

IMPLEMENT_DYNAMIC(CPatientCtrl, CWnd)

CPatientCtrl::CPatientCtrl()
{
	m_img_bg_top = GetPngResource(IDB_BG_TOP);

	m_img_top_line = GetPngResource(IDB_STUDY_TOP_LINE);


	m_btn_Refresh.IsMouse_on= false;
	m_btn_Refresh.IsMouse_Clicked= false;
	m_btn_Refresh.Img_bg = GetPngResource(IDB_BTN_REFRESH);
	m_btn_Refresh.Img_Mouse_On = GetPngResource(IDB_BTN_REFRESH_ON);
	m_btn_Refresh.Img_now = m_btn_Refresh.Img_bg;
	m_btn_Refresh.rect = CRect(20, 10 , Image(m_btn_Refresh.Img_now).GetWidth()+20, Image(m_btn_Refresh.Img_now).GetHeight()+10);

	m_btn_Add.IsMouse_on= false;
	m_btn_Add.IsMouse_Clicked= false;
	m_btn_Add.Img_bg = GetPngResource(IDB_BTN_ADD);
	m_btn_Add.Img_Mouse_On = GetPngResource(IDB_BTN_ADD_ON);
	m_btn_Add.Img_now = m_btn_Add.Img_bg;
	m_btn_Add.rect = CRect(65, 10 , Image(m_btn_Add.Img_now).GetWidth()+65, Image(m_btn_Add.Img_now).GetHeight()+10);

	m_btn_Delete.IsMouse_on= false;
	m_btn_Delete.IsMouse_Clicked= false;
	m_btn_Delete.Img_bg = GetPngResource(IDB_BTN_DEL);
	m_btn_Delete.Img_Mouse_On = GetPngResource(IDB_BTN_DEL_ON);
	m_btn_Delete.Img_now = m_btn_Delete.Img_bg;
	m_btn_Delete.rect = CRect(110, 10 , Image(m_btn_Delete.Img_now).GetWidth()+110, Image(m_btn_Delete.Img_now).GetHeight()+10);

	m_btn_Edit.IsMouse_on= false;
	m_btn_Edit.IsMouse_Clicked= false;
	m_btn_Edit.Img_bg = GetPngResource(IDB_BTN_EDIT);
	m_btn_Edit.Img_Mouse_On = GetPngResource(IDB_BTN_EDIT_ON);
	m_btn_Edit.Img_now = m_btn_Edit.Img_bg;
	m_btn_Edit.rect = CRect(155, 10 , Image(m_btn_Edit.Img_now).GetWidth()+155, Image(m_btn_Edit.Img_now).GetHeight()+10);

	FlagGetSche=FALSE;

	m_patientinfor=0;

	m_total=0;

	FLag_ClearSche=FALSE;




}


CPatientCtrl::~CPatientCtrl()
{
	if (m_patientinfor)
	{
		delete []m_patientinfor;
		m_patientinfor=0;
	}
}


BEGIN_MESSAGE_MAP(CPatientCtrl, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_NOTIFY(NM_CLICK, 1001, &CPatientCtrl::OnNMClickTree1)
	ON_NOTIFY(TVN_SELCHANGED, 1001, &CPatientCtrl::OnTvnSelchangedTree1)
	ON_NOTIFY(NM_DBLCLK, 1001, &CPatientCtrl::OnNMDblclkTree1)
	ON_WM_CLOSE()
END_MESSAGE_MAP()



// PatientCtrl message handlers
void CPatientCtrl::OnPaint()
{
	USES_CONVERSION;

	CBufferDC dc(this); // device context for painting
	//pDC=GetDC();

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	_G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱


	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	// _G->DrawImage(&Image(m_img_top_line),-100,23,m_MainRect.Width()+100,Image(m_img_top_line).GetHeight());
	
	 Image bg(m_img_bg_top);
	 _G->DrawImage(&bg,0,0,m_MainRect.right,55);

	 _G->DrawImage(&Image(m_btn_Refresh.Img_now),m_btn_Refresh.rect.left,m_btn_Refresh.rect.top,35,35);
	 _G->DrawImage(&Image(m_btn_Add.Img_now),m_btn_Add.rect.left,m_btn_Add.rect.top,35,35);
	 _G->DrawImage(&Image(m_btn_Delete.Img_now),m_btn_Delete.rect.left,m_btn_Delete.rect.top,35,35);
	 _G->DrawImage(&Image(m_btn_Edit.Img_now),m_btn_Edit.rect.left,m_btn_Edit.rect.top,35,35);


	//--------------	-----------------------------------------------------------------------
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,12,FontStyleBold,UnitPixel);
	CString text_infor;

	Gdiplus::Font smallTitle1(&fontFamily,8,FontStyleBold,UnitPixel);


	text_infor.Format(_T("%s"),_T("Patient Manager"));
	_G->DrawString(T2W(text_infor.GetBuffer()),-1,&Title,PointF(m_MainRect.right-150, m_MainRect.top+10),&SolidBrush(Color(200,200,200))); text_infor.ReleaseBuffer();




	//////////////////////////////////////////////////////////////////////
	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;

}

void CPatientCtrl::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);

	// TODO: Add your message handler code here
	if (m_tree)
	{
		m_tree.MoveWindow(CRect(m_MainRect.left,m_MainRect.top+Image(m_img_bg_top).GetHeight(),
			m_MainRect.right, m_MainRect.Height()*0.75));

		m_tree.RedrawWindow();
	}


	if(m_SkinList)
	{
		
		CRect rect1=CRect(m_MainRect.left,m_MainRect.bottom*0.85/*-150*/, m_MainRect.right, m_MainRect.bottom);
		m_SkinList.SetWindowPos(NULL, m_MainRect.left,m_MainRect.bottom*0.85, m_MainRect.right, m_MainRect.bottom, SWP_NOMOVE);//8 is distance
		m_SkinList.PositionScrollBars();

		//RESIZE
		//7=m_SkinList.GetHeaderCtrl()->GetItemCount()
		int disList=(m_MainRect.right-50-m_MainRect.left)/7; 
		for(int i = 0;i<7;i++)
		{ 
			m_SkinList.SetColumnWidth(i,disList );
		}
		m_SkinList.MoveWindow(rect1);		

	}

 	if (m_menu)
 	{
 		//m_menu.ModifyMenu()
 	}


}

void CPatientCtrl::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}



int CPatientCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_tree.Create(WS_VISIBLE | WS_TABSTOP | WS_CHILD | WS_BORDER
		| TVS_HASBUTTONS | TVS_LINESATROOT | TVS_HASLINES
		| TVS_DISABLEDRAGDROP,CRect(0,0,0,0),this,1001);


	//add image for tree
	m_ImageList.Create(32,32,ILC_COLOR32,1,1);
	m_Bitmap1.LoadBitmap(IDB_BITMAP_LCDATABASE);
	m_Bitmap2.LoadBitmap(IDB_BITMAP_FOLDER_YELLOW);
	m_Bitmap3.LoadBitmap(IDB_BITMAP_STUDYLIST_MANAGER);
	m_Bitmap4.LoadBitmap(IDB_BITMAP_SERIESLIST_MANAGER);
	m_Bitmap5.LoadBitmap(IDB_BITMAP_SCHEDULER);

	m_ImageList.Add(&m_Bitmap1,RGB(0,0,0));
	m_ImageList.Add(&m_Bitmap2,RGB(0,0,0));
	m_ImageList.Add(&m_Bitmap3,RGB(0,0,0));
	m_ImageList.Add(&m_Bitmap4,RGB(0,0,0));
	m_ImageList.Add(&m_Bitmap5,RGB(0,0,0));



	m_SkinList.Create( WS_CHILD|WS_VISIBLE|WS_BORDER|LVS_REPORT,CRect(0,0,0,0),this,1002);
	m_SkinList.m_SkinHeaderCtrl.SubclassWindow(m_SkinList.GetHeaderCtrl()->m_hWnd);
	m_SkinList.Init();


	m_SkinList.SetBkColor(RGB(255,255,255));
	m_SkinList.SetTextColor(RGB(42,42,42));


	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfHeight = 15;
	//lf.lfWeight = FW_BOLD;
	strcpy(lf.lfFaceName, _T("Arial"));
	font.CreateFontIndirect(&lf);
	m_SkinList.SetFont(&font, TRUE);
	//m_SkinList.InsertColumn(0, "BLANK", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(0, "PATIENT ID", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(1, "PATIENT NAME", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(2, "STUDY NAME", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(3, "STUDY DATE", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(4, "SERIES", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(5, "DATABASE LOCAL", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(6,"DATE OF BIRTH",LVCFMT_LEFT,0);

	m_SkinList.SetRedraw(FALSE);
	m_SkinList.SetRedraw(TRUE);
	ListView_SetExtendedListViewStyle(m_SkinList.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);


	//insert menu in here
	
	m_menu.LoadMenu(IDR_MENU1);
	SetMenu(&m_menu);
	DrawMenuBar();


	//////////////////////////////////////////////////////////////////////////



	RedrawDB();


	
	
	return 0;
}

void CPatientCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	//////////////////////////////////////////

	if(m_btn_Refresh.rect.PtInRect(point)) 
	{
		if(m_btn_Refresh.IsMouse_on == false)
		{
			m_btn_Refresh.Img_now = m_btn_Refresh.Img_Mouse_On;
			m_btn_Refresh.IsMouse_on = true;
			RedrawWindow(m_btn_Refresh.rect);
		}
	}
	else if(m_btn_Refresh.IsMouse_on == true)
	{
		m_btn_Refresh.Img_now = m_btn_Refresh.Img_bg;
		m_btn_Refresh.IsMouse_on = false;
		RedrawWindow(m_btn_Refresh.rect);
	}
	//////////////////////////////////////////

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
	//////////////////////////////////////////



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
	//////////////////////////////////////////


	if(m_btn_Edit.rect.PtInRect(point)) 
	{
		if(m_btn_Edit.IsMouse_on == false)
		{
			m_btn_Edit.Img_now = m_btn_Edit.Img_Mouse_On;
			m_btn_Edit.IsMouse_on = true;
			RedrawWindow(m_btn_Edit.rect);
		}
	}
	else if(m_btn_Edit.IsMouse_on == true)
	{
		m_btn_Edit.Img_now = m_btn_Edit.Img_bg;
		m_btn_Edit.IsMouse_on = false;
		RedrawWindow(m_btn_Edit.rect);
	}
	//////////////////////////////////////////

	CWnd::OnMouseMove(nFlags, point);
}

void CPatientCtrl::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	//////////////////////////////////////////
	if(m_btn_Refresh.rect.PtInRect(point)) 
	{
		RedrawDB();
	}
	//////////////////////////////////////////

	if(m_btn_Add.rect.PtInRect(point)) 
	{
		CNewPatient dlg;
		if (dlg.DoModal()==IDOK)
		{
			RedrawDB();
		}


	}
	//////////////////////////////////////////



	if(m_btn_Delete.rect.PtInRect(point)) 
	{

		
		//AfxMessageBox(_T("Do you really want to delete information of patient?"));
		int index=PatientSelected.Find("Date:");
		CString strdate;
		strdate=PatientSelected.Right(PatientSelected.GetLength()-index-5); //5= how many character in " Date:"



		CString date1;
		date1=strdate.Right(strdate.GetLength()-9);//7= length of hh:minutes: second

		CString id=ReturnID1(strdate);

		if (id!="")
		{
			int m_ck=MessageBox("Do you really want to delete information and all images of patient?", "Confirmation", 
				MB_ICONWARNING|MB_OKCANCEL);
			//return 1: OK, reture 2: cancel


			if (m_ck==1)
			{
				DeleteMemberDB(PatientSelected);
				m_tree.DeleteItem(hItem1);
				RedrawDB();			
			}


		}
		else MessageBox("Please choose patient to Delete.","Notification",MB_OKCANCEL);


			

	}
	//////////////////////////////////////////


	if(m_btn_Edit.rect.PtInRect(point)) 
	{
		int index=PatientSelected.Find("Date:");
		CString strdate;
		strdate=PatientSelected.Right(PatientSelected.GetLength()-index-5); //5= how many character in " Date:"


		//CString date1;
		//date1=strdate.Right(strdate.GetLength()-9);//7= length of hh:minutes: second

		CString id=ReturnID1(strdate);
		CString name=ReturnName(id);
		CString studyname1=ReturnStudyName(strdate);
		CString m_sex=ReturnSex(id);
		CString m_dob1=ReturnDOB(id);
		CString m_series=ReSeries(id,studyname1);

		CString date1=ReturnDateFrmTimesys(strdate);
			
		
	
		//save patient infor into file
		FILE *f;
		f=fopen(_T("CorrectInfor.txt"),"w");
		fprintf(f,"%s\n",id);
		fprintf(f,"%s\n",name);
		fprintf(f,"%s\n",studyname1);
		fprintf(f,"%s\n",m_dob1);
		fprintf(f,"%s\n",date1);
		//fprintf(f,"%s\n",strdate);
		fprintf(f,"%s\n",m_sex);
		fprintf(f,"%s\n",m_series);
		fclose(f);

		if (id!="")
		{
			CCorrectPatientInfor dlg;
			
			if (dlg.DoModal()==IDOK)
			{
				RedrawDB();

			}
			
		}
		else MessageBox("Please choose patient to Edit","Notification",MB_OKCANCEL);


	}

	CWnd::OnLButtonUp(nFlags, point);
}

void CPatientCtrl::RedrawDB()
{

	ReadAllFromDatabase();

	
	m_tree.DeleteAllItems();

	HTREEITEM Tree,TreeID,TreeWFL,TreeDate;
	int count=0;
	CString nameID,series;

	//set variable
	CString *PatientName, *PatientID;
	CString **WorkFLW;
	CString ***TimeDate;

	m_tree.SetImageList(&m_ImageList,TVSIL_NORMAL );
	//m_tree.GetItemImage(Tree,0,0);

	Tree=m_tree.InsertItem(_T("Local Database"),0,0,TVI_ROOT);
// 	if(FlagGetSche==FALSE)
// 		m_tree.InsertItem(_T("Scheduler"),4,4,TVI_ROOT);


	// read name, id from Database
	int NoPatient=m_total;

	//NoPatient=ReturnNoDB();

	PatientID=new CString[NoPatient];
	PatientName=new CString[NoPatient];

	//get name,id from database
	PatientID=ReturnIDPatient();		
	PatientName=ReturnNamePatient(PatientID);

	//write into tree

	int countID=0;
	for (int i=0;i<NoPatient;i++)
	{
		if (PatientID[i]!="")
		{
			countID++;
		}
	}


	//calloc memory for WorkFLV
	WorkFLW=new CString *[countID];
	for (int i=0;i<countID;i++)  WorkFLW[i]=new CString[NoPatient];

	WorkFLW=ReturnWFL(PatientID);

	//count work flow for each patient
	int *countWFL;
	countWFL=new int[countID];
	for (int i=0;i<countID;i++) countWFL[i]=0;

	for (int i=0;i<countID;i++)
	{
		for (int j=0;j<NoPatient;j++)
		{
			if (WorkFLW[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}


	// time and date
	TimeDate=new CString **[countID];
	for (int i=0;i<countID;i++) TimeDate[i]=new CString *[countWFL[i]];

	for (int i=0;i<countID;i++)
		for(int j=0;j<countWFL[i];j++)
			TimeDate[i][j]=new CString [NoPatient];


	for (int i=0;i<countID;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			for (int k=0;k<NoPatient;k++)
			{
				TimeDate[i][j][k]="";
			}		

		}
	}


	TimeDate=ReturnTimeDate(PatientID,WorkFLW);

	//get number of series for each patient

	int **NoSeries;
	NoSeries=new int *[countID];
	for (int i=0;i<countID;i++) NoSeries[i]=new int [countWFL[i]];
	for (int i=0;i<countID;i++)
		for (int j=0;j<countWFL[i];j++) NoSeries[i][j]=0;

	for (int i=0;i<countID;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			for (int k=0;k<NoPatient;k++)
			{
				if (TimeDate[i][j][k]!="")
				{
					NoSeries[i][j]++;
				}
			}
		}
	}

	for (int i=0;i<countID;i++)
	{

		nameID="Patient Name: "+ PatientName[i]+ ", ID: "+ PatientID[i];
		TreeID=m_tree.InsertItem(nameID,1,1,Tree);

		for (int j=0;j<countWFL[i];j++)
		{
			TreeWFL=m_tree.InsertItem(WorkFLW[i][j],2,2,TreeID);

			for (int k=0;k<NoSeries[i][j];k++)
			{
				series="Series Date:"+TimeDate[i][j][k];
				TreeDate=m_tree.InsertItem(series,3,3,TreeWFL);
			}
		}
	}



	//redraw schedule
	//draw tree in scheduler

	COleDateTime m_date=COleDateTime::GetCurrentTime();
	CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

	m_strdate=m_date.Format(_T("%Y/%m/%d"));

	m_strdate=Time_Modify_str(m_strdate);

	if (FlagGetSche==TRUE)
	{
		m_strdate=chosen_date;
		FlagGetSche=FALSE;

	}

	if (FLag_ClearSche==FALSE)
	{
		RedrawSchedule(m_strdate);
	}

	if (FLag_ClearSche==TRUE)
	{
		FLag_ClearSche=FALSE;
	}

	


	//delete time date
	for (int i=0;i<countID;i++)
	{
		for(int j=0;j<countWFL[i];j++)
		{
			delete [] TimeDate[i][j];

		}

		delete [] TimeDate[i];
	}

	delete [] TimeDate;

	//delete memory
	delete []PatientName;
	delete []PatientID;
	for (int i=0;i<NoPatient;i++) 
		delete []WorkFLW[i];
	delete []WorkFLW;
	delete []countWFL;
	//delete time date

// 	for (int i=0;i<countID;i++)
// 		for(int j=0;j<countWFL[i];j++)
// 			delete []TimeDate[i][j];
// 
// 	for (int i=0;i<countID;i++) delete []TimeDate[i];
// 	delete []TimeDate;



	


	for (int i=0;i<countID;i++) delete []NoSeries[i];
	delete NoSeries;


	


}


int CPatientCtrl::ReturnNoDB()
{
	//open database
	/**start*********************************************************************/	
	OpenDB();

	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count=0;
	while(rs.IsEOF()==FALSE)
	{
		count++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	return count;

}


CString* CPatientCtrl::ReturnIDPatient()
{
	CString *id,*id1;
	int count=m_total;
	
	//count=ReturnNoDB();
	id=new CString[count];
	id1=new CString[count];

	//open database
	/**start*********************************************************************/	
//	OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;
	while(rs.IsEOF()==FALSE)
	{
		CString idpatient;
		rs.GetFieldValue("PatientID1",idpatient);
		//	id=&idpatient;
		id[count1]=idpatient;
		count1++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/


	for (int i=0;i<count;i++)
	{
		id[i]=m_patientinfor[i].m_id1;
	}	

	CString str;

	//reduce name which same

	for (int i=0;i<count-1;i++)
	{
		if (id[i]!="")
		{
			str=id[i];
			for (int j=i+1;j<count;j++)
			{
				if (id[j]==str)
				{
					id[j]="";
				}

			}
		}
	}

	int count2=0;
	for (int i=0;i<count;i++)
	{
		if (id[i]!="")
		{
			id1[count2]=id[i];
			count2++;
		}
	}

	for (int i=0;i<count2;i++)
	{
		str=id1[i];
	}

	return id1;
	delete []id;
	delete []id1;
}

CString* CPatientCtrl::ReturnNamePatient(CString *id)
{
	CString *name1,*id1,*name2;
	int count;

	//count=ReturnNoDB();

	count=m_total;

	name1=new CString[count];
	name2=new CString[count];
	id1=new CString[count];

	///open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;
	while(rs.IsEOF()==FALSE)
	{
		CString idpatient,namepatient;
		rs.GetFieldValue("PatientID1",idpatient);
		rs.GetFieldValue("PatientName1",namepatient);

		id1[count1]=idpatient;
		name1[count1]=namepatient;
		count1++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/

	//count actually for id

	for (int i=0;i<count;i++)
	{
		id1[i]=m_patientinfor[i].m_id1;
		name1[i]=m_patientinfor[i].m_name1;
	}

	int count2=0;
	for (int i=0;i<count;i++)
	{
		if (id[i]!="")
		{
			count2++;
		}
	}

	//get name corresponding with id

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<count;j++)
		{
			if (StrCmp(id[i],id1[j])==0)
			{
				CString str1=m_patientinfor[i].m_name1;

				name2[i]=name1[j];

			}
		}
	}


	return name2;
	delete []name1;
	delete []name2;
	delete []id1;

}

CString** CPatientCtrl::ReturnWFL(CString *id)
{
	CString **wfl;
	CString **wfl2;

	CString *id1,*wfl1;
	
	int count;

	//count=ReturnNoDB();

	count=m_total;


	wfl=new CString *[count];
	for (int i=0;i<count;i++)  wfl[i]=new CString[count];

	wfl2=new CString *[count];
	for (int i=0;i<count;i++)  wfl2[i]=new CString[count];

	id1=new CString[count];
	wfl1=new CString[count];

	//open database
	/**start*********************************************************************/	

//	OpenDB();

	/**end*********************************************************************/


/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;
	while(rs.IsEOF()==FALSE)
	{
		CString idpatient,studyname;
		rs.GetFieldValue("PatientID1",idpatient);
		rs.GetFieldValue("Study1",studyname);

		id1[count1]=idpatient;
		wfl1[count1]=studyname;
		count1++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();


	*/

	for (int i=0;i<count;i++)
	{
		id1[i]=m_patientinfor[i].m_id1;
		wfl1[i]=m_patientinfor[i].m_study1;
	}

	//count actually for id
	int count2=0;
	for (int i=0;i<count;i++)
	{
		if (id[i]!="")
		{
			count2++;
		}
	}

	//get name corresponding with id

	int count3=0;
	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<count;j++)
		{
			if (StrCmp(id[i],id1[j])==0)
			{
				wfl[i][count3]=wfl1[j];
				count3++;

			}
		}
		count3=0;
	}

	//reduce work flow

	int *countWFL;
	countWFL=new int[count2];
	for (int i=0;i<count2;i++) countWFL[i]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<count;j++)
		{
			if (wfl[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}


	CString str;
	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<countWFL[i]-1;j++)
		{
			str=wfl[i][j];
			for (int k=j+1;k<countWFL[i];k++)
			{

				if (str==wfl[i][k])
				{
					wfl[i][k]="";
				}
			}
		}
	}
	int count4=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			if (wfl[i][j]!="")
			{
				wfl2[i][count4]=wfl[i][j];
				count4++;
			}
		}
		count4=0;
	}


	return wfl2;
	delete []id1;
	delete []wfl1;
	for (int i=0;i<count;i++) delete []wfl[i];
	delete []wfl;
	for (int i=0;i<count;i++) delete []wfl2[i];
	delete []wfl2;
	delete []countWFL;
}


CString*** CPatientCtrl::ReturnTimeDate(CString *id,CString **wfl)
{
	CString ***timedate;
	CString *id1,*wfl1,*time1;
	int count=m_total;
	//count=ReturnNoDB();

	id1=new CString[count];
	wfl1=new CString[count];
	time1=new CString[count];

	//open database
	/**start*********************************************************************/	
//	OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;
	while(rs.IsEOF()==FALSE)
	{
		CString idpatient,studyname,m_time;
		rs.GetFieldValue("PatientID1",idpatient);
		rs.GetFieldValue("Study1",studyname);
		rs.GetFieldValue("timesystem1",m_time);

		id1[count1]=idpatient;
		wfl1[count1]=studyname;
		time1[count1]=m_time;
		count1++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/

	int count1=count;
	for (int i=0;i<count;i++)
	{
		id1[i]=m_patientinfor[i].m_id1;
		wfl1[i]=m_patientinfor[i].m_study1;
		CString str1=m_patientinfor[i].m_timesystem1;
		time1[i]=m_patientinfor[i].m_timesystem1;

	}

	//count actually for id
	int count2=0;
	for (int i=0;i<count;i++)
	{
		if (id[i]!="")
		{
			count2++;
		}
	}

	//get count of workflow
	//reduce work flow

	int *countWFL;
	countWFL=new int[count2];
	for (int i=0;i<count2;i++) countWFL[i]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<count;j++)
		{
			if (wfl[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}

	//calloc for date

	// time and date
	timedate=new CString **[count2];
	for (int i=0;i<count2;i++) timedate[i]=new CString *[countWFL[i]];

	for (int i=0;i<count2;i++)
		for(int j=0;j<countWFL[i];j++)
			timedate[i][j]=new CString [count];


	int count4=0;
	for (int i=0;i<count2;i++)
	{	for (int j=0;j<countWFL[i];j++)
	{
		for (int k=0;k<count1;k++)
		{
			if ((StrCmp(id[i],id1[k])==0)&&(StrCmp(wfl[i][j],wfl1[k])==0))
			{
				timedate[i][j][count4]=time1[k];
				count4++;
			}
		}

		count4=0;
	}
	}



	return timedate;


	delete []id1;
	delete []wfl1;
	delete []time1;
	//delete time date
	for (int i=0;i<count2;i++)
		for(int j=0;j<countWFL[i];j++)
			delete []timedate[i][j];
	for (int i=0;i<count2;i++) delete []timedate[i];
	delete []timedate;

	delete []countWFL;

}




void CPatientCtrl::OnTvnSelchangedTree1(NMHDR *pNMHDR, LRESULT *pResult)
{
	//LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
	//add code
	NM_TREEVIEW *pNMTreeView=(NM_TREEVIEW*)pNMHDR;
	HTREEITEM hItem = pNMTreeView->itemNew.hItem;
	//save infor
	hItem1=hItem;

	PatientSelected=m_tree.GetItemText(hItem);
	m_tree.SelectItem(hItem);
	// 	UpdateData(TRUE);
	// 	m_name=PatientSelected;
	// 	UpdateData(FALSE);

	CString NamePatient,studyname,seriesdate,timedate1;
	NamePatient=PatientSelected.Left(13);
	seriesdate=PatientSelected.Left(12);
	m_savestr=NamePatient;
	if (NamePatient=="Patient Name:")
	{
		CString id,name,dob1;
		id=ReIDFromPName(PatientSelected);
		name=ReNameFromID(id);
		dob1=ReDoBFrmID(id);
		UpdateData(TRUE);
		m_name=name;
		m_id=id;
		m_dob=dob1;
		UpdateData(FALSE);
		ReDrawStdNameFrmName(id);

	}
	else if(seriesdate=="Series Date:")
	{
		timedate1=PatientSelected.Right(PatientSelected.GetLength()-12);
		CString *saveinfor;
		saveinfor=new CString[7];
		saveinfor=ReadDBFrmDate(timedate1);

		m_SkinList.DeleteAllItems();

		m_SkinList.InsertItem(0,saveinfor[0]);
		m_SkinList.SetItemText(0,1,saveinfor[1]);
		m_SkinList.SetItemText(0,2,saveinfor[2]);
		m_SkinList.SetItemText(0,3,saveinfor[3]);
		m_SkinList.SetItemText(0,4,saveinfor[4]);
		m_SkinList.SetItemText(0,5,saveinfor[5]);
		m_SkinList.SetItemText(0,6,saveinfor[6]);

		delete []saveinfor;

	}	

}

void CPatientCtrl::OnNMDblclkTree1(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here

	int index=PatientSelected.Find("Date:");
	CString strdate;
	strdate=PatientSelected.Right(PatientSelected.GetLength()-index-5); //5= how many character in " Date:"

	CString date1;
	date1=strdate.Right(strdate.GetLength()-9);//7= length of hh:minutes: second

	CString id=ReturnID1(strdate);
	CString name=ReturnName(id);
	CString studyname1=ReturnStudyName(strdate);
	/*CString series=*/

	//save patient infor into file


	if (id!="")
	{
		*pResult = 0;

		CMainFrame * pFrame = (CMainFrame *)AfxGetMainWnd();

		//pFrame->m_SkinList.RedrawWindow();
		//CView * pView = pFrame->GetActiveView();

		/*pView->m_SkinList.RedrawWindow();*/
		//OnClose();
		//CMainFrame *pFrame = (CMainFrame*)GetParentFrame()->m_Sk;
		

		//pFrame->m_SkinList.RedrawWindow();
		//CPatientManager* Dlg=(CPatientManager*)AfxGetMainWnd();
		//Dlg->OnBnClickedCancel();
	
		//after get ID, we draw 


		//open database
		/**start*********************************************************************/	
		
		OpenDB();

		/**end*********************************************************************/

		//searching by id

		CDatabase db;
		CRecordset rs(&db);

		db.OpenEx(_T("DSN=TESTDB"));

		try
		{
			rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
		}
		catch (CMemoryException* e)
		{
			e->ReportError();
		}

		//Dlg->m_SkinList.DeleteAllItems();
		


		while (rs.IsEOF()==FALSE)
		{
			CString PatientName,PatientID,StudyName,StudyDate,Series,DBlocal,dob;

			rs.GetFieldValue("PatientName1",PatientName);
			rs.GetFieldValue("PatientID1",PatientID);
			rs.GetFieldValue("Study1",StudyName);
			rs.GetFieldValue("Date1",StudyDate);	
			rs.GetFieldValue("Series1",Series);
			rs.GetFieldValue("Database1",DBlocal);
			rs.GetFieldValue("dob1",dob);

			if (StrCmp(PatientID,id)==0)
			{
				//pFrame->
// 				Dlg->m_SkinList.InsertItem(0,PatientID);
// 				Dlg->m_SkinList.SetItemText(0,1,PatientName);
// 				Dlg->m_SkinList.SetItemText(0,2,StudyName);
// 				Dlg->m_SkinList.SetItemText(0,3,StudyDate);
// 				Dlg->m_SkinList.SetItemText(0,4,Series);
// 				Dlg->m_SkinList.SetItemText(0,5,DBlocal);
// 				Dlg->m_SkinList.SetItemText(0,6,dob);

			}

			rs.MoveNext();
		}
		rs.Close();
		db.Close();

	}


}
void CPatientCtrl::OnNMClickTree1(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	*pResult = 0;

	//add code
	NM_TREEVIEW *pNMTreeView=(NM_TREEVIEW*)pNMHDR;
	HTREEITEM hItem = pNMTreeView->itemNew.hItem;

	CString str;
	str=m_tree.GetItemText(hItem);	
}
CString CPatientCtrl::ReIDFromPName(CString patientname)
{
	CString id;
	int index=patientname.Find("ID:");
	id=patientname.Right(patientname.GetLength()-index-4);//4= length of "ID: "
	return id;
}
CString CPatientCtrl::ReNameFromID(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString id2;
		rs.GetFieldValue("PatientID1",id2);
		if (StrCmp(id1,id2)==0)
		{
			rs.GetFieldValue("PatientName1",name);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();


	*/

	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;
		if (StrCmp(id1,id2)==0)
		{
			name=m_patientinfor[i].m_name1;
		}
	}
	return  name;
}
CString CPatientCtrl::ReDoBFrmID(CString id1)
{
	CString dob1;

	//open database
	/**start*********************************************************************/	

	//OpenDB();

	/**end*********************************************************************/


/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString id2;
		rs.GetFieldValue("PatientID1",id2);
		if (StrCmp(id1,id2)==0)
		{
			rs.GetFieldValue("dob1",dob1);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/

	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;
		if (StrCmp(id1,id2)==0)
		{
			dob1=m_patientinfor[i].m_dob1;
		}
	}


	return dob1;
}
void CPatientCtrl::ReDrawStdNameFrmName(CString id)
{
	UpdateData(TRUE);
	m_SkinList.DeleteAllItems();

	int NoStName=0;

	//int NoDB=ReturnNoDB();

	int NoDB=m_total;

	CString *WFL;
	WFL=new CString[NoDB];
	WFL=ReWFL(id);



	for (int i=0;i<NoDB;i++)
	{
		if (WFL[i]!="") NoStName++;
	}

	//write infor (studyname, series, date)
	for (int i=0;i<NoStName;i++)
	{
		CString date2=ReDateMax(id,WFL[i]);
// 		CString rese=ReSeries(id,WFL[i]);
// 		m_SkinList.InsertItem(i,WFL[i]);
// 		m_SkinList.SetItemText(i,1,date2);
// 		m_SkinList.SetItemText(i,2,rese);
	}

	delete []WFL;
	UpdateData(FALSE);



}


CString CPatientCtrl::ReDateMax(CString id, CString wfl)
{
	//int NoDB=ReturnNoDB();

	int NoDB=m_total;

	CString *Date1;
	Date1=new CString[NoDB];

	//open database
	/**start*********************************************************************/	
	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while (rs.IsEOF()==FALSE)
	{
		CString id1,study,date2;
		rs.GetFieldValue("PatientID1",id1);
		rs.GetFieldValue("Study1",study);

		if ((StrCmp(id,id1)==0)&&(StrCmp(study,wfl)==0))
		{
			rs.GetFieldValue("timesystem1",date2);
			Date1[count1]=date2;
			count1++;
		}		

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/


	int count1=0;
	for (int i=0;i<m_total;i++)
	{
		CString id1,study,date2;

		id1=m_patientinfor[i].m_id1;
		study=m_patientinfor[i].m_study1;

		if ((StrCmp(id,id1)==0)&&(StrCmp(study,wfl)==0))
		{
			date2=m_patientinfor[i].m_timesystem1;
			Date1[count1]=date2;

			count1=count1+1;
		}

	}




	CString datetmp;

	for (int i=0;i<count1;i++) //find closely date, it means find max string
	{
		if (Date1[i]>datetmp) datetmp=Date1[i];
	}

		delete []Date1;

	return datetmp;



}

CString CPatientCtrl::ReSeries(CString id, CString wfl)
{

	CString rese;

	//open database
	/**start*********************************************************************/	
	OpenDB();

	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while (rs.IsEOF()==FALSE)
	{
		CString id1,study,se;
		rs.GetFieldValue("PatientID1",id1);
		rs.GetFieldValue("Study1",study);

		if ((StrCmp(id,id1)==0)&&(StrCmp(study,wfl)==0))
		{
			rs.GetFieldValue("Series1",rese);

		}



		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	return rese;
}

CString* CPatientCtrl::ReadDBFrmDate(CString date1)
{
	CString *saveinfor;
	saveinfor=new CString[7];

	//open database
	/**start*********************************************************************/	
	//OpenDB();

	/**end*********************************************************************/


/*	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");


	while (rs.IsEOF()==FALSE)
	{
		CString date2;
		rs.GetFieldValue("timesystem1",date2);
		if (StrCmp(date1,date2)==0)
		{		
			rs.GetFieldValue("PatientName1",saveinfor[0]);	
			rs.GetFieldValue("PatientID1",saveinfor[1]);	
			rs.GetFieldValue("Study1",saveinfor[2]);
			rs.GetFieldValue("Date1",saveinfor[3]);
			rs.GetFieldValue("Series1",saveinfor[4]);
			rs.GetFieldValue("Database1",saveinfor[5]);
			rs.GetFieldValue("dob1",saveinfor[6]);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();


	*/

	for (int i=0;i<m_total;i++)
	{
		CString date2;

		date2=m_patientinfor[i].m_timesystem1;
		if (StrCmp(date1,date2)==0)
		{
			saveinfor[0]=m_patientinfor[i].m_name1;
			saveinfor[1]=m_patientinfor[i].m_id1;
			saveinfor[2]=m_patientinfor[i].m_study1;
			saveinfor[3]=m_patientinfor[i].m_date1;
			saveinfor[4]=m_patientinfor[i].m_series1;
			saveinfor[5]=m_patientinfor[i].m_database1;
			saveinfor[6]=m_patientinfor[i].m_dob1;			
		}
		
	}

	return saveinfor;
	delete []saveinfor;

}

CString CPatientCtrl::ReturnID1(CString datetime)
{
	CString id;

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString date1;
		rs.GetFieldValue("timesystem1",date1);
		if (StrCmp(date1,datetime)==0)
		{
			rs.GetFieldValue("PatientID1",id);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/
	for (int i=0;i<m_total;i++)
	{
		CString date1;
		date1=m_patientinfor[i].m_timesystem1;

		if (StrCmp(date1,datetime)==0)
		{
			id=m_patientinfor[i].m_id1;
			

		}
	}

	return  id;
}
CString CPatientCtrl::ReturnStudyName(CString date1)
{

	CString studyname;

	//open database
	/**start*********************************************************************/	
//	OpenDB();
	/**end*********************************************************************/

// 
// 	CDatabase db;
// 	CRecordset rs(&db);
// 	db.OpenEx(_T("DSN=TESTDB"));
// 	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
// 
// 	while (rs.IsEOF()==FALSE)
// 	{
// 		CString date2;
// 		rs.GetFieldValue("timesystem1",date2);
// 		if (StrCmp(date1,date2)==0)
// 		{
// 			rs.GetFieldValue("Study1",studyname);
// 
// 		}
// 
// 		rs.MoveNext();
// 	}
// 
// 	rs.Close();
// 	db.Close();

	for (int i=0;i<m_total;i++)
	{
		CString date2;
		date2=m_patientinfor[i].m_timesystem1;

		if (StrCmp(date2,date1)==0)
		{
			studyname=m_patientinfor[i].m_study1;


		}
	}



	return  studyname;
}

CString CPatientCtrl::ReturnName(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
	
	//OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString id2;
		rs.GetFieldValue("PatientID1",id2);
		if (StrCmp(id1,id2)==0)
		{
			rs.GetFieldValue("PatientName1",name);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/

	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;

		if (StrCmp(id1,id2)==0)
		{
			name=m_patientinfor[i].m_name1;


		}
	}




	return  name;
}

CString CPatientCtrl::ReturnSex(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
//	OpenDB();

	/**end*********************************************************************/

// 
// 	CDatabase db;
// 	CRecordset rs(&db);
// 	db.OpenEx(_T("DSN=TESTDB"));
// 	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
// 
// 	while (rs.IsEOF()==FALSE)
// 	{
// 		CString id2;
// 		rs.GetFieldValue("PatientID1",id2);
// 		if (StrCmp(id1,id2)==0)
// 		{
// 			rs.GetFieldValue("sex1",name);
// 
// 		}
// 
// 		rs.MoveNext();
// 	}
// 
// 	rs.Close();
// 	db.Close();


	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;

		if (StrCmp(id1,id2)==0)
		{
			name=m_patientinfor[i].m_sex1;


		}
	}



	return  name;
}

CString CPatientCtrl::ReturnDOB(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
	
	//OpenDB();
	/**end*********************************************************************/

// 
// 	CDatabase db;
// 	CRecordset rs(&db);
// 	db.OpenEx(_T("DSN=TESTDB"));
// 	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
// 
// 	while (rs.IsEOF()==FALSE)
// 	{
// 		CString id2;
// 		rs.GetFieldValue("PatientID1",id2);
// 		if (StrCmp(id1,id2)==0)
// 		{
// 			rs.GetFieldValue("Date1",name);
// 
// 		}
// 
// 		rs.MoveNext();
// 	}
// 
// 	rs.Close();
// 	db.Close();


	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;

		if (StrCmp(id1,id2)==0)
		{
			name=m_patientinfor[i].m_dob1;


		}
	}


	return  name;
}

CString CPatientCtrl::ReturnDate(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

// 
// 	CDatabase db;
// 	CRecordset rs(&db);
// 	db.OpenEx(_T("DSN=TESTDB"));
// 	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
// 
// 	while (rs.IsEOF()==FALSE)
// 	{
// 		CString id2;
// 		rs.GetFieldValue("PatientID1",id2);
// 		if (StrCmp(id1,id2)==0)
// 		{
// 			rs.GetFieldValue("dob1",name);
// 
// 		}
// 
// 		rs.MoveNext();
// 	}
// 
// 	rs.Close();
// 	db.Close();

	for (int i=0;i<m_total;i++)
	{
		CString id2;
		id2=m_patientinfor[i].m_id1;

		if (StrCmp(id1,id2)==0)
		{
			name=m_patientinfor[i].m_date1;


		}
	}


	return  name;
}

void CPatientCtrl::DeleteMemberDB(CString timedate)
{

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);

	int index=timedate.Find("Date:");
	CString strdate;
	strdate=timedate.Right(timedate.GetLength()-index-5); //5= how many character in " Date:"
	CString query;



	/*************Delete Dirtory-START************************
	**************************************/
	CString m_id=ReturnID1(strdate);
	CString m_studyname=ReturnStudyName(strdate);	

	//remove file from hard disk
	


	if (m_studyname=="Thyroid Study")
	{
		m_studyname="Thyroid_std";
	}

	if (m_studyname=="Breast Study")
	{
		m_studyname="Breast_std";
	}
	if (m_studyname=="Joint Study")
	{
		m_studyname="Joint_std";
	}


	CString dir2;

	FILE *f;
	f=fopen("DBDir.txt","r");
	char buf;
	while(!feof(f))
	{

		fscanf(f,"%c",&buf);
		if(feof(f))break;
		dir2=dir2+buf;

	}

	fclose(f);


	dir2=dir2+'\\' +m_id+'\\' +m_studyname;

//	RemoveDir(dir2);

		/*************Delete Dirtory-END************************
	**************************************/

	//remove datatabse
	db.OpenEx(_T("DSN=TESTDB"));
	query.Format("DELETE FROM PatientList WHERE timesystem1='%s'",strdate);

	db.ExecuteSQL(query);

	rs.Close();
	db.Close();




	UpdateData(FALSE);	
}

void CPatientCtrl::OnEditDelete()
{
	DeleteMemberDB(PatientSelected);
	m_tree.DeleteItem(hItem1);
	RedrawDB();
}
void CPatientCtrl::OnEditCut()
{
	strcopy=PatientSelected;
	DeleteMemberDB(PatientSelected);
	m_tree.DeleteItem(hItem1);
	RedrawDB();

}

void CPatientCtrl::OnEditCopy()
{
	// TODO: Add your command handler code here
		strcopy=PatientSelected;
}
void CPatientCtrl::OnEditPaste()
{
	m_tree.InsertItem(strcopy,3,3,hItem1,0);
}
void CPatientCtrl::OnEditCorrect()
{
	int index=PatientSelected.Find("Date:");
	CString strdate;
	strdate=PatientSelected.Right(PatientSelected.GetLength()-index-5); //5= how many character in " Date:"


	//CString date1;
	//date1=strdate.Right(strdate.GetLength()-9);//7= length of hh:minutes: second

	CString id=ReturnID1(strdate);
	CString name=ReturnName(id);
	CString studyname1=ReturnStudyName(strdate);
	CString m_sex=ReturnSex(id);
	CString m_dob1=ReturnDOB(id);
	CString m_series=ReSeries(id,studyname1);

	CString date1=ReturnDateFrmTimesys(strdate);


	/*CString series=*/

	//save patient infor into file
	FILE *f;
	f=fopen(_T("CorrectInfor.txt"),"w");
	fprintf(f,"%s\n",id);
	fprintf(f,"%s\n",name);
	fprintf(f,"%s\n",studyname1);
	fprintf(f,"%s\n",m_dob1);
	fprintf(f,"%s\n",date1);
	//fprintf(f,"%s\n",strdate);
	fprintf(f,"%s\n",m_sex);
	fprintf(f,"%s\n",m_series);
	fclose(f);

	if (id!="")
	{
		CCorrectPatientInfor dlg;
		dlg.DoModal();
		RedrawDB();
	}
	else MessageBox("Please choose patient.","Notification",MB_OKCANCEL);

}
void CPatientCtrl::OnPatientRegister()
{
	CNewPatient dlg;
	if (dlg.DoModal()==IDOK)
	{
		RedrawDB();
	}
}

void CPatientCtrl::OnViewViewscheduler()
{
	CGetWorkList dlg;
	if (dlg.DoModal()==IDOK)
	{
		
		FlagGetSche=TRUE;
		CString date2;
		UpdateData(TRUE);
		date2=dlg.m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		date2=dlg.m_date.Format(_T("%Y/%m/%d"));
		chosen_date=Time_Modify_str(date2);	

		RedrawDB();



		//RedrawSchedule(date2);
	}

}
void CPatientCtrl::RedrawSchedule(CString date1)
{
	//m_tree.DeleteAllItems();
	
	//RedrawDB();

	//open data base, finding patients have date= date1 and series=0
	CString *TimeListPa;

	//int nodb=ReNoDBSChe();

	int nodb=m_total;

	TimeListPa=new CString[nodb];

	TimeListPa=RePaListSche(date1);

	int countList=0;
	for (int i=0;i<nodb;i++)
	{
		if (StrCmp(TimeListPa[i],"")!=0) countList++;
	}

	CString *IDList,*NameList,*StudyNameList;
	IDList=new CString[countList];
	NameList=new CString[countList];
	StudyNameList=new CString[countList];

	IDList=ReIDNameFrmDateSChe(0,TimeListPa,countList);
	NameList=ReIDNameFrmDateSChe(1,TimeListPa,countList);

	int count2=0;
	for (int i=0;i<countList;i++)
	{
		if (StrCmp(IDList[i],"")!=0)
		{
			count2++;

		}
	}

	//string
	CString **wfl;
	wfl=new CString *[count2];
	for (int i=0;i<count2;i++)  wfl[i]=new CString[nodb];
	wfl=ReWFLSche(IDList,TimeListPa,count2,countList);

	int *countWFL;
	countWFL=new int[count2];
	for (int i=0;i<count2;i++) countWFL[i]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<nodb;j++)
		{
			if (wfl[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}

	//time date
	CString ***TimeDate;
	TimeDate=new CString **[count2];
	for (int i=0;i<count2;i++) TimeDate[i]=new CString *[countWFL[i]];
	

	for (int i=0;i<count2;i++)
		for(int j=0;j<countWFL[i];j++)
			TimeDate[i][j]=new CString [nodb];


	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			for (int k=0;k<nodb;k++)
			{
				TimeDate[i][j][k]="";
			}		

		}
	}


	TimeDate=ReTimeDateSche(IDList,count2,wfl);

	int **NoSeries;
	NoSeries=new int *[count2];
	for (int i=0;i<count2;i++) NoSeries[i]=new int [countWFL[i]];
	for (int i=0;i<count2;i++)
		for (int j=0;j<countWFL[i];j++) NoSeries[i][j]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			for (int k=0;k<nodb;k++)
			{
				if (TimeDate[i][j][k]!="")
				{
					NoSeries[i][j]++;
				}
			}
		}
	}



	//draw tree in scheduler
	HTREEITEM Tree,TreeID,TreeWFL,TreeDate;
	Tree=m_tree.InsertItem(_T("Scheduler"),4,4,TVI_ROOT);

	CString nameID,series;
	for (int i=0;i<count2;i++)
	{
		nameID="Patient Name: "+ NameList[i]+ ", ID: "+ IDList[i];
		TreeID=m_tree.InsertItem(nameID,1,1,Tree);

		for (int j=0;j<countWFL[i];j++)
		{	
			TreeWFL=m_tree.InsertItem(wfl[i][j],2,2,TreeID);

			for (int k=0;k<NoSeries[i][j];k++)
			{
				series="Series Date:"+TimeDate[i][j][k];
				TreeDate=m_tree.InsertItem(series,3,3,TreeWFL);
			}

		}

	}

	//delete time date
	for (int i=0;i<count2;i++)
	{
		for(int j=0;j<countWFL[i];j++)
		{
			delete [] TimeDate[i][j];

		}

		delete [] TimeDate[i];
	}

	delete [] TimeDate;



	//delete
	//delete []idpatient;
	delete []TimeListPa;
	delete []IDList;
	delete []NameList;
	delete []StudyNameList;
	FlagGetSche=FALSE;
	for (int i=0;i<count2;i++) delete []wfl[i];
	delete []wfl;

	delete []countWFL;

	

	for (int i=0;i<count2;i++) delete []NoSeries[i];
	delete NoSeries;

}
int CPatientCtrl::ReNoDBSChe()
{
	int nodb=0;

	//open database
	/**start*********************************************************************/	
	
	OpenDB();

	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while(rs.IsEOF()==FALSE)
	{
		nodb++;
		rs.MoveNext();  
	}


	rs.Close();
	db.Close();
	return nodb;
}


CString* CPatientCtrl::RePaListSche(CString date1)
{
	CString *TimePaList;
	
	//int nodb=ReNoDBSChe();
	
	int nodb=m_total;
	TimePaList=new CString[nodb];

	//open database
	/**start*********************************************************************/	
//	OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while(rs.IsEOF()==FALSE)
	{
		CString se1,date2,date3;
		rs.GetFieldValue("timesystem1",date2);
		rs.GetFieldValue("Series1",se1);
		int legth=date2.GetLength();
		date3=date2.Right(legth-9);//9=length of time "hh:mm:ss-"

		if ((StrCmp(se1,"0")==0)&&(StrCmp(date1,date3)==0))
		{
			TimePaList[count1]=date2;
			count1++;
		}
		rs.MoveNext();

	}
	rs.Close();
	db.Close();

	*/


	int count1=0;

	for (int i=0;i<nodb;i++)
	{
		CString se1,date2,date3;

		date2=m_patientinfor[i].m_date1;
		se1=m_patientinfor[i].m_series1;

		if(StrCmp(date1,date2)==0)
		{
			TimePaList[count1]=date2;
			count1++;

		}

	}

	return TimePaList;
	delete []TimePaList;
}

CString* CPatientCtrl::ReIDNameFrmDateSChe(int index,CString *listdate1,int countlist)
{
	CString *name,*id,*date;
	CString *name1,*id1;

	//int nodb=ReNoDBSChe();
	int nodb=m_total;

	name=new CString[nodb];
	id=new CString[nodb];
	date=new CString[nodb];

	name1=new CString[countlist];
	id1=new CString[countlist];

	UpdateData(TRUE);

	//open database
	/**start*********************************************************************/	

	//OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	int count1=0;
	while(rs.IsEOF()==FALSE)
	{

		CString m_name,m_id,m_study,m_date;

		rs.GetFieldValue("PatientID1",m_id);
		rs.GetFieldValue("PatientName1",m_name);
		rs.GetFieldValue("timesystem1",m_date);
		id[count1]=m_id;
		name[count1]=m_name;
		date[count1]=m_date; //just comparing about date
		count1++;


		rs.MoveNext();  
	}

	rs.Close();
	db.Close();

	*/


	// comparing date


	int count1=0;

	for (int i=0;i<nodb;i++)
	{
		CString m_name,m_id,m_study,m_date;
		
		m_id=m_patientinfor[i].m_id1;

		m_name=m_patientinfor[i].m_name1;

		m_date=m_patientinfor[i].m_date1;

		id[count1]=m_id;
		name[count1]=m_name;
		date[count1]=m_date; //just comparing about date
		count1++;

	}

	int cout11=0;

	//for(int i=0;i<countlist;i++)

	{
		for (int j=0;j<count1;j++)
		{
			if (StrCmp(listdate1[0],date[j])==0)
			{
				id1[cout11]=id[j];
				name1[cout11]=name[j];

				cout11=cout11+1;

			}
		}

	}

	delete []name;
	delete []id;
	delete []date;


	CString str1,str2;
	for (int i=0;i<countlist-1;i++)
	{
		if (id1[i]!="")
		{
			str1=id1[i];
			for (int j=i+1;j<countlist;j++)
			{
				if (StrCmp(str1,id1[j])==0)
				{
					CString m1=id1[j];
					id1[j]="";
				}

			}

		}		
	}	


	CString *id2, *name2;

	int count2=0;
	id2=new CString[countlist];
	name2=new CString[countlist];

	for (int i=0;i<countlist;i++)
	{
		if (StrCmp(id1[i],"")!=0)
		{
		

			id2[count2]=id1[i];
			name2[count2]=name1[i];
			count2++;
		}
	}

	delete []id1;
	delete []name1;


	if (index==0) return id2;
	else return name2;

	delete []id2;
	delete []name2;	
}
CString* CPatientCtrl::ReWFL(CString id)
{
	//int NoDB=ReturnNoDB();

	int NoDB=m_total;

	CString *wfl;
	wfl=new CString[NoDB];

	//open database
	/**start*********************************************************************/	
	
	//OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while (rs.IsEOF()==FALSE)
	{
		CString id1,study,se;
		rs.GetFieldValue("PatientID1",id1);


		if ((StrCmp(id,id1)==0))
			rs.GetFieldValue("Study1",study);

		wfl[count1]=study;
		count1++;

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/

	int count1=0;

	for (int i=0;i<NoDB;i++)
	{
		CString id1,study,se;
		id1=m_patientinfor[i].m_id1;

		if ((StrCmp(id,id1)==0))
		{
			study=m_patientinfor[i].m_study1;		

		}

		wfl[i]=study;
		
	}

	count1=NoDB;



	CString *wfl1;
	wfl1=new CString[count1];
	CString str;

	for (int i=0;i<count1-1;i++)
	{
		if (wfl[i]!="")
		{
			str=wfl[i];
			for (int j=i+1;j<count1;j++)
			{
				if (wfl[j]==str) wfl[j]="";
			}
		}
	}

	int count2=0;
	for (int i=0;i<count1;i++)
	{
		if (wfl[i]!="")
		{
			wfl1[count2]=wfl[i];
			count2++;
		}
	}

	return wfl1;

	delete []wfl;
	delete []wfl1;
}
CString*** CPatientCtrl::ReTimeDateSche(CString *idlist,int countid,CString **wfllist)
{
	//int countid=0;
	//int nodb=ReNoDBSChe();
	// 	for (int i=0;i<nodb;i++)
	// 	{
	// 		if(StrCmp(idlist[i],"")!=0)
	// 		{
	// 			countid++;
	// 		}
	// 	}

	int nodb=m_total;


	int *countWFL;
	countWFL=new int[countid];
	for (int i=0;i<countid;i++) countWFL[i]=0;

	for (int i=0;i<countid;i++)
	{
		for (int j=0;j<nodb;j++)
		{
			if (wfllist[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}

	CString *id1,*wfl1,*series1,*time1;
	id1=new CString[nodb];
	wfl1=new CString[nodb];
	series1=new CString[nodb];
	time1=new CString[nodb];

	//open database
	/**start*********************************************************************/	
// 
// 	OpenDB();
// 
// 	/**end*********************************************************************/
// 
// 
// 	CDatabase db;
// 	CRecordset rs(&db);
// 	db.OpenEx(_T("DSN=TESTDB"));
// 	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
// 	int count1=0;
// 	while(rs.IsEOF()==FALSE)
// 	{
// 		CString idpatient,studyname,m_se,m_time;
// 		rs.GetFieldValue("PatientID1",idpatient);
// 		rs.GetFieldValue("Study1",studyname);
// 		rs.GetFieldValue("Series1",m_se);
// 		rs.GetFieldValue("timesystem1",m_time);
// 
// 		id1[count1]=idpatient;
// 		wfl1[count1]=studyname;
// 		series1[count1]=m_se;
// 		time1[count1]=m_time;
// 		count1++;
// 		rs.MoveNext();
// 	}
// 
// 	rs.Close();
// 	db.Close();


	for (int i=0;i<m_total;i++)
	{
		CString idpatient,studyname,m_se,m_time;

		idpatient=m_patientinfor[i].m_id1;
		studyname=m_patientinfor[i].m_study1;
		m_se=m_patientinfor[i].m_series1;
		m_time=m_patientinfor[i].m_timesystem1;		

		id1[i]=idpatient;
		wfl1[i]=studyname;
		series1[i]=m_se;
		time1[i]=m_time;
			

	}

	int count1=nodb;


	//calloc time date
	CString ***timedate;
	// time and date
	timedate=new CString **[countid];
	for (int i=0;i<countid;i++) timedate[i]=new CString *[countWFL[i]];

	for (int i=0;i<countid;i++)
		for(int j=0;j<countWFL[i];j++)
			timedate[i][j]=new CString [nodb];


	int count4=0;
	for (int i=0;i<countid;i++)
	{	for (int j=0;j<countWFL[i];j++)
	{
		for (int k=0;k<count1;k++)
		{
			if ((StrCmp(idlist[i],id1[k])==0)&&(StrCmp(wfllist[i][j],wfl1[k])==0)/*&&(StrCmp(series1[k],"0")==0)*/)
			{
				timedate[i][j][count4]=time1[k];
				count4++;
			}
		}

		count4=0;
	}
	}

	return timedate;

	delete []id1;
	delete []wfl1;
	delete []series1;
	delete []time1;
	//delete time date

	//delete time date
	for (int i=0;i<countid;i++)
		for(int j=0;j<countWFL[i];j++)
			delete []timedate[i][j];
	for (int i=0;i<countid;i++) delete []timedate[i];
	delete []timedate;
	delete []countWFL;	


}


CString** CPatientCtrl::ReWFLSche(CString *idlist,CString *datelist,int countid,int countlist)
{
	//int nodb=ReNoDBSChe();

	int nodb=m_total;

	CString **wfl;
	wfl=new CString *[countid];
	for (int i=0;i<countid;i++)  wfl[i]=new CString[nodb];

	CString *id1,*studyname,*series;
	id1=new CString[nodb];
	studyname=new CString[nodb];
	series=new CString[nodb];

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while(rs.IsEOF()==FALSE)
	{
		CString m_id,m_studyname,m_se;
		rs.GetFieldValue("PatientID1",m_id);
		rs.GetFieldValue("Study1",m_studyname);
		rs.GetFieldValue("Series1",m_se);
		id1[count1]=m_id;
		studyname[count1]=m_studyname;
		series[count1]=m_se;
		count1++;
		rs.MoveNext();

	}
	rs.Close();
	db.Close();

	*/


	int count1=0;

	for (int i=0;i<nodb;i++)
	{
		CString m_id,m_studyname,m_se;

		m_id=m_patientinfor[i].m_id1;

		m_studyname=m_patientinfor[i].m_study1;

		m_se=m_patientinfor[i].m_series1;

		id1[count1]=m_id;
		studyname[count1]=m_studyname;
		series[count1]=m_se;
		count1++;

	}




	int count2=0;

	for(int i=0;i<countid;i++)
	{
		for(int j=0;j<count1;j++)
		{
			//if (StrCmp(series[j],"0")==0)
			{
				if (StrCmp(idlist[i],id1[j])==0)
				{
					wfl[i][count2]=studyname[j];
					count2++;
				}
			}

		}
		count2=0;
	}

	//compare
	CString **wfl1;
	wfl1=new CString *[countid];
	for (int i=0;i<countid;i++)  wfl1[i]=new CString[count1];

	CString str1;
	for (int i=0;i<countid;i++)
	{
		for (int j=0;j<count1-1;j++)
		{
			str1=wfl[i][j];

			for (int k=j+1;k<count1;k++)
			{
				if (StrCmp(str1,wfl[i][k])==0)  wfl[i][k]="";

			}
		}
	}


	int count3=0;

	for (int i=0;i<countid;i++)
	{
		for (int j=0;j<count1;j++)
		{
			if (wfl[i][j]!="")
			{
				wfl1[i][count3]=wfl[i][j];
				count3++;
			}
		}
		count3=0;
	}




	return wfl1;

	for (int i=0;i<countid;i++) delete []wfl[i];
	delete []wfl;

	for (int i=0;i<countid;i++) delete []wfl1[i];
	delete []wfl1;

	delete []id1;
	delete []series;
	delete []studyname;

}
void CPatientCtrl::OnFilterSetfillter()
{
	CFilterSetting dlg;
	if(dlg.DoModal()==IDOK)
	{
		UpdateData(TRUE);
		CString name1,name2,studyname1,series1,date1,date2;

		name1=dlg.m_name1;	
		studyname1=dlg.m_stuydname;
		series1=dlg.m_series;
		date1=dlg.m_date1.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		date1=dlg.m_date1.Format(_T("%Y/%m/%d"));

		date1=Time_Modify_str(date1);	

		date2=dlg.m_date2.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		date2=dlg.m_date2.Format(_T("%Y/%m/%d"));

		date2=Time_Modify_str(date2);	

		//save all informtion into text file because in case we can use variables but
		// memory for restoring variable is big--> slowly running
		// it is possible using struct but littble complicate

		CString *PatientList;

		int nodb=m_total;

		PatientList=new CString[nodb];

		PatientList=ReListPaFilter(name1,date1,date2,studyname1,series1);

		ReDrawFilter(PatientList);

		delete []PatientList;

		



	}

}
void CPatientCtrl::OnFilterApplyingfilter()
{
// 	CString name1,name2,studyname1,series1,date1,date2;
// 	CString FilterPara[6];
// 	char* str=new char[100];
// 
// 	FILE *f;
// 	f=fopen(_T("FilterParameter.txt"),"r");
// 	for (int i=0;i<6;i++)
// 	{
// 		fscanf(f,"%s",str);
// 		FilterPara[i]=CString(str);
// 
// 	}
// 
// 	fclose(f);
// 	delete []str;
// 
// 	CString *PatientList;
// 
// 	int nodb=ReturnNoDB();
// 	PatientList=new CString[nodb];
// 
// 
// 	PatientList=ReListPaFilter(FilterPara[0],FilterPara[1],FilterPara[2],FilterPara[3]);
// 
// 	ReDrawFilter(PatientList);
// 
// 	delete []PatientList;

}

CString* CPatientCtrl::ReListPaFilter(CString name1, CString date1, CString date2,CString study11,CString m_series11)
{
	CString *timelist;
	
	//int nodb=ReturnNoDB();
	int nodb=m_total;

	timelist=new CString[nodb];

	//open database
	/**start*********************************************************************/	
	//OpenDB();

	/**end*********************************************************************/


/*	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while(rs.IsEOF()==FALSE)
	{
		CString m_name1,m_date1,m_timelist;
		rs.GetFieldValue("PatientName1",m_name1);
		rs.GetFieldValue("Date1",m_date1);
		rs.GetFieldValue("timesystem1",m_timelist);
		int m1=StrCmp(name1,m_name1);

		if ((StrCmp(m_name1,name1)>=0)&&(StrCmp(m_name1,name2)<=0)&&(StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
		{
			timelist[count1]=m_timelist;
			count1++;
		}
		rs.MoveNext();

	}
	rs.Close();
	db.Close();

	*/


	int count1=0;

	for (int i=0;i<m_total;i++)
	{
		CString m_name1,m_date1,m_timelist,m_study1,m_se1;


		m_name1=m_patientinfor[i].m_name1;

		m_date1=m_patientinfor[i].m_date1;

		m_timelist=m_patientinfor[i].m_timesystem1;	

		m_study1=m_patientinfor[i].m_study1;	

		m_se1=m_patientinfor[i].m_series1;	
	

		//searching by name
		if (m_series11=="")
		{
			if (name1=="")
			{
				if (study11=="")
				{

					int m=StrCmp(m_date1,date1);

					int m1=StrCmp(m_date1,date2);

					if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
					{
						timelist[count1]=m_timelist;
						count1++;
					}

				}
				else 
				{
					if (StrCmp(study11,m_study1)==0)
					{
						if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
						{
							timelist[count1]=m_timelist;
							count1++;
						}
					}			

				}
			}

			else 

			{
				if (StrCmp(m_name1,name1)==0)
				{
					if (study11=="")
					{

						if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
						{
							timelist[count1]=m_timelist;
							count1++;
						}

					}
					else 
					{
						if (StrCmp(study11,m_study1)==0)
						{
							if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
							{
								timelist[count1]=m_timelist;
								count1++;
							}
						}			

					}
				}

			}


		}
		else
		{

			if (StrCmp(m_se1,m_series11)==0)
			{

				if (name1=="")
				{
					if (study11=="")
					{

						int m=StrCmp(m_date1,date1);

						int m1=StrCmp(m_date1,date2);

						if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
						{
							timelist[count1]=m_timelist;
							count1++;
						}

					}
					else 
					{
						if (StrCmp(study11,m_study1)==0)
						{
							if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
							{
								timelist[count1]=m_timelist;
								count1++;
							}
						}			

					}
				}

				else 

				{
					if (StrCmp(m_name1,name1)==0)
					{
						if (study11=="")
						{

							if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
							{
								timelist[count1]=m_timelist;
								count1++;
							}

						}
						else 
						{
							if (StrCmp(study11,m_study1)==0)
							{
								if ((StrCmp(m_date1,date1)>=0)&&(StrCmp(m_date1,date2)<=0))
								{
									timelist[count1]=m_timelist;
									count1++;
								}
							}			

						}
					}

				}

			}

		}

	}
		


	return timelist;
	delete []timelist;

}

void CPatientCtrl::ReDrawFilter(CString *TimeListPa)
{
	//int nodb=ReturnNoDB();

	int nodb=m_total;

	m_tree.DeleteAllItems();
	//draw tree in scheduler
	HTREEITEM Tree,TreeID,TreeWFL,TreeDate;

	Tree=m_tree.InsertItem(_T("Local Database"),0,0,TVI_ROOT);
	//m_tree.InsertItem(_T("Scheduler"),4,4,TVI_ROOT);



	int countList=0;
	for (int i=0;i<nodb;i++)
	{
		if (StrCmp(TimeListPa[i],"")!=0) countList++;
	}

	CString *IDList,*NameList,*StudyNameList;
	IDList=new CString[countList];
	NameList=new CString[countList];
	StudyNameList=new CString[countList];

	IDList=ReIDNameFrmTimesys(0,TimeListPa,countList);
	NameList=ReIDNameFrmTimesys(1,TimeListPa,countList);


	int count2=0;
	for (int i=0;i<countList;i++)
	{
		if (StrCmp(IDList[i],"")!=0)
		{
			count2++;

		}
	}

	CString **wfl;
	wfl=new CString *[count2];
	for (int i=0;i<count2;i++)  wfl[i]=new CString[nodb];
	wfl=ReWFLScheFrmDateandTimesys(IDList,TimeListPa,count2,countList);

	int *countWFL;
	countWFL=new int[count2];
	for (int i=0;i<count2;i++) countWFL[i]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<nodb;j++)
		{
			if (wfl[i][j]!="")
			{
				countWFL[i]++;
			}
		}
	}

	CString ***TimeDate;
	TimeDate=new CString **[count2];
	for (int i=0;i<count2;i++) TimeDate[i]=new CString *[countWFL[i]];

	for (int i=0;i<count2;i++)
		for(int j=0;j<countWFL[i];j++)
			TimeDate[i][j]=new CString [nodb];
	TimeDate=ReTimeDateSche(IDList,count2,wfl);

	int **NoSeries;
	NoSeries=new int *[count2];
	for (int i=0;i<count2;i++) NoSeries[i]=new int [countWFL[i]];
	for (int i=0;i<count2;i++)
		for (int j=0;j<countWFL[i];j++) NoSeries[i][j]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<countWFL[i];j++)
		{
			for (int k=0;k<nodb;k++)
			{
				if (TimeDate[i][j][k]!="")
				{
					NoSeries[i][j]++;
				}
			}
		}
	}


	CString nameID,series;
	for (int i=0;i<count2;i++)
	{
		nameID="Patient Name: "+ NameList[i]+ ", ID: "+ IDList[i];
		TreeID=m_tree.InsertItem(nameID,1,1,Tree);

		for (int j=0;j<countWFL[i];j++)
		{	
			TreeWFL=m_tree.InsertItem(wfl[i][j],2,2,TreeID);

			for (int k=0;k<NoSeries[i][j];k++)
			{
				series="Series Date:"+TimeDate[i][j][k];
				TreeDate=m_tree.InsertItem(series,3,3,TreeWFL);
			}

		}

	}


	//delete
	//delete []idpatient;


	//delete time date
	for (int i=0;i<count2;i++)
		for(int j=0;j<countWFL[i];j++)
			delete []TimeDate[i][j];
	for (int i=0;i<count2;i++) delete []TimeDate[i];
	delete []TimeDate;


	delete []IDList;
	delete []NameList;
	delete []StudyNameList;
	FlagGetSche=FALSE;
	for (int i=0;i<count2;i++) delete []wfl[i];
	delete []wfl;

	delete []countWFL;

	for (int i=0;i<count2;i++) delete []NoSeries[i];
	delete NoSeries;

}
void CPatientCtrl::OnClose()
{
	// TODO: Add your message handler code here and/or call default

	CWnd::OnClose();
}


void CPatientCtrl::ReadAllFromDatabase()
{
	//open database
	/**start*********************************************************************/	
	OpenDB();
	/**end*********************************************************************/

	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count=0;
	while(rs.IsEOF()==FALSE)
	{
		count++;
		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	
	m_total=count;


	//intilize mememory for saving patient information

	if (m_patientinfor)
	{
		delete [] m_patientinfor;
	}
	m_patientinfor=new Paient_Struct[m_total];

	

	//read all patients

	//open database
	/**start*********************************************************************/	
	OpenDB();

	/**end*********************************************************************/



	CDatabase db1;
	CRecordset rs1(&db1);
	db1.OpenEx(_T("DSN=TESTDB"));
	rs1.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;
	while(rs1.IsEOF()==FALSE)
	{
		CString str1,str2,str3,str4,str5,str6,str7,str8,str9;
		
		rs1.GetFieldValue("PatientID1",str1);
		rs1.GetFieldValue("PatientName1",str2);
		rs1.GetFieldValue("Study1",str3);
		rs1.GetFieldValue("Date1",str4);
		rs1.GetFieldValue("Series1",str5);
		rs1.GetFieldValue("Database1",str6);
		rs1.GetFieldValue("timesystem1",str7);
		rs1.GetFieldValue("sex1",str8);
		rs1.GetFieldValue("dob1",str9);

		//	id=&idpatient;
		m_patientinfor[count1].m_id1=str1;
		m_patientinfor[count1].m_name1=str2;
		m_patientinfor[count1].m_study1=str3;
		m_patientinfor[count1].m_date1=str4;
		m_patientinfor[count1].m_series1=str5;
		m_patientinfor[count1].m_database1=str6;
		m_patientinfor[count1].m_timesystem1=str7;
		m_patientinfor[count1].m_sex1=str8;
		m_patientinfor[count1].m_dob1=str9;
			
		count1++;
		rs1.MoveNext();
	}

	rs1.Close();
	db1.Close();





	
}

CString CPatientCtrl::ReturnDateFrmTimesys(CString datetime)
{
	CString id;

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString date1;
		rs.GetFieldValue("timesystem1",date1);
		if (StrCmp(date1,datetime)==0)
		{
			rs.GetFieldValue("PatientID1",id);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	*/
	for (int i=0;i<m_total;i++)
	{
		CString date1;
		date1=m_patientinfor[i].m_timesystem1;

		if (StrCmp(date1,datetime)==0)
		{
			id=m_patientinfor[i].m_date1;
			

		}
	}

	return  id;
}

void CPatientCtrl::ClearSchedule()
{

	FLag_ClearSche=TRUE;
	

	RedrawDB();


}

CString* CPatientCtrl::ReIDNameFrmTimesys(int index,CString *listdate1,int countlist)
{
	CString *name,*id,*date;
	CString *name1,*id1;

	//int nodb=ReNoDBSChe();
	int nodb=m_total;

	name=new CString[nodb];
	id=new CString[nodb];
	date=new CString[nodb];

	name1=new CString[countlist];
	id1=new CString[countlist];

	UpdateData(TRUE);

	//open database
	/**start*********************************************************************/	

	//OpenDB();

	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	int count1=0;
	while(rs.IsEOF()==FALSE)
	{

		CString m_name,m_id,m_study,m_date;

		rs.GetFieldValue("PatientID1",m_id);
		rs.GetFieldValue("PatientName1",m_name);
		rs.GetFieldValue("timesystem1",m_date);
		id[count1]=m_id;
		name[count1]=m_name;
		date[count1]=m_date; //just comparing about date
		count1++;


		rs.MoveNext();  
	}

	rs.Close();
	db.Close();

	*/


	// comparing date


	int count1=0;

	for (int i=0;i<nodb;i++)
	{
		CString m_name,m_id,m_study,m_date;
		
		m_id=m_patientinfor[i].m_id1;

		m_name=m_patientinfor[i].m_name1;

		m_date=m_patientinfor[i].m_timesystem1;

		id[count1]=m_id;
		name[count1]=m_name;
		date[count1]=m_date; //just comparing about date
		count1++;

	}

	for(int i=0;i<countlist;i++)
	{
		for (int j=0;j<count1;j++)
		{
			if (StrCmp(listdate1[i],date[j])==0)
			{
				id1[i]=id[j];
				name1[i]=name[j];

			}
		}

	}

	delete []name;
	delete []id;
	delete []date;


	CString str1,str2;
	for (int i=0;i<countlist-1;i++)
	{
		if (id1[i]!="")
		{
			str1=id1[i];
			for (int j=i+1;j<countlist;j++)
			{
				if (str1==id1[j]) id1[j]="";
			}

		}		
	}	


	CString *id2, *name2;

	int count2=0;
	id2=new CString[countlist];
	name2=new CString[countlist];

	for (int i=0;i<countlist;i++)
	{
		if (StrCmp(id1[i],"")!=0)
		{
			id2[count2]=id1[i];
			name2[count2]=name1[i];
			count2++;
		}
	}

	delete []id1;
	delete []name1;


	if (index==0) return id2;
	else return name2;

	delete []id2;
	delete []name2;	
}

CString** CPatientCtrl::ReWFLScheFrmDateandTimesys(CString *idlist,CString *datelist,int countid,int countlist)
{
	//int nodb=ReNoDBSChe();

	int nodb=m_total;

	CString **wfl;
	wfl=new CString *[countid];
	for (int i=0;i<countid;i++)  wfl[i]=new CString[nodb];

	CString *id1,*studyname,*series,*date1;
	id1=new CString[nodb];
	studyname=new CString[nodb];
	series=new CString[nodb];
	date1=new CString[nodb];

	//open database
	/**start*********************************************************************/	

	//OpenDB();
	/**end*********************************************************************/

/*
	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	int count1=0;

	while(rs.IsEOF()==FALSE)
	{
		CString m_id,m_studyname,m_se;
		rs.GetFieldValue("PatientID1",m_id);
		rs.GetFieldValue("Study1",m_studyname);
		rs.GetFieldValue("Series1",m_se);
		id1[count1]=m_id;
		studyname[count1]=m_studyname;
		series[count1]=m_se;
		count1++;
		rs.MoveNext();

	}
	rs.Close();
	db.Close();

	*/


	int count1=0;

	for (int i=0;i<nodb;i++)
	{
		CString m_id,m_studyname,m_se,m_date1;

		m_id=m_patientinfor[i].m_id1;

		m_studyname=m_patientinfor[i].m_study1;

		m_se=m_patientinfor[i].m_series1;

		m_date1=m_patientinfor[i].m_timesystem1;

		id1[count1]=m_id;
		studyname[count1]=m_studyname;
		series[count1]=m_se;
		date1[count1]=m_date1;
		count1++;

	}




	int count2=0;

	for(int i=0;i<countid;i++)
	{
		for(int j=0;j<count1;j++)
		{
			//if (StrCmp(series[j],"0")==0)
			{
				if (/*(StrCmp(idlist[i],id1[j])==0)&&*/(StrCmp(datelist[i],date1[j])==0))
				{
					wfl[i][count2]=studyname[j];
					count2++;
				}
			}

		}
		count2=0;
	}

	//compare
	CString **wfl1;
	wfl1=new CString *[countid];
	for (int i=0;i<countid;i++)  wfl1[i]=new CString[count1];

	CString str1;
	for (int i=0;i<countid;i++)
	{
		for (int j=0;j<count1-1;j++)
		{
			str1=wfl[i][j];

			for (int k=j+1;k<count1;k++)
			{
				if (StrCmp(str1,wfl[i][k])==0)  wfl[i][k]="";

			}
		}
	}


	int count3=0;

	for (int i=0;i<countid;i++)
	{
		for (int j=0;j<count1;j++)
		{
			if (wfl[i][j]!="")
			{
				wfl1[i][count3]=wfl[i][j];
				count3++;
			}
		}
		count3=0;
	}




	return wfl1;

	for (int i=0;i<countid;i++) delete []wfl[i];
	delete []wfl;

	for (int i=0;i<countid;i++) delete []wfl1[i];
	delete []wfl1;

	delete []id1;
	delete []series;
	delete []studyname;

}



void CPatientCtrl::RemoveDir(CString strPath)
{
	
	/*CFileFind searchFile;
	CString strFile;
	BOOL bRet;

	//if(_taccess(strPath,00) != 0)
		//return;
	strFile = strPath + "\\*.*";
	bRet = searchFile.FindFile(strFile);
	while(bRet)
	{
		bRet = searchFile.FindNextFile();
		if(searchFile.IsDots())
			continue;
		if(searchFile.IsDirectory())
			RemoveDir(searchFile.GetFilePath());
		else
			DeleteFile(searchFile.GetFilePath());
	}

	//delete folder
	rmdir(strPath);

	*/
	
	
}

