// IntenGraphDetail.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "IntenGraphDetail.h"


// CIntenGraphDetail dialog

IMPLEMENT_DYNAMIC(CIntenGraphDetail, CDialog)

CIntenGraphDetail::CIntenGraphDetail(CWnd* pParent /*=NULL*/)
	: CDialog(CIntenGraphDetail::IDD, pParent)
{

}

CIntenGraphDetail::~CIntenGraphDetail()
{
}

void CIntenGraphDetail::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CIntenGraphDetail, CDialog)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CLOSE()
END_MESSAGE_MAP()




// CIntenGraphDetail message handlers
int CIntenGraphDetail::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
	m_bg.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,rect1,this,1001); //size max of image is 256*256
	m_bg.RedrawWindow();

 	CRect rect2;	
	return 0;
}

void CIntenGraphDetail::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	CRect rect1;
	rect1.top=m_MainRect.top;
	rect1.right=m_MainRect.right;
	rect1.bottom=m_MainRect.bottom;
	rect1.left=m_MainRect.left;


	if(m_bg) m_bg.MoveWindow(rect1);
	m_bg.RedrawWindow(); 

	// TODO: Add your message handler code here
}

BOOL CIntenGraphDetail::OnInitDialog()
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

void CIntenGraphDetail::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	//save data
	//rect data
	FILE *f,*f1,*f2,*f3,*f4,*f5,*f6,*f7,*f8,*f9,*f10,*f11;

	float tmp=0;

	f=fopen("ROI_TotalCnt.bin","wb");
	f1=fopen("ROI_Totalpixel.bin","wb");
	f2=fopen("ROI_Max.bin","wb");
	f3=fopen("ROI_Min.bin","wb");
	f4=fopen("ROI_Avg.bin","wb");
	f5=fopen("ROI_Var.bin","wb");
	f6=fopen("ROI_Std.bin","wb");
	f7=fopen("ROI_Median.bin","wb");
	f8=fopen("ROI_Size.bin","wb");
	f9=fopen("ROI_Frame.bin","wb");
	f10=fopen("ROI_TimeFrame.bin","wb");
	f11=fopen("ROI_Type.bin","wb");

	fclose(f);
	fclose(f1);
	fclose(f2);
	fclose(f3);
	fclose(f4);
	fclose(f5);
	fclose(f6);
	fclose(f7);
	fclose(f8);
	fclose(f9);
	fclose(f10);
	fclose(f11);


	m_bg.First_Ck=TRUE;


	if(m_bg.TotalCnt_roi) 
	{
		delete [] m_bg.TotalCnt_roi;
		m_bg.TotalCnt_roi=0;
	}
	if(m_bg.Totalpixel_roi) 
	{
		delete [] m_bg.Totalpixel_roi;
		 m_bg.Totalpixel_roi=0;
	}
	if(m_bg.Max_roi)
	{
		delete [] m_bg.Max_roi;
		m_bg.Max_roi=0;

	}
	if(m_bg.Min_roi) {
		delete [] m_bg.Min_roi;
		m_bg.Min_roi=0;
	}
	if(m_bg.Avg_roi)
	{
		delete [] m_bg.Avg_roi;
		m_bg.Avg_roi=0;
	}
	if(m_bg.Var_roi) 
	{
		delete [] m_bg.Var_roi;
		m_bg.Var_roi=0;
	}

	if(m_bg.Std_roi)
	{
		delete [] m_bg.Std_roi;
		m_bg.Std_roi=0;
	}
	if(m_bg.Median_roi)
	{
		delete [] m_bg.Median_roi;
	 m_bg.Median_roi=0;
	}
	if(m_bg.Size_roi) 
	{
		delete [] m_bg.Size_roi;
		m_bg.Size_roi=0;
	}


	if(m_bg.m_data) 
	{
		delete [] m_bg.m_data;
		m_bg.m_data=0;
	}

	m_bg.RectROI_Select=FALSE;
	m_bg.CirROI_Select=FALSE;
	m_bg.PolyROI_Select=FALSE;


	m_bg.Totaltime=0;

	m_bg.dblYMax=100;

	m_bg.Title_yaxis="Counts";

	m_bg.Title_info="Graph of Total Counts- ROI";

	//m_bg.ClearAll();

 			
	CDialog::OnClose();
}
