#pragma once
/***********************************
	Hung..3.1.2013
***********************************/

// CButtonPNG


class CButtonPNG : public CBitmapButton
{
	DECLARE_DYNAMIC(CButtonPNG)

public:
	CButtonPNG();
	virtual ~CButtonPNG();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual BOOL Create(int BgResourceID, LPCTSTR lpszWindowName, DWORD dwStyle,  CRect rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext=NULL);
	LPSTREAM pStream;
	CRect m_MainRect;
	ULONG_PTR m_gdiplusToken;
	LPSTREAM pStream_Hover;

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);

	void SetHoverImage(int Png_Resource_ID);
	bool Up;
	TRACKMOUSEEVENT		m_stTrackMouse;
	BOOL				m_bMouseHover;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);


	afx_msg void OnBnClicked();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};


