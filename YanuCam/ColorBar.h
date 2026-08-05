#pragma once


// CColorBar

class CColorBar : public CWnd
{
	DECLARE_DYNAMIC(CColorBar)

public:
	CColorBar();
	virtual ~CColorBar();

protected:
	DECLARE_MESSAGE_MAP()

public:
	void CreateMemResouce(void);
	CDC * pDC ;
	CRect rcWindow;
	HDC hDC;
	HWND hwnd;
	HBITMAP m_hMemBitmap;
	HDC m_hMemDC;	
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	
	void CColorBar::PlayColorBar(CString str);

	CString ClrMode;

};


