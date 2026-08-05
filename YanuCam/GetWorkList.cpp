// GetWorkList.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "GetWorkList.h"


// CGetWorkList dialog

IMPLEMENT_DYNAMIC(CGetWorkList, CDialog)

CGetWorkList::CGetWorkList(CWnd* pParent /*=NULL*/)
	: CDialog(CGetWorkList::IDD, pParent)
	, m_date(COleDateTime::GetCurrentTime())
{

}

CGetWorkList::~CGetWorkList()
{
}

void CGetWorkList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER1, m_date);
}


BEGIN_MESSAGE_MAP(CGetWorkList, CDialog)
	ON_BN_CLICKED(IDOK, &CGetWorkList::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CGetWorkList::OnBnClickedCancel)
END_MESSAGE_MAP()


// CGetWorkList message handlers

BOOL CGetWorkList::OnInitDialog()
{
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);


	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
void CGetWorkList::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CString date1=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);
	OnOK();
}

void CGetWorkList::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}
