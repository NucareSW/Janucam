#pragma once
// CThyroidInfor dialog

class CThyroidInfor : public CWnd
{
	DECLARE_DYNAMIC(CThyroidInfor)

public:
	CThyroidInfor();   // standard constructor
	virtual ~CThyroidInfor();

// Dialog Data
	//enum { IDD = IDD_THYROID_INFOR_TAB };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

	CRect m_MainRect;

	LPSTREAM m_img_bg;
	LPSTREAM m_img_infor_bg1;
	LPSTREAM m_img_infor_bg2;
	LPSTREAM m_img_infor_bg3;
	LPSTREAM m_img_film;
	LPSTREAM m_img_person;
	LPSTREAM m_img_folder;
	LPSTREAM m_img_top_line;

	CRect tempRect;
public:
	void set_tempRect(CRect rect){ tempRect = rect; };
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);
	afx_msg void OnSize(UINT nType, int cx, int cy);

// 	BOOL SBitDraw(CDC *pDC,UINT nIDResource,CRect rectclient);
	CString m_id,m_name,m_studyname,m_series,m_studydate,m_dob;
	CString DirDB;
	CString Diredit;


	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();


	SH_Btn m_btn_edit;
	SH_Btn m_btn_save;
	SH_Btn m_btn_db;
	SH_Btn m_btn_img;
	

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};
