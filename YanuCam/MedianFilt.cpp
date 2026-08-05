// MedianFilt.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "MedianFilt.h"


// CMedianFilt dialog

IMPLEMENT_DYNAMIC(CMedianFilt, CDialog)

CMedianFilt::CMedianFilt(CWnd* pParent /*=NULL*/)
	: CDialog(CMedianFilt::IDD, pParent)
{
		m_windown=0;
}

CMedianFilt::~CMedianFilt()
{
}

void CMedianFilt::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_windown);
}


BEGIN_MESSAGE_MAP(CMedianFilt, CDialog)
	ON_BN_CLICKED(IDOK, &CMedianFilt::OnBnClickedOk)
END_MESSAGE_MAP()


// CMedianFilt message handlers

BOOL CMedianFilt::OnInitDialog()
{
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);
	return TRUE;
}
void  CMedianFilt::OnBnClickedOk()
{
	//UpdateData(FALSE);
	UpdateData(TRUE);
	if (m_windown<NoMaxWndSmoo)
	{
		if (m_windown>1&&(m_windown%2)!=0)
		{
			OnOK();
		}
		else MessageBox(_T("Please make sure that Window size is odd number and greater than 1"),"Notification",MB_OK);
	}
	
	else MessageBox(_T("Please choose small window size"),"Notification",MB_OK);

}