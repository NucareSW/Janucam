#pragma once


// CDisSeriImgGrph

class CDisSeriImgGrph : public CWnd
{
	DECLARE_DYNAMIC(CDisSeriImgGrph)

public:
	CDisSeriImgGrph();
	virtual ~CDisSeriImgGrph();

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

	int nImg;
	int NoColmn;

	BOOL FirstReadImg;
	//void ReadDICOM();
	int nCols,nRows,nFrame,timeFrm;


	unsigned short **pData;

	unsigned short *pDataTemp;//save temporary for changing gray scale
	unsigned short *pDataTemp1;//save temporary for changing gray scale


	CString *Dirimg;
	int SearchImgID();
	//void PlayFrame1(CBufferDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect);

	int  nBytesP;

	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	
	int ImgSelect;
	int ReIndexImg(CPoint p1);
	CPoint *PosImg;
	int size_x,size_y;
	

	BOOL LBtnFlg;
	BOOL AnROIFLG;
	int nFrameSize;
	long nLength;
	int PreImg;
	float avg_img;
	int *NoFrmArr;
	int *MaxCnt;
	int *TimeFramArr;
	int nMaxCnt;

	unsigned short MaxCnt_pdata,MaxCnt_pDataTemp, MinCnt_pdata;
	int TotalPixel;
	int Min_contrast,Max_contrast;
	
	int MaxFrm;
	//char* COVERTINTOCHAR(char *pData_Out,char *pData_tmp,long Length,int index1);

	void CLearALL();


	void ReadDICOM_FLoat();
	

};
