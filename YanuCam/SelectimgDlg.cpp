// SelectimgDlg.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "SelectimgDlg.h"


// CSelectimgDlg dialog

IMPLEMENT_DYNAMIC(CSelectimgDlg, CDialog)

CSelectimgDlg::CSelectimgDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSelectimgDlg::IDD, pParent)
{

}

CSelectimgDlg::~CSelectimgDlg()
{
}

void CSelectimgDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSelectimgDlg, CDialog)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CLOSE()	
END_MESSAGE_MAP()


// CSelectimgDlg message handlers

int CSelectimgDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	GetClientRect(&m_MainRect);
	CRect rect1;
	rect1.top=m_MainRect.top;
	rect1.right=m_MainRect.right;
	rect1.bottom=m_MainRect.bottom;
	rect1.left=m_MainRect.left;
	// TODO:  Add your specialized creation code here
	m_series_bg.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,rect1,this,1001); //size max of image is 256*256
	m_series_bg.RedrawWindow();

 	CRect rect2;	
 



	return 0;
}

void CSelectimgDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	CRect rect1;
	rect1.top=m_MainRect.top;
	rect1.right=m_MainRect.right;
	rect1.bottom=m_MainRect.bottom;
	rect1.left=m_MainRect.left;


	if(m_series_bg) m_series_bg.MoveWindow(rect1);
	m_series_bg.RedrawWindow();
 
	// TODO: Add your message handler code here
}

BOOL CSelectimgDlg::OnInitDialog()
{
	
	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CSelectimgDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
 			
	CDialog::OnClose();
}
