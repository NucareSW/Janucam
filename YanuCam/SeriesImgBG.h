#pragma once
#include "Selectimg.h"
#include "FrameSeries.h"

// CSeriesImgBG

class CSeriesImgBG : public CWnd
{
	DECLARE_DYNAMIC(CSeriesImgBG)

public:
	CSeriesImgBG();
	virtual ~CSeriesImgBG();

protected:
	virtual void DoDataExchange(CDataExchange* pDX); 
	DECLARE_MESSAGE_MAP()



public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMove(int x, int y);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	CRect m_MainRect;
	CRect tempRect;


	CFrameSeries m_Frm_series_wnd;
	CSelectimg m_select_cwnd;
	

};


