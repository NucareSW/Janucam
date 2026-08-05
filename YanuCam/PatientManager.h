#pragma once
#include "PatientCtrl.h"
//#include "WndResizer.h"

// CPatientManager dialog

class CPatientManager : public CDialog
{
	DECLARE_DYNAMIC(CPatientManager)

public:
	CPatientManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPatientManager();

// Dialog Data
	enum { IDD = IDD_PATIENT_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCancel();
	
	CPatientCtrl m_ctrl_cwnd;
	CRect m_MainRect;
	CRect tempRect;


	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	afx_msg void OnEditDelete();
	afx_msg void OnEditCut();
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnEditCorrect();

	afx_msg void OnPatientRegister();
	//afx_msg void OnViewViewscheduler();
	afx_msg void OnFilterSetfillter();
	/*afx_msg void OnFilterApplyingfilter();*/
	afx_msg void OnPatientRefresh();
	afx_msg void OnCloseBrowser();

	


	afx_msg void OnEditClearscheduler();
	afx_msg void OnEditViewscheduleddate();
};
