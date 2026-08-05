// NewPatient.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "NewPatient.h"


// CNewPatient dialog

IMPLEMENT_DYNAMIC(CNewPatient, CDialog)

CNewPatient::CNewPatient(CWnd* pParent /*=NULL*/)
	: CDialog(CNewPatient::IDD, pParent)
	, m_name(_T(""))
	, m_id(_T(""))
	, m_studyname(_T(""))
	, m_db(_T(""))
	, m_dob(COleDateTime::GetCurrentTime())
	, m_date(COleDateTime::GetCurrentTime())
	, m_series(0)
	, m_maleck(0)
	, m_femaleck(0)
{
	clrBg=RGB(255,255,255);
	First=TRUE;


}

CNewPatient::~CNewPatient()
{
}

void CNewPatient::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_name);
	DDX_Text(pDX, IDC_EDIT2, m_id);
	DDX_Control(pDX, IDC_COMBO1, m_combostudy);
	DDX_CBString(pDX, IDC_COMBO1, m_studyname);
	DDX_Control(pDX, IDC_COMBO2, m_combodb);
	DDX_CBString(pDX, IDC_COMBO2, m_db);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER1, m_dob);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER2, m_date);
	DDX_Text(pDX, IDC_EDIT3, m_series);
	DDX_Control(pDX, IDC_RADIO1, m_maleck1);
	DDX_Control(pDX, IDC_RADIO2, m_femaleck2);
}


BEGIN_MESSAGE_MAP(CNewPatient, CDialog)
	ON_BN_CLICKED(1000, &CNewPatient::OnBnClickedOk)
	ON_BN_CLICKED(1001, &CNewPatient::OnBnClickedCancel)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RADIO1, &CNewPatient::OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, &CNewPatient::OnBnClickedRadio2)
	ON_WM_CREATE()
END_MESSAGE_MAP()


// CNewPatient message handlers
void CNewPatient::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	//CTBv3Dlg *pDlg=(CTBv3Dlg*)AfxGetMainWnd();
	UpdateData(TRUE);
	BOOL TestID;
	TestID=TRUE;

	// get studydate from dialog

	if (m_maleck==0&&m_femaleck==0)
	{
		MessageBox(_T("You must fill out all information completely"), "Error",
			MB_ICONERROR | MB_OK);
	}

	else
	{

		CString m_strdob,m_strdate,m_strtime,m_sex;

		m_strdob=m_dob.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);	

		m_strdob=m_dob.Format(_T("%Y/%m/%d"));

		m_strdob=Time_Modify_str(m_strdob);


		m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

		m_strdate=m_date.Format(_T("%Y/%m/%d"));

		m_strdate=Time_Modify_str(m_strdate);


		if (m_maleck==1) m_sex="Male";
		if (m_femaleck==1) m_sex="Female";



		/*CString timdatesys=m_date.Format(LOCALE_NOUSEROVERRIDE,LOCALE_NEUTRAL);*/
		//CString timedatesys=m_strtime+"-"+m_strdate;

		CString timedatesys=GetCurrentDateTime();

		//open database
		/**start*********************************************************************/	

		OpenDB();



		/**end*********************************************************************/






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


		while (rs.IsEOF()==FALSE)
		{
			CString idDlg,nameDlg,studynameDlg,studydateDlg;
			rs.GetFieldValue("PatientName1",nameDlg);
			rs.GetFieldValue("PatientID1",idDlg);
			rs.GetFieldValue("Study1",studynameDlg);
			rs.GetFieldValue("Date1",studydateDlg);


			if ((StrCmp(idDlg,m_id)==0)&&(StrCmp(studynameDlg,m_studyname)==0)&&(StrCmp(studydateDlg,m_strdate)==0))
			{
				TestID=FALSE;
			}

			rs.MoveNext();
		}
		rs.Close();
		db.Close();

		/************************************************************************/


		if (m_name==""||m_id==""||m_studyname==""||m_db=="")
		{
			//AfxMessageBox("You must fill out all information completely");
			MessageBox(_T("You must fill out all information completely"), "Error",
				MB_ICONERROR | MB_OK);

		}
		else  
		{
			if (TestID==FALSE)
			{
				MessageBox(_T("Patient is already used.\n You don't need to register this Patient"), "Notification",
					MB_ICONERROR | MB_OK);
				//	OnOK();
			}

			else
			{
				UpdateData(TRUE);
				//open database
				/**start*********************************************************************/	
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
				CString attribute;
				CString m_dir=_T("c:/");
				CString m_path=dir2+"\\DatabaseTB.mdb";
				attribute.Format("DSN=TESTDB;DESCRIPTION=THISISTESTDB;FileType=Access;DataDirectory=%s;DBQ=%s;",m_dir,m_path);

				SQLConfigDataSource(NULL,ODBC_ADD_SYS_DSN,DNSTYPE,attribute);	

				/**end*********************************************************************/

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

				CString query;

				query.Format("Insert into PatientList(PatientName1,PatientID1,Study1,Date1,Series1,Database1,timesystem1,sex1,dob1) Values('%s','%s','%s','%s','%d','%s','%s','%s','%s')",
					m_name,m_id,m_studyname,m_strdate,m_series,m_db,timedatesys,m_sex,m_strdob);


				db.ExecuteSQL(query);
				//pDlg->RedrawDB();
				rs.Close();
				db.Close();

				UpdateData(FALSE);

				OnOK();
			}


		}
		UpdateData(FALSE);



	}

	

}

void CNewPatient::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}
BOOL CNewPatient::OnInitDialog()
{
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

	if (First==TRUE)
	{
		UpdateData(TRUE);
		//add for study name
		m_combostudy.SetDroppedWidth(3);
		m_combostudy.AddString(_T("Thyroid Study"));
		m_combostudy.AddString(_T("Breast Study"));
		m_combostudy.AddString(_T("Joint Study"));

		UpdateData(FALSE);

		//add for database
		UpdateData(TRUE);
		m_combodb.SetDroppedWidth(5);
		m_combodb.AddString("Database Local");
		m_combodb.SetWindowText("Database Local");

		m_db="Database Local";
		UpdateData(FALSE);

		UpdateData(TRUE);
		m_name.Format("");
		m_id.Format("");
		m_studyname.Format("");
		//m_db.Format("");


		CRect rect;
		GetClientRect(&rect);
		//select  button
		selbtn.Create(IDB_PRESET_SEL1,rect.Width()/2-100,rect.bottom-65,this,1000);
		selbtn.LoadBitmaps(IDB_PRESET_SEL1|IDB_PRESET_SEL1);
		selbtn.SetHoverImage(IDB_PRESET_SEL2);

		//exit  button
		exitbtn.Create(IDB_PRESET_EXIT1,rect.Width()/2+70,rect.bottom-65,this,1001);
		exitbtn.LoadBitmaps(IDB_PRESET_EXIT1|IDB_PRESET_EXIT1);
		exitbtn.SetHoverImage(IDB_PRESET_EXIT2);

		UpdateData(FALSE);

		First=FALSE;
	}

	return TRUE;

}

BOOL CNewPatient::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(clrBg); // Solid RED for instance
	CBrush *pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld); // Have to restore old brush
	return bRes;

}

HBRUSH CNewPatient::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==IDC_STATIC||pWnd->GetDlgCtrlID()==IDC_RADIO1||pWnd->GetDlgCtrlID()==IDC_RADIO2)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	return hbr;

}

void CNewPatient::OnBnClickedRadio1()
{
	// TODO: Add your control notification handler code here
	if (m_maleck==0)
	m_maleck=1;
	else if (m_maleck==1)
    	m_maleck=0;
}

void CNewPatient::OnBnClickedRadio2()
{
	// TODO: Add your control notification handler code here
	if (m_femaleck==0)
		m_femaleck=1;
	else if (m_femaleck==1)
		m_femaleck=0;
}

BOOL CNewPatient::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	
	if((pMsg->message == WM_KEYDOWN) && (pMsg->wParam == VK_RETURN))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

int CNewPatient::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	

	return 0;
}
