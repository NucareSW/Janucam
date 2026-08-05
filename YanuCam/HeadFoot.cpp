// HeadFoot.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "HeadFoot.h"


// CHeadFoot dialog


IMPLEMENT_DYNAMIC(CHeadFoot, CDialog)

CHeadFoot::CHeadFoot(CWnd* pParent /*=NULL*/)
: CDialog(CHeadFoot::IDD, pParent)
{
	Fhead="Times New Roman";
	Shead="12";
	Fhead="Times New Roman";
	SFoot="12";
	FCont="Times New Roman";
	SCont="12";

	clrBg=RGB(255,255,255);
// 	csHead = "This is the Header of the file";
// 	csPage = "Page %d of %d";
// 	csFooter ="This is the Footer of the file";

	csHead = "";
	csPage = "";
	csFooter ="";

	csFtHead =AfxGetApp()->GetProfileString("Print Setting","csFtHead","Times New Roman");
	csFtFoot = AfxGetApp()->GetProfileString("Print Setting","csFtFoot","Times New Roman");
	csFtPrint = AfxGetApp()->GetProfileString("Print Setting","csFtPrint","Times New Roman");


	iFtHead = 12;
	iFtFoot = 12;
	iFtPrint =12;
}

CHeadFoot::~CHeadFoot()
{
}

void CHeadFoot::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CBSHEAD, wndCbSzHead);
	DDX_Control(pDX, IDC_CBSFOOTER, wndCbSzFooter);
	DDX_Control(pDX, IDC_CBSCORPO, wndCbSzCorpo);
	DDX_Control(pDX, IDC_CBFHEAD, wndCbHead);
	DDX_Control(pDX, IDC_CBFFOOTER, wndCbFooter);
	DDX_Control(pDX, IDC_CBFCORPO, wndCbCorpo);
	DDX_Text(pDX, IDC_EDFOOTER, csFooter);
	DDX_Text(pDX, IDC_EDHEAD, csHead);
	DDX_Text(pDX, IDC_EDPAGE, csPage);
	DDX_CBString(pDX, IDC_CBFHEAD, Fhead);
	DDX_CBString(pDX, IDC_CBSHEAD, Shead);
	DDX_CBString(pDX, IDC_CBFCORPO, FCont);
	DDX_CBString(pDX, IDC_CBSCORPO, SCont);
	DDX_CBString(pDX, IDC_CBFFOOTER, FFoot);
	DDX_CBString(pDX, IDC_CBSFOOTER, SFoot);
	DDX_Control(pDX, IDC_EDHEAD, m_ctrl_editheader);
	DDX_Control(pDX, IDC_EDPAGE, m_ctrl_editcontent);
	DDX_Control(pDX, IDC_EDFOOTER, m_ctrl_editfooter1);
}


BEGIN_MESSAGE_MAP(CHeadFoot, CDialog)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CHeadFoot::OnBnClickedOk)
END_MESSAGE_MAP()


// CHeadFoot message handlers

void CHeadFoot::Update()
{
	UpdateData();

	wndCbHead.GetWindowText(csFtHead);
	wndCbFooter.GetWindowText(csFtFoot);
	wndCbCorpo.GetWindowText(csFtPrint);
	CString cs;
	wndCbSzHead.GetWindowText(cs);
	iFtHead = atoi(cs);
	wndCbSzCorpo.GetWindowText(cs);
	iFtPrint = atoi(cs);
	wndCbSzFooter.GetWindowText(cs);
	iFtFoot = atoi(cs);


}

BOOL CHeadFoot::OnInitDialog() 
{

	CDialog::OnInitDialog();


	CString str_headfoot[12];

	char* str1=new char[1000];	
	FILE *f1;
	f1=fopen(_T("HeadFont.txt"),"r");
	int count=0;

	while(fgets(str1,1000,f1))
	{
		CString tmp=CString(str1);

		str_headfoot[count]=tmp.Left(tmp.GetLength()-1);
		count=count+1;
	}

	fclose(f1);
	delete []str1;

	
	Fhead=str_headfoot[0];
	Shead=str_headfoot[1];
	csHead=str_headfoot[2];

	FCont=str_headfoot[3];
	SCont=str_headfoot[4];
	csPage=str_headfoot[5];

	FFoot=str_headfoot[6];
	SFoot=(str_headfoot[7]);
	csFooter=str_headfoot[8];


	m_ctrl_editheader.SetWindowText(csHead);

	m_ctrl_editcontent.SetWindowText(csPage);
	m_ctrl_editfooter1.SetWindowText(csFooter);



	CString cs;
	int is[11] = { 6,8,9,10,11,12,14,16,18,20,22 };
	for (int t = 0; t < 11; t++)
	{
		cs.Format("%d", is[t]);
		wndCbSzHead.AddString(cs);
		wndCbSzFooter.AddString(cs);
		wndCbSzCorpo.AddString(cs);
	}
	wndCbHead.InitFonts();
	wndCbFooter.InitFonts();
	wndCbCorpo.InitFonts();

	if (csFtHead != "") 
	{
		if (wndCbHead.SelectString(-1, csFtHead)<0)
			wndCbHead.SetCurSel(0);
	}
	if (csFtFoot != "") 
	{
		if (wndCbFooter.SelectString(-1, csFtFoot)<0)
			wndCbFooter.SetCurSel(0);
	}
	if (csFtPrint != "") 
	{
		if (wndCbCorpo.SelectString(-1, csFtPrint)<0)
			wndCbCorpo.SetCurSel(0);
	}
	wndCbSzHead.AddString(cs);
	wndCbSzFooter.AddString(cs);
	wndCbSzCorpo.AddString(cs);
	cs.Format("%d", iFtHead);
	wndCbSzHead.SetWindowText(cs);
	cs.Format("%d", iFtFoot);
	wndCbSzFooter.SetWindowText(cs);
	cs.Format("%d", iFtPrint);
	wndCbSzCorpo.SetWindowText(cs);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CHeadFoot::OnEraseBkgnd(CDC* pDC)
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

HBRUSH CHeadFoot::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==IDC_STATIC/*||pWnd->GetDlgCtrlID()==IDC_RADIO1||pWnd->GetDlgCtrlID()==IDC_RADIO2||pWnd->GetDlgCtrlID()==IDC_RADIO3*/)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	return hbr;

}

void CHeadFoot::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	FILE *f;
	f=fopen(_T("HeadFont.txt"),"w");
	fprintf(f,"%s\n",Fhead);
	fprintf(f,"%s\n",Shead);
	fprintf(f,"%s\n",csHead);
	//	fprintf(f,"%s\n",date1);
	fprintf(f,"%s\n",FCont);
	fprintf(f,"%s\n",SCont);
	fprintf(f,"%s\n",csPage);

	fprintf(f,"%s\n",FFoot);
	fprintf(f,"%s\n",SFoot);
	fprintf(f,"%s\n",csFooter);

	fclose(f);

	OnOK();
}

