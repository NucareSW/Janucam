// CorrectPatientInfor.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "CorrectPatientInfor.h"


// CCorrectPatientInfor dialog

IMPLEMENT_DYNAMIC(CCorrectPatientInfor, CDialog)

CCorrectPatientInfor::CCorrectPatientInfor(CWnd* pParent /*=NULL*/)
	: CDialog(CCorrectPatientInfor::IDD, pParent)
	, m_name(_T(""))
	, m_id(_T(""))
	, m_studyname(_T(""))
	, m_db(_T(""))
	, m_dob(COleDateTime::GetCurrentTime())
	, m_date(COleDateTime::GetCurrentTime())
	, m_series(_T(""))
	, m_maleck(0)
	, m_femaleck(0)
{
	clrBg=RGB(255,255,255);
	First=TRUE;

}

CCorrectPatientInfor::~CCorrectPatientInfor()
{

}

void CCorrectPatientInfor::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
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


BEGIN_MESSAGE_MAP(CCorrectPatientInfor, CDialog)
	ON_BN_CLICKED(1000, &CCorrectPatientInfor::OnBnClickedOk)
	ON_BN_CLICKED(1001, &CCorrectPatientInfor::OnBnClickedCancel)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RADIO1, &CCorrectPatientInfor::OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, &CCorrectPatientInfor::OnBnClickedRadio2)
END_MESSAGE_MAP()


// CCorrectPatientInfor message handlers
void CCorrectPatientInfor::OnBnClickedOk()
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

		
		//CString timedatesys=GetCurrentDateTime();

		//open database
		/**start*********************************************************************/	

		OpenDB();



		/**end*********************************************************************/


		//UpdateData(TRUE);
		CDatabase db;
		CRecordset rs(&db);
		db.OpenEx(_T("DSN=TESTDB"));
		CString query;

		//m_series="3";

 		query.Format("UPDATE PatientList SET PatientName1='%s',Study1='%s',Date1='%s',sex1='%s', dob1='%s' WHERE timesystem1='%s'",
 			m_name,m_studyname,m_strdate,m_sex,m_strdob,timesytem1);




		db.ExecuteSQL(query);

		rs.Close();
		db.Close();
		//UpdateData(FALSE);
		OnOK();


	}



}

void CCorrectPatientInfor::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}
BOOL CCorrectPatientInfor::OnInitDialog()
{
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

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
	m_db="Database Local";
	m_combodb.SetWindowText("Database Local");
	UpdateData(FALSE);




	//save patient infor into file
	char* str=new char[100];
	CString m_stringPatient[7];

	FILE *f;
	f=fopen(_T("CorrectInfor.txt"),"r");

	int count=0;
	CString Stt;

	while(fgets(str,1000,f))
	{
		Stt=CString(str);
		m_stringPatient[count]=Stt.Left(Stt.GetLength()-1);
		count=count+1;
	}

	fclose(f);
	delete str;


	//CString date2;
	//date2=m_stringPatient[4]/*.Right(10)*/; //7=lenght of "yyyy:mm:dd"

	m_id=m_stringPatient[0];
	m_name=m_stringPatient[1];

	
	m_studyname=m_stringPatient[2];

	CString str1=InsertParseDate(m_stringPatient[4]);

	m_date.ParseDateTime(str1,VAR_DATEVALUEONLY);
	m_db="Database Local";

	str1=InsertParseDate(m_stringPatient[3]);
	m_dob.ParseDateTime(str1,VAR_DATEVALUEONLY);

	CString m_sex;
	m_sex=m_stringPatient[5].Left(m_stringPatient[5].GetLength());
	int lenghsx;
	
	lenghsx=m_sex.GetLength();

	if (lenghsx==5-1) 
	{
		m_maleck=1;
		m_maleck1.SetCheck(1);
	}

	if (lenghsx==7-1) 
	{
		m_femaleck=1;
		m_femaleck2.SetCheck(1);
	}

	m_series=m_stringPatient[6].Left(m_stringPatient[6].GetLength());


	timesytem1=ReturnTimesys(m_id,m_studyname);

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



	return TRUE;

}

BOOL CCorrectPatientInfor::OnEraseBkgnd(CDC* pDC)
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

HBRUSH CCorrectPatientInfor::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==IDC_STATIC||pWnd->GetDlgCtrlID()==IDC_RADIO1||pWnd->GetDlgCtrlID()==IDC_RADIO2)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	return hbr;

}

void CCorrectPatientInfor::OnBnClickedRadio1()
{
	// TODO: Add your control notification handler code here
	if (m_maleck==0)
		m_maleck=1;
	else if (m_maleck==1)
		m_maleck=0;
}

void CCorrectPatientInfor::OnBnClickedRadio2()
{
	// TODO: Add your control notification handler code here
	if (m_femaleck==0)
		m_femaleck=1;
	else if (m_femaleck==1)
		m_femaleck=0;
}

