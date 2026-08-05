
// YanuCamView.h : interface of the CYanuCamView class
//

// #include "ClientSocket.h"

#pragma once
//#include "ThyroidStd.h"

#include "MainFrm.h"

const UINT ID_LIST = 999;

class CYanuCamView : public CView
{
protected: // create from serialization only
	CYanuCamView();
	DECLARE_DYNCREATE(CYanuCamView)

// Attributes
public:
	CYanuCamDoc* GetDocument() const;

// Operations
public:
	CRect m_MainRect;

	LPSTREAM m_img_bg_top;
	LPSTREAM m_img_bg_workflow;
	LPSTREAM m_img_study_title;
	LPSTREAM m_img_Search_bar;
	LPSTREAM m_img_study_last;
	LPSTREAM asd;

	SH_Btn m_btn_Search;

	SH_Btn m_btn_pati;
	SH_Btn m_btn_Refresh;
	SH_Btn m_btn_Add;
	SH_Btn m_btn_Delete;
	SH_Btn m_btn_Edit;

	SH_Btn m_btn_Thyro;
	SH_Btn m_btn_breast;
	SH_Btn m_btn_joint;



// Overrides
public:
	//CClientSocket* m_pClientSocket;
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CYanuCamView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	
// Generated message map functions
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

public:
	CSkinListCtrl m_SkinList;
	CFont font;
	CListCtrl Listctrl;
	BOOL First;
	void RedrawDB();
	int ReNoDB();
	CString ReNameFromID(CString id1);
	CString ReSeriesMax(CString idinp,CString studyinp,CString *id1,CString *se1, CString *study,int countid, int count);
	CString ReDate(CString idinp,CString seinp,CString studyinp,CString *id1,CString *date1,CString *series,CString *study,int count);



public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	
	CString m_name,m_id,m_study,m_studydate,m_series,m_dblocal,m_timedate,m_dob;

	//mouse
	afx_msg void OnLvnItemchangedList1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMRClickList1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult);

	CComboBox Combo_StudyName;
	CFont m_Font;
	//CDateTimeCtrl timectrl_stddate;
	CEdit id_edit_ctrl;
	void SearchPatientbtn(int index,CString str);
	CString ReturnStudyName(int m_number);
	

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	CString ReturnSex(CString id1);
	void ResetFile(CString FileName);
	BOOL Thyro_Flg,Breast_Flg,Joint_Flg;

// 
// 	CClientSocket m_pClientSocket1;

	void RemoveDir(CString strPath);

	SH_Btn m_btn_qc,m_btn_qc_daily;

};

#ifndef _DEBUG  // debug version in YanuCamView.cpp
inline CYanuCamDoc* CYanuCamView::GetDocument() const
   { return reinterpret_cast<CYanuCamDoc*>(m_pDocument); }
#endif

