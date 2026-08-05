#pragma once


// CCompareROI1

class CCompareROI1 : public CWnd
{
	DECLARE_DYNAMIC(CCompareROI1)

public:
	CCompareROI1();
	virtual ~CCompareROI1();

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
	HFONT hFont, hOldFont;
	void DrawBG(HDC hDC);
	COLORREF crBG;
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	void DrawGraph(HDC hDC);

	//afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

	void Clear();

	unsigned short *pData,*pDatatmp,*pDatatmp1;

	int LengthFrm;
	CString TimeFrame;

	int nFrame1;
	int nCols;
	int nRows;

	CString m_acq_date;
	void PlayFrame_Float(unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int AngRota);


	CString Clrmap_mode;

	int nFrame;
	int timeFrm;


	//analysis image processing

	BOOL ROIRectFlg,ROICirFlg;
	int NoRoiRect,NoRoiCir;
	BOOL m_bIsFirst;
	CPoint m_ptTo;
	CPoint m_ptFrom;
	CPoint m_ptPre;
	CPoint m_ptStart;
	CPen PenRoi,PenPt;
	int stlLine;
	int WidLine;
	COLORREF roiclr,clrpoint;
	BOOL m_bDown,m_bMove,m_bDownMove;
	CPoint RectPtArr[16][2];
	CPoint CirPtArr[16][2];
	//int ROIsgnPeakFours;
	int RectCurrt;  //
	int CirCurrt;
	CPoint Drag_Pt;
	//CROIGrph m_ROIseries;
	BOOL ROIPolyStart;
	int NoPoly;
	int nPolyPt;
	CPoint PolyPtArr[16][20];
	int SaveNoPoly[20];
	int PolyCurrt;


	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);



	void DrawROIRect(CPoint p1, CPoint p2,int index1);
	void DrawCircle(CPoint p1, CPoint p2,int mod,int index1); 	
	int FindRectInside(CPoint pt,CPoint ArrPt[16][2],int Nopt);

	int SearchPeakPnt(CPoint pt1,CPoint pt3,CPoint pt,int Rad);
	void GetRectData(int idexrect,CPoint point);
	void GetCirData(int idexrect,CPoint point);
	BOOL CheckCirPoint(CPoint p,CPoint ptct,int ax,int by);
	void DrawLine(CPoint p1,CPoint p2,int index1);
	void GetPolyData(int idexrect,CPoint point);
	int GetMinX(CPoint pt[20],int n);
	int GetMinY(CPoint pt[20],int n);
	int GetMaxX(CPoint pt[20],int n);
	int GetMaxY(CPoint pt[20],int n);	
	//void Clear();

	void DrawData(HDC hDC);


	int Radius_Ctrl_Pt;

	int VertexPointRect(CPoint pt,CPoint pt1, CPoint pt2);

	void VertexCirCle_Rect(CPoint p1, CPoint p2);

	COLORREF Vertex_clr;
	BOOL vertex_FLg;

	void DrawXORRectangle( Graphics *grp,int X1, int Y1, int X2, int Y2 );

	int Vertex_Rect_Pre;

	int Vertex_Cir_Pre;

	int Vertex_Poly_Pre;

	void Vertex_Point(CPoint p1);

	int VertextPointPoly(CPoint *PointPolygon, CPoint pt, int N);



	COLORREF Rect_Color_DB[16];

	double Rect_Color[16];


	COLORREF Cir_Color_DB[16];

	double Cir_Color[16];

	COLORREF Poly_Color_DB[16];

	double Poly_Color[16];


	unsigned short MaxCnt_pdata;


	void GetBGCnt(CPoint point);

	BOOL Chck_Redraw_Wnd;// delete 4 points at vertex 

	afx_msg void OnContextMenu(CWnd* pWnd, CPoint ptMousePos);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	CPoint RClckPoint;

	afx_msg void OnRoiDelete();
	afx_msg void OnRoiCopy();
	afx_msg void OnRoiPaste();
	afx_msg void OnRoiSave();	

	//BOOL COPY_FLG;

	BOOL Check_Contrast; //first time when contrast images then draw polygon and change position,it appears erros
	CString DBdir;

	void Reset_ROI();

	BOOL 	Resize_Flg;
	int size_x,size_y;

	
};


