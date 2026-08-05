/*
........Hung-Nucare 20.12.2012...........
This class supports to make cool button with highlight mode, color...

*/

#pragma once
#include "afxwin.h"

class CCoolButtonNuc :	public CButton
{

public:
	CCoolButtonNuc(void);
	~CCoolButtonNuc(void);

// Generated message map functions
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	CFont fUnderline;
	HCURSOR hHand;
	bool bLBtnDown;
	bool bHighlight;
	COLORREF textclr,borderclr;
	BOOL Create( LPCTSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID );

	DECLARE_MESSAGE_MAP()
protected:
	virtual void PreSubclassWindow();
};
