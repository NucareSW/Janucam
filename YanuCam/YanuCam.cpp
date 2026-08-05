
// YanuCam.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "afxwinappex.h"
#include "YanuCam.h"
#include "MainFrm.h"

#include "YanuCamDoc.h"
#include "YanuCamView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CYanuCamApp

BEGIN_MESSAGE_MAP(CYanuCamApp, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CYanuCamApp::OnAppAbout)
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, &CWinAppEx::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinAppEx::OnFilePrintSetup)
END_MESSAGE_MAP()


// CYanuCamApp construction

CYanuCamApp::CYanuCamApp()
{

	m_bHiColorIcons = TRUE;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

// The one and only CYanuCamApp object

CYanuCamApp theApp;


// CYanuCamApp initialization

BOOL CYanuCamApp::InitInstance()
{
		GdiplusStartupInput gpsi;

	if (GdiplusStartup(&m_gdiplusToken,&gpsi,NULL) != Ok) {

		AfxMessageBox(TEXT("GDI+ 라이브러리를 초기화할 수 없습니다."));

		return FALSE;

	}


	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();

	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
 	if(!AfxSocketInit())
 	{
 		return FALSE;
 	}





	SetPriorityClass(GetCurrentProcess(),HIGH_PRIORITY_CLASS);

	AfxEnableControlContainer();
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));
	LoadStdProfileSettings(4);  // Load standard INI file options (including MRU)

	InitContextMenuManager();

	InitKeyboardManager();

	InitTooltipManager();
	CMFCToolTipInfo ttParams;
	ttParams.m_bVislManagerTheme = TRUE;
	theApp.GetTooltipManager()->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,
		RUNTIME_CLASS(CMFCToolTipCtrl), &ttParams);

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views
	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CYanuCamDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CYanuCamView));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);



	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);


	// Dispatch commands specified on the command line.  Will return FALSE if
	// app was launched with /RegServer, /Register, /Unregserver or /Unregister.
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The one and only window has been initialized, so show and update it
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();


	
	// call DragAcceptFiles only if there's a suffix
	//  In an SDI app, this should occur after ProcessShellCommand
	return TRUE;
}



// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

// App command to run the dialog
void CYanuCamApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

// CYanuCamApp customization load/save methods

void CYanuCamApp::PreLoadState()
{
	BOOL bNameValid;
	CString strName;
	bNameValid = strName.LoadString(IDS_EDIT_MENU);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EDIT);



}

void CYanuCamApp::LoadCustomState()
{
}

void CYanuCamApp::SaveCustomState()
{
}

// CYanuCamApp message handlers




int CYanuCamApp::ExitInstance()
{
	// TODO: Add your specialized code here and/or call the base class
	GdiplusShutdown(m_gdiplusToken); 
	return CWinAppEx::ExitInstance();
}

void CYanuCamApp::InializeSocket()
{

// 	m_pClientSocket = new CClientSocket();
// 
// 	if(! m_pClientSocket->Create())
// 	{
// 		//MessageBox(_T("Create success"));
// 		//	exit(0);
// 	}
// 
// 	if(! m_pClientSocket->Connect(IP, PORT))	//Connect
// 	{
// 		//AfxMessageBox("연결 실패", MB_OK, 0);
// 		//MessageBox(_T("connect success"));
// 	}
// 	else
// 	{
// 		//	AfxMessageBox("연결 성공", MB_OK, 0);
// 
// 		//MessageBox(_T("connect fail"));
// 	}
// 	// 
// 	// 	m_pClientSocket->Send("U2AA",4,0);

}	