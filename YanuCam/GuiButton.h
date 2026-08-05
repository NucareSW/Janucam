#if !defined(AFX_GUIBUTTON_H__E7D01B1E_A7B6_4D9E_A63B_C97D8F8FC5CD__INCLUDED_)
#define AFX_GUIBUTTON_H__E7D01B1E_A7B6_4D9E_A63B_C97D8F8FC5CD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GuiButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGuiButton window

class CGuiButton : public CButton
{
	// Construction
public:
	CGuiButton();

	// Attributes
public:

protected:
	CBitmap	m_NormalBitmapDC;
	CBitmap m_DisabledBitmapDC;
	COLORREF m_TextColor;
	// Operations
public:

	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGuiButton)
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
protected:
	virtual void PreSubclassWindow();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnLButtonDown(UINT uiFlags, CPoint ptPoint);
	afx_msg void OnLButtonUp(UINT uiFlags, CPoint ptPoint);
	afx_msg void OnMouseMove(UINT uiFlags, CPoint ptPoint);

	afx_msg void OnKillFocus(CWnd* pNewWnd);

	//}}AFX_VIRTUAL

	// Implementation
public:
	void SetSkin(UINT uiNormal=0, UINT uiDisabled=0, COLORREF clrTextColor=RGB(255,255,255)); 
	virtual ~CGuiButton();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGuiButton)
	// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GUIBUTTON_H__E7D01B1E_A7B6_4D9E_A63B_C97D8F8FC5CD__INCLUDED_)
