#pragma once
// #include "AcqSubTab.h"
// CClientSocket command target

class CClientSocket : public CSocket
{
public:
	HWND hWnd;
	CClientSocket();
	virtual ~CClientSocket();
	virtual void OnReceive(int nErrorCode);

	int szBuffer;
	unsigned char RecievBuff[1024];


//	CAcqSubTab m_acqctrl;
	BOOL first;

	

	
	virtual void OnClose(int nErrorCode);
};


