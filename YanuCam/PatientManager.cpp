// PatientManager.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "PatientManager.h"
#include "MainFrm.h"

// CPatientManager dialog

IMPLEMENT_DYNAMIC(CPatientManager, CDialog)

CPatientManager::CPatientManager(CWnd* pParent /*=NULL*/)
	: CDialog(CPatientManager::IDD, pParent)

{


}

CPatientManager::~CPatientManager()
{
}

void CPatientManager::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

}


BEGIN_MESSAGE_MAP(CPatientManager, CDialog)
	ON_BN_CLICKED(IDCANCEL, &CPatientManager::OnBnClickedCancel)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CLOSE()

	ON_COMMAND(ID_EDIT_DELETE, &CPatientManager::OnEditDelete)
	ON_COMMAND(ID_EDIT_CUT, &CPatientManager::OnEditCut)
	ON_COMMAND(ID_EDIT_COPY, &CPatientManager::OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CPatientManager::OnEditPaste)
	ON_COMMAND(ID_EDIT_CORRECT, &CPatientManager::OnEditCorrect)
	ON_COMMAND(ID_PATIENT_REGISTER, &CPatientManager::OnPatientRegister)
	/*ON_COMMAND(ID_VIEW_VIEWSCHEDULER, &CPatientManager::OnViewViewscheduler)*/
	ON_COMMAND(ID_FILTER_SETFILLTER, &CPatientManager::OnFilterSetfillter)
	/*ON_COMMAND(ID_FILTER_APPLYINGFILTER, &CPatientManager::OnFilterApplyingfilter)*/
	ON_COMMAND(ID_PATIENT_REFRESH, &CPatientManager::OnPatientRefresh)
	ON_COMMAND(ID_PATIENT_CLOSEBROWSER,&CPatientManager::OnCloseBrowser)


	ON_COMMAND(ID_EDIT_CLEARSCHEDULER, &CPatientManager::OnEditClearscheduler)
	ON_COMMAND(ID_EDIT_VIEWSCHEDULEDDATE, &CPatientManager::OnEditViewscheduleddate)
END_MESSAGE_MAP()


// CPatientManager message handlers

BOOL CPatientManager::OnInitDialog()
{
	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on taskbar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);

	


	return TRUE; 
}
void CPatientManager::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	

	OnCancel();
	CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->ShowWindow(SW_RESTORE);

}

int CPatientManager::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	GetClientRect(&m_MainRect);
	// TODO:  Add your specialized creation code here
	m_ctrl_cwnd.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,m_MainRect,this,1001); //size max of image is 256*256
	m_ctrl_cwnd.RedrawWindow();

	return 0;
}

void CPatientManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	if(m_ctrl_cwnd) m_ctrl_cwnd.MoveWindow(m_MainRect);
	m_ctrl_cwnd.RedrawWindow();

	// TODO: Add your message handler code here
}


void CPatientManager::OnEditDelete()
{
	// TODO: Add your command handler code here
	int m_ck=MessageBox("Do you really want to delete information and all images of patient?", "Confirmation", 
		MB_ICONWARNING|MB_OKCANCEL);
	//return 1: OK, reture 2: cancel

	if (m_ck==1)
	{
		m_ctrl_cwnd.OnEditDelete();
	}
}

void CPatientManager::OnEditCut()
{
	// TODO: Add your command handler code here
	m_ctrl_cwnd.OnEditCut();
}

void CPatientManager::OnEditCopy()
{
	m_ctrl_cwnd.OnEditCopy();;
}

void CPatientManager::OnEditPaste()
{
	// TODO: Add your command handler code here
	m_ctrl_cwnd.OnEditPaste();;
}

void CPatientManager::OnEditCorrect()
{
	m_ctrl_cwnd.OnEditCorrect();

}

void CPatientManager::OnPatientRegister()
{
	// TODO: Add your command handler code here
	m_ctrl_cwnd.OnPatientRegister();
}

// void CPatientManager::OnViewViewscheduler()
// {
// 	// TODO: Add your command handler code here
// 	m_ctrl_cwnd.OnViewViewscheduler();
// 
// }
void CPatientManager::OnFilterSetfillter()
{
	m_ctrl_cwnd.OnFilterSetfillter();
}

// void CPatientManager::OnFilterApplyingfilter()
// {
// 	// TODO: Add your command handler code here
// 	m_ctrl_cwnd.OnFilterApplyingfilter();
// }

void CPatientManager::OnPatientRefresh()
{
	m_ctrl_cwnd.RedrawDB();
}
void CPatientManager::OnCloseBrowser()
{
	OnCancel();
	CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->ShowWindow(SW_RESTORE);

}

void CPatientManager::OnEditClearscheduler()
{
	// TODO: Add your command handler code here



		m_ctrl_cwnd.ClearSchedule();

	
}

void CPatientManager::OnEditViewscheduleddate()
{
	// TODO: Add your command handler code here

	m_ctrl_cwnd.OnViewViewscheduler();
}

