// AddCamPre.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "AddCamPre.h"


// CAddCamPre dialog

IMPLEMENT_DYNAMIC(CAddCamPre, CDialog)

CAddCamPre::CAddCamPre(CWnd* pParent /*=NULL*/)
	: CDialog(CAddCamPre::IDD, pParent)
{

}

CAddCamPre::~CAddCamPre()
{
	DestroyWindow();
}

void CAddCamPre::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_edit1);	
	DDX_Control(pDX, IDC_EDIT4, m_edit4);
	DDX_Control(pDX, IDC_EDIT_PEAK1, m_edit_peak1);


}


BEGIN_MESSAGE_MAP(CAddCamPre, CDialog)
	ON_BN_CLICKED(IDOK,&CAddCamPre::OK1)
	ON_BN_CLICKED(IDCANCEL,&CAddCamPre::Exit1)
END_MESSAGE_MAP()


// CAddCamPre message handlers

BOOL CAddCamPre::OnInitDialog()
{
	CDialog::OnInitDialog();

	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
void CAddCamPre::OK1()
{
	CString m_str1,m_str2,m_str3;

	m_edit1.GetWindowText(m_str1);
	m_edit_peak1.GetWindowText(m_str2);
	m_edit4.GetWindowText(m_str3);

	if(m_str1!=""&&m_str2!=""&&m_str3!=""&&m_str3!="0")
	{	
		UpdateData(TRUE);
		BOOL TestID;
		TestID=TRUE;
		//open database
		/**start*********************************************************************/	
		OpenDB();
		/**end*********************************************************************/

		//check Name of preset camera exits in database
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

			if ((StrCmp(pre_temp,m_str1)==0))
			{
				TestID=FALSE;
			}

			rs.MoveNext();
		}
		rs.Close();
		db.Close();

		/************************************************************************/

		//saving database

		if (m_str1!="")
		{
			if (TestID==FALSE)
			{
				MessageBox(_T("Isotope is aready used.\n Please put again."), "Notification",
					MB_ICONERROR | MB_OK);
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
 					rs.Open(CRecordset::dynaset,"SELECT * FROM Isotope1");
 				}
 				catch (CMemoryException* e)
 				{
 					e->ReportError();
 				}
 
  				CString query;
  				query.Format("Insert into Isotope1(prename1,en1,width1) Values('%s','%s','%s')",
  					m_str1,m_str2,m_str3);
   
 				db.ExecuteSQL(query);
 				rs.Close();
 				db.Close();
 
 				UpdateData(FALSE);
 
 				OnOK();

			}


		}
	}
	else MessageBox("Please fill in information to boxes");


}
void CAddCamPre::Exit1()
{
	OnCancel();
}