#pragma once

// CAcqDisp dialog

class CAcqDisp : public CWnd
{
	DECLARE_DYNAMIC(CAcqDisp)

public:
	CAcqDisp();   // standard constructor
	virtual ~CAcqDisp();

// Dialog Data
	//enum { IDD = IDD_ACQ_DISPLAYTAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	CRect m_MainRect;
	CRect tempRect;

	void Draw_box(Graphics *G, CRect Rect);
	afx_msg void OnMove(int x, int y);
	void SBitDraw(CDC *pDC,CString pszPathName,CRect rectclient);


	CScrollBar m_sb;
	SCROLLINFO m_siVert;


	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	int NoColmn;
	int NoRow; 

	int yoffset;
	int nFrame;

	SH_Btn m_btn_save,m_btn_cancel;

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

	CDet1Data m_Data;
	BOOL FirstFlg;
	unsigned short *pData;
	unsigned short *pData_Orig;
	int nCols,nRows,SamPerPix,BitAlocate;
	long 	nLength;
	void ReadDICOM();
	BOOL SaveFlg;
	//void PlayFrame(CBufferDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect);

	
	
};
