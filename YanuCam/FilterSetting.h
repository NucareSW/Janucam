#pragma once
#include "afxwin.h"


// CFilterSetting dialog

class CFilterSetting : public CDialog
{
	DECLARE_DYNAMIC(CFilterSetting)

public:
	CFilterSetting(CWnd* pParent = NULL);   // standard constructor
	virtual ~CFilterSetting();

// Dialog Data
	enum { IDD = IDD_FILTER_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	CString m_name1;
	//CString m_name2;
	COleDateTime m_date1;
	COleDateTime m_date2;
	CString m_stuydname;
	//CString m_series;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	CComboBox m_combostudy;


	CEdit m_seriesbox;
	CString m_series;

	void ReadAllFromDatabase();

	typedef struct PatientInfor
	{ 
		CString m_id1;
		CString m_name1;
		CString m_study1;
		CString m_date1;
		CString m_series1;
		CString m_database1;
		CString m_timesystem1;
		CString m_sex1;
		CString m_dob1;		

	}Paient_Struct;


	Paient_Struct *m_patientinfor;
	int m_total;


	CComboBox m_namebox;

	CString *ReturnIDPatient();
	CString *ReturnNamePatient(CString *id);
};
