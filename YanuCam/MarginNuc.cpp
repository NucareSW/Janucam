// MarginNuc.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "MarginNuc.h"


// CMarginNuc dialog
// CMarginNuc dialog

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// CMarginNuc dialog

IMPLEMENT_DYNAMIC(CMarginNuc, CDialog)

CMarginNuc::CMarginNuc(CWnd* pParent /*=NULL*/)
: CDialog(CMarginNuc::IDD, pParent)
{

	iDown = 10;
	iDx = 10;
	iSx = 10;
	iUp = 10;
	clrBg=RGB(255,255,255);
}

CMarginNuc::~CMarginNuc()
{
}

void CMarginNuc::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_ED_MMDOWN, iDown);
	DDV_MinMaxInt(pDX, iDown, 0, 300);
	DDX_Text(pDX, IDC_ED_MMDX, iDx);
	DDV_MinMaxInt(pDX, iDx, 0, 300);
	DDX_Text(pDX, IDC_ED_MMSX, iSx);
	DDV_MinMaxInt(pDX, iSx, 0, 300);
	DDX_Text(pDX, IDC_ED_MMUP, iUp);

}


BEGIN_MESSAGE_MAP(CMarginNuc, CDialog)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CMarginNuc::OnOk)
END_MESSAGE_MAP()

void CMarginNuc::Update()
{
	UpdateData();
}

// CMarginNuc message handlers

BOOL CMarginNuc::OnEraseBkgnd(CDC* pDC)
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

HBRUSH CMarginNuc::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID()==IDC_STATIC/*||pWnd->GetDlgCtrlID()==IDC_ED_MMDOWN||pWnd->GetDlgCtrlID()==IDC_ED_MMDX||pWnd->GetDlgCtrlID()==IDC_ED_MMSX||pWnd->GetDlgCtrlID()==IDC_ED_MMUP*/)
	{
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	return hbr;

}

void CMarginNuc::OnOk()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	FILE *f;
	f=fopen(_T("Margin.txt"),"w");
	fprintf(f,"%d\n",iUp);
	fprintf(f,"%d\n",iDx);
	fprintf(f,"%d\n",iDown);
	fprintf(f,"%d\n",iSx);
	fclose(f);

	OnOK();
}
