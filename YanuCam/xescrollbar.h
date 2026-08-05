#pragma once
#include "XeScrollBarBase.h"

class CXeScrollBar : public CXeScrollBarBase
{
	DECLARE_DYNAMIC(CXeScrollBar)

public:
	CXeScrollBar();
	virtual ~CXeScrollBar();

	// Override base class member.
	virtual void DrawScrollBar( CDC* pDC );

protected:
	// Memory bitmaps. Note static data members (init. to 0)
	static CDC **s_pdcMemPtrArr;		// Array of CDC pointers
	static CSize *s_psizeArrBitmap;

	static int s_nRefCounter; // Count how many objects of "this" type have been created.

	DECLARE_MESSAGE_MAP()
};

