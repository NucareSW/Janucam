#pragma once
#include "Det1Data.h"
#include "EnBitmap.h"
// CDet1Grph

class CDet1Grph : public CWnd
{
	DECLARE_DYNAMIC(CDet1Grph)

public:
	CDet1Grph();
	virtual ~CDet1Grph();

protected:
	DECLARE_MESSAGE_MAP()

public:

	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	CDC * pDC ;
	CRect rcWindow;
	HDC hDC;
	HBITMAP m_hMemBitmap;
	HDC m_hMemDC;
	void CreateMemResouce(void);
	COLORREF crBG;


	
	void ShowPos(HDC hDC);
	BITMAPINFOHEADER BMIH;

	void CreateBmpInit();
	//CEnBitmap m_bitmap;

	int sizeIMGX,sizeIMGY;

	CSize m_sizePrev;
	BOOL First;

	CDet1Data m_Data;
	void Calpara();
	//BYTE *CalculateImg(int sizeIMG);
	BYTE *DataImg1(int Bps,BYTE *Data);
	
	BOOL FIRST;
	BOOL First1;
};


