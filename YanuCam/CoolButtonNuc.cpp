#include "StdAfx.h"
#include "CoolButtonNuc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CCoolButtonNuc::CCoolButtonNuc(void)
{
	bHighlight = bLBtnDown = false;
	hHand = AfxGetApp()->LoadCursor(IDC_HANDCUR);
	textclr=RGB(255,255,255);
	borderclr=RGB(0,0,255);
}

CCoolButtonNuc::~CCoolButtonNuc(void)
{
	if (fUnderline.GetSafeHandle()) fUnderline.DeleteObject();
}
BEGIN_MESSAGE_MAP(CCoolButtonNuc, CButton)
	//{{AFX_MSG_MAP(CCoolButtonNuc)
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_TIMER()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCoolButtonNuc message handlers

void CCoolButtonNuc::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{

	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);

	CRect rect(lpDrawItemStruct->rcItem);

	int iObk = pDC->SetBkMode(TRANSPARENT);

	UINT state = lpDrawItemStruct->itemState;

	CFont * pOldFont = NULL;

	int iYOffset = 0, iXOffset = 0;

	CString strText;
	GetWindowText(strText);

	rect.top  += iYOffset;
	rect.left += iXOffset;


	if (state & ODS_DISABLED)
	{		
		CBrush grayBrush;
		grayBrush.CreateSolidBrush (textclr);
		//grayBrush.CreateSolidBrush (GetSysColor (oc));
		CSize sz = pDC->GetTextExtent(strText);
		int x = rect.left + (rect.Width() - sz.cx)/2;
		int y = rect.top + (rect.Height() - sz.cy)/2;

		rect.top  += 2;
		rect.left += 2;
		pDC->SetTextColor(textclr);
		pDC->DrawText(strText, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		rect.top  -= 2;
		rect.left -= 2;
		pDC->SetTextColor(textclr);
		pDC->DrawText(strText, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}
	else
	{
		if (bHighlight)
		{

			CDC dc;

			dc.Attach(lpDrawItemStruct ->hDC);
			RECT rect1;
			rect1= lpDrawItemStruct ->rcItem;

			dc.FillSolidRect(&rect1,borderclr);
			dc.Detach();
			
			pDC->SetTextColor(textclr);

		}
		else pDC->SetTextColor(GetSysColor(COLOR_BTNTEXT));

		pDC->DrawText(strText, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		if (pOldFont) pDC->SelectObject(pOldFont);
	}


	
}

void CCoolButtonNuc::OnMouseMove(UINT nFlags, CPoint point) 
{
	SetTimer(1,10,NULL);
	
	CButton::OnMouseMove(nFlags, point);
}

BOOL CCoolButtonNuc::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	if (bHighlight) 
	{
		::SetCursor(hHand);
		return true;
	}

	return CButton::OnSetCursor(pWnd, nHitTest, message);
	
}

void CCoolButtonNuc::OnTimer(UINT nIDEvent) 
{
	static bool pPainted = false;	
	POINT pt;	
	GetCursorPos(&pt);	
	CRect rect;
	GetWindowRect (rect);	
	if (bLBtnDown)	
	{		
		KillTimer (1);
		if (pPainted) InvalidateRect (NULL);		
		pPainted = FALSE;		
		return;	
	}

	if (!rect.PtInRect (pt))	
	{		
		bHighlight = false;
		KillTimer (1);

		if (pPainted)			
			InvalidateRect(NULL);

		pPainted = false;
		return;	
	}
	else
	{
		bHighlight = true;
		if (!pPainted)
		{
			pPainted = true;
			InvalidateRect(NULL);
		}
	}

	CButton::OnTimer(nIDEvent);
	
}

void CCoolButtonNuc::OnLButtonUp(UINT nFlags, CPoint point) 
{
	bLBtnDown = false;
	if (bHighlight)	
	{
		bHighlight = false;
		InvalidateRect(NULL);
	}
	CButton::OnLButtonUp(nFlags, point);
}

void CCoolButtonNuc::OnLButtonDown(UINT nFlags, CPoint point) 
{
	bLBtnDown = true;
	CButton::OnLButtonDown(nFlags, point);
}

int CCoolButtonNuc::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CButton::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	CFont * pFont = GetFont();
	ASSERT(pFont);

	LOGFONT lf;
	pFont->GetLogFont(&lf);
	lf.lfUnderline = TRUE;

	fUnderline.CreateFontIndirect(&lf);

	return 0;
}

BOOL CCoolButtonNuc::PreCreateWindow(CREATESTRUCT& cs) 
{
	cs.style |= BS_OWNERDRAW;
	return CButton::PreCreateWindow(cs);
}

BOOL CCoolButtonNuc::OnEraseBkgnd(CDC* pDC) 
{
	COLORREF cr = GetSysColor(COLOR_3DFACE);
	int r = GetRValue(cr);
	int g = GetGValue(cr);
	int b = GetBValue(cr);
	if (r > 1) r -= 2;
	if (g > 1) g -= 2;
	if (r < 3 && g < 3 && b < 253) b += 2;
	COLORREF cr1 = RGB(r,g,b);
	CRect rc;
	GetClientRect(rc);
	pDC->FillSolidRect(rc, cr1);
	
	return true;
}
BOOL CCoolButtonNuc::Create( LPCTSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID )   
{
	dwStyle |= BS_OWNERDRAW; // Enforce   
	//pParentWnd = pParentWnd;   
	return CButton::Create(lpszCaption, dwStyle, rect, pParentWnd, nID );
}
void CCoolButtonNuc::PreSubclassWindow()
{
	ModifyStyle(0, BS_OWNERDRAW); // Enforce   
 
	// TODO: Add your specialized code here and/or call the base class

	CButton::PreSubclassWindow();
}
