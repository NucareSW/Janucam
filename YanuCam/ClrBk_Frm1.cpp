// ClrBk_Frm1.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ClrBk_Frm1.h"


// CClrBk_Frm1_Frm1


IMPLEMENT_DYNAMIC(CClrBk_Frm1, CDialog)

CClrBk_Frm1::CClrBk_Frm1(CWnd* pParent /*=NULL*/)
: CDialog(CClrBk_Frm1::IDD, pParent)
{
	m_pParent = pParent;	
	for (int i=0;i<255;i++)
	{
		m_dis[i]=0;
	}
	// 	TypeParent=-1;
	// 
	// 	FILE *f;
	// 	char* str=new char[100];
	// 	CString str1;
	// 	f=fopen("ParentofTheshold.txt","r");
	// 	fscanf(f,"%s",str);
	// 	str1=CString(str);
	// 	TypeParent=atoi(str1);
	// 	fclose(f);
	// 
	// 	delete []str;

}

CClrBk_Frm1::~CClrBk_Frm1()
{
}

void CClrBk_Frm1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CClrBk_Frm1, CDialog)
	ON_WM_SIZE()
	ON_WM_CREATE()
END_MESSAGE_MAP()


// CClrBk_Frm1 message handlers
BOOL CClrBk_Frm1::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here
	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);


	//create dialog
	//clr_wnd.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(0,0,0,0),this,1001); //size max of image is 256*256
	//clr_wnd.RedrawWindow();


	return TRUE;  // return TRUE unless you set the focus to a control

}
void CClrBk_Frm1::PostNcDestroy()
{
	//if (TypeParent==0)
// 	{
// 		CDialog::PostNcDestroy();
// 		if(m_pParent)
// 		{		
// 			((CThyroidAna1*)m_pParent)->m_pmodeless = NULL;		
// 
// 		}
// 		delete this;
// 	}
 	//if (TypeParent==1)
 	{
 		CDialog::PostNcDestroy();
 		if(m_pParent)
 		{		
 			((CImgAnaDetailBG*)m_pParent)->m_pmodeless = NULL;		
 
 		}
 		delete this;
 	}
	// 	if (TypeParent==2)
	// 	{
	// 		CDialog::PostNcDestroy();
	// 		if(m_pParent)
	// 		{		
	// 			((CImgAnaDetailBG*)m_pParent)->m_pmodeless2 = NULL;		
	// 
	// 		}
	// 		delete this;
	// 	}

}

void CClrBk_Frm1::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	DestroyWindow();
	//CDialog::OnCancel();
}
void CClrBk_Frm1::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);

	clr_wnd.MoveWindow(m_MainRect);


	RedrawWindow();

	// TODO: Add your message handler code here
}

int CClrBk_Frm1::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;



	//if(TypeParent==0)
// 	{
// 		SetWindowText("Color and Threshold");		
// 	}

	// 	if(TypeParent==1)
	// 	{
	 		SetWindowText("Color and Threshold of Frame 1");		
	// 	}
	// 	if(TypeParent==2)
	// 	{
	// 		SetWindowText("Color and Threshold of Frame 2");			
	// 	}



	// TODO:  Add your specialized creation code here
	//create dialog
	clr_wnd.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,CRect(0,0,0,0),this,1001); //size max of image is 256*256
	clr_wnd.RedrawWindow();



	return 0;
}
