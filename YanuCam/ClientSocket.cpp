// ClientSocket.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ClientSocket.h"


// CClientSocket

CClientSocket::CClientSocket()
{
	szBuffer=1024;

	::ZeroMemory(RecievBuff,sizeof(szBuffer));

	first=FALSE;



}

CClientSocket::~CClientSocket()
{
}


// CClientSocket member functions
void CClientSocket::OnReceive(int nErrorCode)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
 


	char *fp;
	CString Dialog;
	// TODO: Add your specialized code here and/or call the base class
	CString strTmp=_T(""),strIPAddress=_T("");


	//CString Location;
	CString Isotope;
	UINT uPortNumber=0;

	
	
	//	char szBuffer2[1024];
	GetPeerName(strIPAddress,uPortNumber);


	if (first==FALSE)
	{
		if(Receive(RecievBuff,sizeof(RecievBuff))>0)
		{
			//m_acqctrl.UseResource(RecievBuff,0);
			first=TRUE;
		}
		else if (Receive(RecievBuff,sizeof(RecievBuff))==SOCKET_ERROR)
		{

			MessageBox(hWnd,"Received data from socket is error","Notification",MB_OK);

		}

	}
	
	
	
	CSocket::OnReceive(nErrorCode);
}

void CClientSocket::OnClose(int nErrorCode)
{
	// TODO: Add your specialized code here and/or call the base class

	CSocket::OnClose(nErrorCode);
}
