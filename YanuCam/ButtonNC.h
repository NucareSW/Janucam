#pragma once


// CButtonNC

class CButtonNC : public CBitmapButton
{
	DECLARE_DYNAMIC(CButtonNC)

public:
	CButtonNC();
	virtual ~CButtonNC();

// 	Bitmap* m_pBitmap1;
// 	Bitmap* m_pBitmap2;
// 	Bitmap* m_pBitmap3;

	bool Up;
	bool firstUp;

protected:
	DECLARE_MESSAGE_MAP()

	COLORREF			m_clrTrans;
	BOOL				m_bMouseHover;
	TRACKMOUSEEVENT		m_stTrackMouse;
	UINT				m_nIDBitmapResourceHover;
	CBitmap				m_cBitmapHover;

	CRect m_MainRect;
	CRect tempRect;

	bool m_IsPNG;

	LPSTREAM m_bg;
	LPSTREAM m_img_Hover;
	LPSTREAM m_img_Click;

	int Parent_bg_res;
public:

	void SetParent_bg_res(int id){ Parent_bg_res = id;};
	void PNGmode(bool using1)
	{
		m_IsPNG = using1;
	}
	void SetPNG(LPSTREAM BG, LPSTREAM Hover=0, LPSTREAM Click=0);
	virtual BOOL Create(int ResourceID, int x , int y, CWnd* pParentWnd, UINT nID);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	void SetHoverImage(int ResourceNomal);
	afx_msg void OnMouseLeave();

	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
};

class CLayoutMgr   
{   

public:   
	static VOID DrawBitmapTrans(IN OUT CDC* pDC, IN CBitmap* pcBitmap, IN int x, IN int y, IN COLORREF crMask);   

} ;  
