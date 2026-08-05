

#if !defined(AFX_CBITMAPPICKERCOMBO_H__8AAE34F7_7B02_11D3_A615_0060085FE616__INCLUDED_)
#define AFX_CBITMAPPICKERCOMBO_H__8AAE34F7_7B02_11D3_A615_0060085FE616__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000 

class CBitmapPickerCombo : public CComboBox
{

public:


  // constructor
  CBitmapPickerCombo();


  // destructor
// virtual ~CBitmapPickerCombo() {}


  //virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);

 
  // adds bitmap (and string) item to combobox
  int AddBitmap(const CBitmap *bitmap, const char *string = NULL);

 
  // adds bitmap (and string) item to combobox at specified index
  int InsertBitmap(int nIndex, const CBitmap *bitmap, const char *string = NULL);


protected:

  // Called by MFC when visual aspect of combo box changes 
  virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);


  // Called by MFC when combo box is created
  virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMIS);


  // strings cannot be added
  virtual int AddString(LPCTSTR lpszString) { return -1; }

 
  // strings cannot be added
  virtual int InsertString(int nIndex, LPCTSTR lpszString) { return -1; }


  // strings cannot be deleted
  virtual int DeleteString(int nIndex) { return -1; }

#ifdef _DEBUG
 
  // for assertion only
  virtual void PreSubclassWindow();
#endif


private:

  int m_nItemWidth, m_nItemHeight; // @cmember size of items

 
  // draws bitmap (and string) in item
  void OutputBitmap(LPDRAWITEMSTRUCT lpDIS, bool selected);


  // sets overall item size
  void SetSize(int width, int height);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CBITMAPPICKERCOMBO_H__8AAE34F7_7B02_11D3_A615_0060085FE616__INCLUDED_)
