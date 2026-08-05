#pragma once


// CColorCtrl_Frm1

class CColorCtrl_Frm1 : public CWnd
{
	DECLARE_DYNAMIC(CColorCtrl_Frm1)

public:
	CColorCtrl_Frm1(/*vector<const CBitmap *> bitmapList, vector<const char *> stringList*/);
	virtual ~CColorCtrl_Frm1();

protected:
	virtual void DoDataExchange(CDataExchange* pDX); 
	DECLARE_MESSAGE_MAP()

public:
	CRect m_MainRect;
	CRect tempRect;
	void OnSize(UINT nType, int cx, int cy);	
	afx_msg void OnPaint();
	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMove(int x, int y);

	CBitmapPickerCombo	m_BitmapCombo;
	int	m_nBitmapChoice;

	CBitmapPickerCombo m_combox;

	double m_dis[255]; //distribution for draw 
	void CColorCtrl_Frm1::DrawGradient(CBufferDC *pDC, CRect rectClient,double highthrshd, double lowthrshd);
	afx_msg void OnCbnSelchange();


	MH_RGB m_rgb0;		
	MH_RGB m_rgb1;	

	int nCurrClr;
	CString Color_mode;

	SH_Btn m_full_min,m_full_max;
	SH_Btn m_scale_min,m_scale_max;

	//control by keyboard
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

	BOOL FullFlg_Max,FullFlg_Min,ScaledFlg_Max,ScaledFlg_Min;

	void FullCtrl(CPoint point);
	void ScaledCtrl(CPoint point);

	double min_thrshd_full,max_thrshd_full,max_thrshd_scaled,min_thrshd_scaled;

	double 	max_thrshd_scaled_pre,min_thrshd_scaled_pre;
	CRect fullrect,scaledrect;


	//int TypeParent;

};



