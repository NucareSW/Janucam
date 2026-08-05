#pragma once
#include "GuiButton.h"
#include "ButtonNC.h"

// CEditPatient dialog

class CEditPatient : public CDialog
{
	DECLARE_DYNAMIC(CEditPatient)

public:
	CEditPatient(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEditPatient();

// Dialog Data
	enum { IDD = IDD_PATIENT_EDIT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
 	CString m_name;
 	CString m_id;
	CComboBox m_combostudy;	
	CString m_studyname;	
 	CComboBox m_combodb;
 	CString m_db;
	CRect m_MainRect;

	virtual BOOL OnInitDialog();
 	COleDateTime m_dob;
 	COleDateTime m_date;
 	int m_series;


	CButtonNC selbtn,exitbtn;
	COLORREF clrBg;
	BOOL First;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	int m_maleck;
	int m_femaleck;
	CButton m_maleck1;
	CButton m_femaleck2;
};
