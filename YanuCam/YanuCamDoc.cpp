
// YanuCamDoc.cpp : implementation of the CYanuCamDoc class
//

#include "stdafx.h"
#include "YanuCam.h"

#include "YanuCamDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CYanuCamDoc

IMPLEMENT_DYNCREATE(CYanuCamDoc, CDocument)

BEGIN_MESSAGE_MAP(CYanuCamDoc, CDocument)
END_MESSAGE_MAP()


// CYanuCamDoc construction/destruction

CYanuCamDoc::CYanuCamDoc()
{
	// TODO: add one-time construction code here

}

CYanuCamDoc::~CYanuCamDoc()
{
	
}

BOOL CYanuCamDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)


	

	return TRUE;
}




// CYanuCamDoc serialization

void CYanuCamDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}


// CYanuCamDoc diagnostics

#ifdef _DEBUG
void CYanuCamDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CYanuCamDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CYanuCamDoc commands
