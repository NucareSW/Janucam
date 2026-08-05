#pragma once
#include "afxwin.h"


// CNewPatient dialog

class CNewPatient : public CDialog
{
	DECLARE_DYNAMIC(CNewPatient)

public:
	CNewPatient(CWnd* pParent = NULL);   // standard constructor
	virtual ~CNewPatient();

// Dialog Data
	enum { IDD = IDD_PATIENT_NEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()


public:
	CString m_name;
	CString m_id;
	CComboBox m_combostudy;	
	CString m_studyname;	
	CComboBox m_combodb;
	CString m_db;


	virtual BOOL OnInitDialog();

	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	COleDateTime m_dob;
	COleDateTime m_date;
	int m_series;
	CButtonNC selbtn,exitbtn;
	COLORREF clrBg;
	BOOL First;


	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);


	int m_maleck;
	int m_femaleck;
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	CButton m_maleck1;
	CButton m_femaleck2;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};
