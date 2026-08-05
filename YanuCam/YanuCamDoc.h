
// YanuCamDoc.h : interface of the CYanuCamDoc class
//


#pragma once


class CYanuCamDoc : public CDocument
{
protected: // create from serialization only
	CYanuCamDoc();
	DECLARE_DYNCREATE(CYanuCamDoc)

// Attributes
public:

// Operations
public:

// Overrides
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CYanuCamDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()



};


