// FilterSetting.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "FilterSetting.h"


// CFilterSetting dialog

IMPLEMENT_DYNAMIC(CFilterSetting, CDialog)

CFilterSetting::CFilterSetting(CWnd* pParent /*=NULL*/)
	: CDialog(CFilterSetting::IDD, pParent)
	, m_name1(_T(""))
	//, m_name2(_T(""))
	, m_date1(COleDateTime::GetCurrentTime())
	, m_date2(COleDateTime::GetCurrentTime())
	, m_stuydname(_T(""))
	//, m_series(_T(""))
	, m_series(_T(""))
{

	m_total=0;

	m_patientinfor=0;

}

CFilterSetting::~CFilterSetting()
{
	if (m_patientinfor)
	{
		delete []m_patientinfor;
		m_patientinfor=0;
	}

}

void CFilterSetting::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_CBString(pDX, IDC_COMBO1, m_name1);
	/*DDX_CBString(pDX, IDC_COMBO2, m_name2);*/
		DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER1, m_date1);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER2, m_date2);
	DDX_CBString(pDX, IDC_COMBO3, m_stuydname);
	//DDX_CBString(pDX, IDC_COMBO4, m_series);
	DDX_Control(pDX, IDC_COMBO3, m_combostudy);
	DDX_Control(pDX, IDC_EDIT1, m_seriesbox);
	DDX_Text(pDX, IDC_EDIT1, m_series);
	DDX_Control(pDX, IDC_COMBO1, m_namebox);
}


BEGIN_MESSAGE_MAP(CFilterSetting, CDialog)
	ON_BN_CLICKED(IDOK, &CFilterSetting::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CFilterSetting::OnBnClickedCancel)
END_MESSAGE_MAP()


// CFilterSetting message handlers

void CFilterSetting::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	OnOK();
}

void CFilterSetting::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}

BOOL CFilterSetting::OnInitDialog()
{
	CDialog::OnInitDialog();


	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);


	ReadAllFromDatabase();

	UpdateData(TRUE);

	CString *PatientName, *PatientID;
	
	

	PatientID=new CString[m_total];
	PatientName=new CString[m_total];

	//get name,id from database
	PatientID=ReturnIDPatient();		
	PatientName=ReturnNamePatient(PatientID);

	//write into tree

	int countID=0;
	for (int i=0;i<m_total;i++)
	{
		if (PatientName[i]!="")
		{
			countID++;
		}
	}


	if(countID>10)
	{
		m_namebox.SetDroppedWidth(40);
	}
	else m_namebox.SetDroppedWidth(20);

	for (int i=0;i<countID;i++)
	{

		m_namebox.AddString(PatientName[i]);

	}

	m_namebox.AddString(_T(""));

	delete []PatientName;
	delete []PatientID;


	//add for study name
	
	m_combostudy.SetDroppedWidth(3);
	m_combostudy.AddString(_T("Thyroid Study"));
	m_combostudy.AddString(_T("Breast Study"));
	m_combostudy.AddString(_T("Joint Study"));
	m_combostudy.AddString(_T(""));

	

	m_seriesbox.SetWindowText(_T("0"));
	
	UpdateData(FALSE);

	

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CFilterSetting::ReadAllFromDatabase()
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

	if (m_total>0)
	{
		m_patientinfor=new Paient_Struct[m_total];

	}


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
CString* CFilterSetting::ReturnIDPatient()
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

CString* CFilterSetting::ReturnNamePatient(CString *id)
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
