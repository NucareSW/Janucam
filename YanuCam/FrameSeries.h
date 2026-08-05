#pragma once


// CFrameSeries

class CFrameSeries : public CWnd
{
	DECLARE_DYNAMIC(CFrameSeries)

public:
	CFrameSeries();
	virtual ~CFrameSeries();

protected:
	DECLARE_MESSAGE_MAP()



public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);

	CRect m_MainRect;
	CRect tempRect;
	void Draw_box(Graphics *G, CRect Rect);

	CScrollBar m_sb;
	SCROLLINFO m_siVert;
	int yoffset;


	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	int ImgSelect;

	int nFrame;
	int NoColmn;
	int size_x,size_y;
	int nCols,nRows;
	int distane;

	unsigned short *pData;

	CPoint *PosImg;

	int TimeFrame;

	void CLearALL();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	int ReIndexImg(CPoint p1);
	int PreImg;
	int FrmSelect;
	BOOL LBtnFlg;
	
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	
};


