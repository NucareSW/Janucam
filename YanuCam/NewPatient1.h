#pragma once


// CNewPatient1 dialog

class CNewPatient1 : public CDialog
{
	DECLARE_DYNAMIC(CNewPatient1)

public:
	CNewPatient1(CWnd* pParent = NULL);   // standard constructor
	virtual ~CNewPatient1();

// Dialog Data
	enum { IDD = IDD_PATIENT_NEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
