#if !defined(AFX_COOLBTN_H__3A90681F_CE5F_11D3_808C_005004D6CF90__INCLUDED_) 
#define AFX_COOLBTN_H__3A90681F_CE5F_11D3_808C_005004D6CF90__INCLUDED_ 

#if _MSC_VER > 1000 
#pragma once 
#endif 



class CMyBtnNuc : public CButton 
{ 
	// Construction 
public: 
	CMyBtnNuc(); 
	BOOL Create( LPCTSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID ); 


	// Attributes 
protected: 
	CMenu        m_menu; 
	CBitmap      m_btnImage; 
	CImageList   m_IL; 
	BOOL         m_bPushed; 
	BOOL         m_bMenuPushed; 
	BOOL         m_bMenuLoaded; 
	BOOL         m_bDefaultBtn; 
	BOOL         m_bLoaded; 
	BITMAP       m_bm; 
	CWnd*        m_pParentWnd; 
	COLORREF	   m_crMask; 
	HBITMAP	   m_hbmpDisabled;	 



public: 
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct); 
	virtual void PreSubclassWindow(); 

public: 
	virtual ~CMyBtnNuc(); 

	

	DECLARE_MESSAGE_MAP() 
}; 

///////////////////////////////////////////////////////////////////////////// 

//{{AFX_INSERT_LOCATION}} 
// Microsoft Visual C++ will insert additional declarations immediately before the previous line. 

#endif // !defined(AFX_COOLBTN_H__3A90681F_CE5F_11D3_808C_005004D6CF90__INCLUDED_) 