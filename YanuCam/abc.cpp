// abc.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "abc.h"


// Cabc dialog

IMPLEMENT_DYNAMIC(Cabc, CDialog)

Cabc::Cabc(CWnd* pParent /*=NULL*/)
	: CDialog(Cabc::IDD, pParent)
{

}

Cabc::~Cabc()
{
}

void Cabc::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(Cabc, CDialog)
END_MESSAGE_MAP()


// Cabc message handlers
