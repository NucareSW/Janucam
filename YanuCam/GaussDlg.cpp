// GaussDlg.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "GaussDlg.h"


// CGaussDlg dialog

IMPLEMENT_DYNAMIC(CGaussDlg, CDialog)

CGaussDlg::CGaussDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGaussDlg::IDD, pParent)
{
	m_sigma=0;


}

CGaussDlg::~CGaussDlg()
{
}

void CGaussDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_sigma);
	
}


BEGIN_MESSAGE_MAP(CGaussDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CGaussDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CGaussDlg message handlers
BOOL CGaussDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);
	return TRUE;
}
void  CGaussDlg::OnBnClickedOk()
{
	//UpdateData(FALSE);
	UpdateData(TRUE);
	if (m_sigma<NoMaxWndSmoo)
	{
		if (m_sigma>0)
		{
			OnOK();
		}
		else MessageBox(_T("please set up sigma"),"Notification",MB_OK);
	}
	else MessageBox(_T("Please choose small window size"),"Notification",MB_OK);
	
}