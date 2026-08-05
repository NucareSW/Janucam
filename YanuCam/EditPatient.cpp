// EditPatient.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "EditPatient.h"

// CEditPatient dialog

IMPLEMENT_DYNAMIC(CEditPatient, CDialog)

CEditPatient::CEditPatient(CWnd* pParent /*=NULL*/)
	: CDialog(CEditPatient::IDD, pParent)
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

CEditPatient::~CEditPatient()
{
}

void CEditPatient::DoDataExchange(CDataExchange* pDX)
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


BEGIN_MESSAGE_MAP(CEditPatient, CDialog)
	ON_BN_CLICKED(1000, &CEditPatient::OnBnClickedOk)
	ON_BN_CLICKED(1001, &CEditPatient::OnBnClickedCancel)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CEditPatient message handlers

void CEditPatient::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here

 	CDatabase db;
 	CRecordset rs(&db);

	CString m_strdob,m_strdate,m_strtime;
	m_strdob=m_dob.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);
	m_strtime=m_date.Format(_T("%H:%M:%S"));
	m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

	CString timedatesys=m_strtime+"-"+m_strdate;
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


	db.OpenEx(_T("DSN=TESTDB"));
	CString query;
	query.Format("UPDATE PatientList SET PatientName1='%s',Study1='%s',Date1='%s',Series1='%d',Database1='%s',timesystem1='%s',dob1='%s' WHERE PatientID1='%s'",m_name,m_studyname,m_strdate,m_series,m_db,timedatesys,m_strdob,m_id);
	
	db.ExecuteSQL(query);
	
	rs.Close();
	db.Close();
	
	OnOK();
}

void CEditPatient::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}

 BOOL CEditPatient::OnInitDialog()
 {
	CDialog::OnInitDialog();
	if (First==TRUE)
	{

		//add for study name
		m_combostudy.SetDroppedWidth(3);
		m_combostudy.AddString(_T("Thyroid Study"));
		m_combostudy.AddString(_T("Breast Study"));
		m_combostudy.AddString(_T("Joint Study"));


		//add for database
		m_combodb.SetDroppedWidth(5);
		m_combodb.AddString("Database Local");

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
		m_series=atoi(str[4]);
		m_date.ParseDateTime(str[3],VAR_DATEVALUEONLY);
		m_dob.ParseDateTime(str[5],VAR_DATEVALUEONLY);
		m_db=str[6];

		delete []str;
// 
// 		m_name=pDlg->m_name;
// 		m_id=pDlg->m_id;
// 		m_series=atoi(pDlg->m_series);
// 		m_db=pDlg->m_dblocal;
// 		m_studyname=pDlg->m_study;
// 		m_date.ParseDateTime(pDlg->m_studydate,VAR_DATEVALUEONLY);
// 		m_dob.ParseDateTime(pDlg->m_dob,VAR_DATEVALUEONLY);
// 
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


	UpdateData(FALSE);
	return TRUE;
 }

 HBRUSH CEditPatient::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
 {
	 HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==IDC_STATIC||pWnd->GetDlgCtrlID()==IDC_RADIO1||pWnd->GetDlgCtrlID()==IDC_RADIO2)
	 {
		 pDC->SetBkMode(TRANSPARENT);
		 return (HBRUSH)GetStockObject(NULL_BRUSH);
	 }
	 return hbr;

 }

 BOOL CEditPatient::OnEraseBkgnd(CDC* pDC)
 {

	 CRect rect;
	 GetClientRect(&rect);
	 CBrush myBrush(clrBg); // Solid RED for instance
	 CBrush *pOld = pDC->SelectObject(&myBrush);
	 BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	 pDC->SelectObject(pOld); // Have to restore old brush
	 return true;

 }

 void CEditPatient::OnPaint()
 {
	 CBufferDC dc(this); // device context for painting

	 Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	 Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	 //_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	 //_G->SetTextRenderingHint((TextRenderingHint)4); //안티알리아싱
	 //SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);

	 //-------------------------------------------------------------------------------------
	 
	 //_G->FillRectangle(&SolidBrush(Color(50,50,50)),0,0,m_MainRect.Width(),m_MainRect.Height());
	 //-------------------------------------------------------------------------------------
	 Graphics G(dc.GetSafeHdc()); //진짜 Draw
	 G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	 //insert button	
 }

 void CEditPatient::OnSize(UINT nType, int cx, int cy)
 {
	 CDialog::OnSize(nType, cx, cy);

	 GetClientRect(&m_MainRect);
	 // TODO: Add your message handler code here
 }
