#pragma once


// CThyriodAna dialog

class CThyroidAna : public CWnd
{
	DECLARE_DYNAMIC(CThyroidAna)

public:
	CThyroidAna();   // standard constructor
	virtual ~CThyroidAna();

// Dialog Data
	enum { IDD = IDD_THYROID_ANA_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

	CRect m_MainRect;
	CRect tempRect;

	LPSTREAM m_img_TopLine;
	LPSTREAM m_img_GrayIcon;
	LPSTREAM m_img_ZoomIcon;

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMove(int x, int y);
	void Draw_box(Graphics *G, CRect Rect);


	int yoffset;
	CScrollBar m_sb;
	SCROLLINFO m_siVert;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	CAnaROI ROIAna;


	SH_Btn m_btn_start;
	SH_Btn m_btn_pause;
	SH_Btn m_btn_done;
	SH_Btn m_zoom_in,m_zoom_out,m_zoom_ctrl;

	SH_Btn m_btn_rotate;

	SH_Btn m_gray_in, m_gray_out,m_gray_ctrl;
	SH_Btn m_btn_rect,m_btn_cir;
	SH_Btn m_btn_polystart,m_btn_polyend;

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	
	long int BmpBufferSize;
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

	int ReIndexImg(CPoint p1);
	CPoint *PosImg;
	
	COLORREF crSelectImg,crUnselectImg;

	void DrawLine1(CDC *pDC,CPoint p1, CPoint p2);
	

	int nCols;
	int nRows;
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint ptMousePos);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	CPoint RClckPoint;

	void LoadDICOM(int index);

	char **pData;
	char *pDataTemp;//save temporary for changing gray scale

	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	int nFrame;
	CString RatFrame;

	//CEdit FrameSttic;
	CRect m_rect_percnt;
	CRect m_rect_plan;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	 CFont m_Font;
		
	 afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	 int CurrFrame;
	 int SamPerPix,BitAlocate;
	 int nFrameSize;
	 int nBytesP;
	 long nLength;

	static UINT PlayFrame(LPVOID pParam);

	BOOL START_FLG,STOP_FLG,RESET_FLG;
	BOOL AnROIFLG;
	int Percnt;
	CString PerCap;
	BOOL Mou_Drag_Zoo_Ctrl,Mou_Drag_Gray_Ctrl;
	CPoint Drag_Pt;
	BOOL FirstReadImg;
	CRect m_RectDicom;
	
	int GrayIndx;
	int AngRota;

	//void PlayFrame1(CBufferDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect);


	void ReadDICOM();

	BOOL LBtnFlg;
	int ImgSign;

	int MaxZoo,MinZoo;
	int size_x,size_y;

	CROIGrph ROIGrph;

	int SearchImgID(CString id);
	CString *Dirimg;
	int nImg;

	CRect rect;
	void ReadDICOMTemp(int index);

	BOOL First_Snake;		
	afx_msg void OnTimer(UINT_PTR nIDEvent);

};
