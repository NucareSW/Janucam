
// YanuCam.h : main header file for the YanuCam application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols

/*#include "ClientSocket.h"*/

// CYanuCamApp:
// See YanuCam.cpp for the implementation of this class
//

class CYanuCamApp : public CWinAppEx
{
public:
	CYanuCamApp();


// Overrides
public:
	virtual BOOL InitInstance();

// Implementation
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;
	ULONG_PTR m_gdiplusToken; 

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()

	virtual int ExitInstance();
public:

	/*CClientSocket* m_pClientSocket;*/

	void InializeSocket();
};

extern CYanuCamApp theApp;
