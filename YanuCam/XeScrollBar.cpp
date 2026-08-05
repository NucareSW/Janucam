#include "stdafx.h"
#include "XeScrollBar.h"

/////////////////////////////////////////////////////////////////////////////////////////
// CXeScrollBar class.

//=======================================================================================
// Memory bitmaps - NOTE! static data declared in header file.
CDC **CXeScrollBar::s_pdcMemPtrArr = 0;
CSize *CXeScrollBar::s_psizeArrBitmap = 0;

int CXeScrollBar::s_nRefCounter = 0;
// These vars. are declared in the header file and inititalized here (to 0).
// Note - static vars. are intialized to 0 anyway - we don't really need to do this.
//=======================================================================================

#define IDX_H_Up	0
#define IDX_H_Hot	1
#define IDX_H_Dn	2
#define IDX_H_Dis	3
#define IDX_V_Up	4
#define IDX_V_Hot	5
#define IDX_V_Dn	6
#define IDX_V_Dis	7

/****************************************************************************************
About the bitmaps used:

The bitmaps for horizontal and vertical scroll bars are identical - apart from the obvious.
The horizontal bitmap is 78 wide by 17 pixels high.
The  vertical  bitmap is 17 wide by 78 pixels high.

The drawing code will stretch the bitmap vertically to fit the client area when drawing
a horizontal scroll bar. Vertical scroll bar bitmap is stretched horizontally.

N.b. the following applies to horizontal scroll bar:
The arrow bitmap is also compressed horizontally when the scroll bar client are becomes to
small for two arrows.
The left channel section of the bitmap is repeated horizontally to cover the area needed.
Same applies to the right channel.
Note - when no thumb, the left channel covers the area from left arrow to the right arrow.
The thumb bitmap needs to cover a variable width in the scroll bar. When the thumb is very
small (narrow) only the 'ends' from the bitmap are used, the gripper part is only shown
if the width of the thumb is wider than or equal to (end * 2 + gripper).
If the thumb is wider still the left and right middle parts are used - and repeated as
often as needed to cover the area needed.

   Left arrow      Left channel      Thumb        Right channel   Right arrow
---------------------------------------------------------------------------------
|               |               |               |               |               |
|      <-       |               |      III      |               |       ->      |
|               |               |               |               |               |
---------------------------------------------------------------------------------
0               17              27              51              61           (<- X offset)
|   <- 17 - >   |   <- 10 - >   |   <- 24 - >   |   <- 10 - >   |   <- 17 - >   | (width)

The thumb part is further divided into 5 parts.
   Left end        Left middle        Gripper     Right middle     Right end
---------------------------------------------------------------------------------
|                                                                               |
|                                      III                                      |
|                                                                               |
---------------------------------------------------------------------------------
0 (+27)         4               8               16              20           (<- X offset)
|    <- 4 - >   |    <- 4 - >   |    <- 8 - >   |    <- 4 - >   |    <- 4 - >   | (width)

****************************************************************************************/

#define XBS_TL_BTN_OFS		0
#define XBS_TL_CHN_OFS		17
#define XBS_THUMB_OFS		27		
#define XBS_BR_CHN_OFS		51		
#define XBS_BR_BTN_OFS		61		

#define XBS_TL_BTN_WH		17		
#define XBS_TL_CHN_WH		10		
#define XBS_THUMB_WH		24
#define XBS_BR_CHN_WH		10
#define XBS_BR_BTN_WH		17

#define THM_TL_END_OFS		0		
#define THM_TLMDL_OFS		4
#define THM_GRIP_OFS		8
#define THM_BRMDL_OFS		16
#define THM_BR_END_OFS		20

#define THM_TL_END_WH		4		
#define THM_TLMDL_WH		4
#define THM_GRIP_WH			8
#define THM_BRMDL_WH		4
#define THM_BR_END_WH		4

// Helper.
CDC * LoadMemoryBitmap( LPCTSTR szResourceName, LPCTSTR szClassName, 
					   CSize *psizeBM /*= 0*/ )
{
	// Load named resource bitmap.
	CBitmap bmSrc;
	if( !bmSrc.LoadBitmap( szResourceName ) )
	{
		TRACE(_T("%s - Load named resource bitmap ('%s') failed!\n"), 
			szClassName, szResourceName);
		return 0;
	}

	// Create memory DC, load bitmap into DC.
	CDC *pMemDC = new CDC;
	pMemDC->CreateCompatibleDC( 0 );	// (to desktop DC)
	pMemDC->SelectObject( &bmSrc );

	BITMAP bm;
	if( psizeBM && bmSrc.GetBitmap( &bm ) )
	{
		psizeBM->cx = bm.bmWidth;
		psizeBM->cy = bm.bmHeight;
	}

	return pMemDC;
}

IMPLEMENT_DYNAMIC(CXeScrollBar, CXeScrollBarBase)

BEGIN_MESSAGE_MAP(CXeScrollBar, CXeScrollBarBase)
END_MESSAGE_MAP()

CXeScrollBar::CXeScrollBar()
{
	s_nRefCounter++;	// Count how many objects of "this" type have been created.
	if( s_pdcMemPtrArr == 0 )	// Bitmaps loaded?
	{	// Load all bitmaps
		s_pdcMemPtrArr = new CDC*[8];		// Array of CDC pointers
		s_psizeArrBitmap = new CSize[8];
		int i = 0;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_H_Up"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_H_Hot"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_H_Dn"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_H_Dis"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_V_Up"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_V_Hot"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_V_Dn"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
		s_pdcMemPtrArr[i] = LoadMemoryBitmap( _T("XSB_V_Dis"), _T("CXeScrollBar"),
			&s_psizeArrBitmap[i] ); i++;
	}
}

CXeScrollBar::~CXeScrollBar()
{
	s_nRefCounter--;	// Count how many objects of "this" type have been created.
	if( s_nRefCounter <= 0 && s_pdcMemPtrArr != 0 )
	{	// Delete all bitmaps when all objects of 'this' type deleted.
		// Note - these are static vars.
		for( int i = 0; i < 8; i++ )
			delete s_pdcMemPtrArr[i];	// Delete each CDC
		delete [] s_pdcMemPtrArr;		// Delete the array.
		s_pdcMemPtrArr = 0;
		delete [] s_psizeArrBitmap;
		s_psizeArrBitmap = 0;
	}
}

void CXeScrollBar::DrawScrollBar( CDC* pDC )
{
	ASSERT(s_pdcMemPtrArr);	// Bitmaps not loaded.
	CRect rcC;
	GetClientRect( &rcC );

	// Draw to memory DC
	CDC dcMem;
	dcMem.CreateCompatibleDC( pDC );
	CBitmap bmMem;
	bmMem.CreateCompatibleBitmap( pDC, rcC.Width(), rcC.Height() );
	CBitmap *pOldBm = dcMem.SelectObject( &bmMem );

	XSB_EDRAWELEM eState;
	const CRect *prcElem = 0;
	CDC *pSrcDC;
	int idx, xyOfs, cxy, xSrc, ySrc, cxSrc, cySrc, xD, yD, cxD, cyD, cx, cy;
	stXSB_AREA stArea;
	for( int nElem = eTLbutton; nElem <= eThumb; nElem++ )
	{
		stArea.eArea = (eXSB_AREA)nElem;

		// Get bounding rect of area to draw (client coords.)
		prcElem = GetUIelementDrawState( stArea.eArea, eState );
		if( !prcElem || eState == eNotDrawn )	// Rect empty or area not drawn?
			continue;

		idx = -1;			// index into CDC pointers array
		switch( eState )
		{
		case eDisabled:
			idx = IDX_H_Dis;
			break;
		case eNormal:
			idx = IDX_H_Up;
			break;
		case eDown:
			idx = IDX_H_Dn;
			break;
		case eHot:
			idx = IDX_H_Hot;
			break;
		default:
			ASSERT(FALSE);	// Unknown state!
		}
		if( idx < 0 )
			continue;

		// Get X(Y) offset and width(height) of bitmap sections.
		switch( stArea.eArea )
		{
		case eTLbutton:
			xyOfs = XBS_TL_BTN_OFS;
			cxy = XBS_TL_BTN_WH;
			break;
		case eTLchannel:
			xyOfs = XBS_TL_CHN_OFS;
			cxy = XBS_TL_CHN_WH;
			break;
		case eThumb:
			xyOfs = XBS_THUMB_OFS;
			cxy = XBS_THUMB_WH;
			break;
		case eBRchannel:
			xyOfs = XBS_BR_CHN_OFS;
			cxy = XBS_BR_CHN_WH;
			break;
		case eBRbutton:
			xyOfs = XBS_BR_BTN_OFS;
			cxy = XBS_BR_BTN_WH;
			break;
		default:
			ASSERT(FALSE);	// Unknown area!
		}

		if( m_bHorizontal )
		{
			xSrc = xyOfs;
			ySrc = 0;
			cxSrc = cxy;
			cySrc = s_psizeArrBitmap[idx].cy;
		}
		else
		{
			idx += 4;		// Vertical scrollbar bitmaps
			xSrc = 0;
			ySrc = xyOfs;
			cxSrc = s_psizeArrBitmap[idx].cx;
			cySrc = cxy;
		}

		pSrcDC = s_pdcMemPtrArr[idx];	// Memory bitmap we need.

		// Draw scrollbar element (area)

		xD = prcElem->left; yD = prcElem->top;
		cxD = prcElem->Width(); cyD = prcElem->Height();

		if( stArea.IsButton() )
		{	// Note - Arrow button bitmap is stretched (H and V) to fit dest. rect.
			dcMem.StretchBlt( xD, yD, cxD, cyD, pSrcDC, xSrc, ySrc, cxSrc, cySrc, SRCCOPY );
		}
		else if( stArea.IsChannel() )
		{	// Note - Channel source bitmap is stretched vertically to fit dest. rect.
			ASSERT(cxy > 0);
			if( m_bHorizontal )
			{
				while( cxD > 0 )
				{
					cx = ( cxD < cxy ) ? cxD : cxy;
					dcMem.StretchBlt( xD, yD, cx, cyD, pSrcDC, xSrc, ySrc, cx, cySrc, SRCCOPY );
					xD += cx;
					cxD -= cx;
				}
			}
			else
			{
				while( cyD > 0 )
				{
					cy = ( cyD < cxy ) ? cyD : cxy;
					dcMem.StretchBlt( xD, yD, cxD, cy, pSrcDC, xSrc, ySrc, cxSrc, cy, SRCCOPY );
					yD += cy;
					cyD -= cy;
				}
			}
		}
		else	// Is thumb
		{	// Note - Thumb source bitmap is stretched vertically to fit dest. rect.
			//			for a horizontal scroll bar.
			if( m_bHorizontal )
			{	// Calc. width of thumb elements
				int cxL =				// Calc width of dest. left 'end'
					// Is half of thumb width less than width of left 'end'?
					( (cxD / 2) < THM_TL_END_WH )
					? (cxD / 2)			// Left 'end' width = half of thumb width.
					: THM_TL_END_WH;	// Left 'end' width.

				int cxR =				// Calc. width of dest. right 'end'
					// Is dest. left 'end' width less than width of src. left 'end'?
					( cxL < THM_TL_END_WH ) 
					? cxD - cxL			// Right 'end' dest. width = rem. of thumb.
					: THM_BR_END_WH;	// Right 'end' dest. width = src. right 'end'.

				int xGrp = (cxD / 2) - (THM_GRIP_WH / 2);	// Gripper dest. X offset.
				int cxGrp = THM_GRIP_WH;					// Gripper width.
				if( xGrp < cxL )	// Gripper X pos < dest. left 'end' width?
					cxGrp = 0;	// no space for gripper

				if( !m_bDrawGripper )
					cxGrp = 0;	// don't draw gripper when 'blinking' focus (OFF).

				int cxLm = 0, cxRm = 0;					// L and R 'middle' widths.
				int cxRem = cxD - (cxL + cxR + cxGrp);	// Remaining width.

				if( cxGrp == 0 )						// If no gripper?
					cxLm = cxRem;						// L middle = remaining width.
				else
				{
					cxLm = cxRem / 2;							// Left 'middle'
					cxRm = cxRem / 2;							// Right 'middle'
					if( (cxLm + cxRm) < cxRem )
						cxRm++;	// when cxRem is odd number.
				}

				// Draw left 'end'
				dcMem.StretchBlt( xD, yD, cxL, cyD, pSrcDC, xSrc, ySrc, cxL, cySrc, SRCCOPY );
				xD += cxL;

				// Draw between left 'end' and 'gripper' (or right 'end')
				while( cxLm > 0 )
				{
					cx = ( cxLm < THM_TLMDL_WH ) ? cxLm : THM_TLMDL_WH;
					dcMem.StretchBlt( xD, yD, cx, cyD, 
						pSrcDC, xSrc + THM_TLMDL_OFS, ySrc, cx, cySrc, SRCCOPY );
					xD += cx;
					cxLm -= cx;
				}

				// Draw gripper
				if( cxGrp )
				{
					dcMem.StretchBlt( xD, yD, cxGrp, cyD, 
						pSrcDC, xSrc + THM_GRIP_OFS, ySrc, cxGrp, cySrc, SRCCOPY );
					xD += cxGrp;
				}

				// Draw between 'gripper' and right 'end'
				while( cxRm > 0 )
				{
					cx = ( cxRm < THM_BRMDL_WH ) ? cxRm : THM_BRMDL_WH;
					dcMem.StretchBlt( xD, yD, cx, cyD, 
						pSrcDC, xSrc + THM_BRMDL_OFS, ySrc, cx, cySrc, SRCCOPY );
					xD += cx;
					cxRm -= cx;
				}

				// Draw right 'end'
				dcMem.StretchBlt( xD, yD, cxR, cyD, 
					pSrcDC, xSrc + THM_BR_END_OFS, ySrc, cxL, cySrc, SRCCOPY );
			}
			else	// Vertical thumb
			{	// Calc. height of thumb elements
				int cyT = ( (cyD / 2) < THM_TL_END_WH ) 
					? (cyD / 2) : THM_TL_END_WH;	// Top 'end'
				int cyB = ( cyT < THM_TL_END_WH ) 
					? cyD - cyT : THM_BR_END_WH;	// bottom 'end'
				int yGrp = (cyD / 2) - (THM_GRIP_WH / 2);
				int cyGrp = THM_GRIP_WH;							// Gripper
				if( yGrp < cyT )
					cyGrp = 0;	// no space for gripper

				if( !m_bDrawGripper )
					cyGrp = 0;	// don't draw gripper when 'blinking' focus (OFF).

				int cyTm = 0, cyBm = 0, cyRem = cyD - (cyT + cyB + cyGrp);
				if( cyGrp == 0 )
					cyTm = cyRem;
				else
				{
					cyTm = cyRem / 2;							// Top 'middle'
					cyBm = cyRem / 2;							// Bottom 'middle'
					if( (cyTm + cyBm) < cyRem )
						cyBm++;	// when cyRem is odd number.
				}

				// Draw Top 'end'
				dcMem.StretchBlt( xD, yD, cxD, cyT, pSrcDC, xSrc, ySrc, cxSrc, cyT, SRCCOPY );
				yD += cyT;

				// Draw between top 'end' and 'gripper' (or bottom 'end')
				while( cyTm > 0 )
				{
					cy = ( cyTm < THM_TLMDL_WH ) ? cyTm : THM_TLMDL_WH;
					dcMem.StretchBlt( xD, yD, cxD, cy, 
						pSrcDC, xSrc, ySrc + THM_TLMDL_OFS, cxSrc, cy, SRCCOPY );
					yD += cy;
					cyTm -= cy;
				}

				// Draw gripper
				if( cyGrp )
				{
					dcMem.StretchBlt( xD, yD, cxD, cyGrp, 
						pSrcDC, xSrc, ySrc + THM_GRIP_OFS, cxSrc, cyGrp, SRCCOPY );
					yD += cyGrp;
				}

				// Draw between 'gripper' and bottom 'end'
				while( cyBm > 0 )
				{
					cy = ( cyBm < THM_BRMDL_WH ) ? cyBm : THM_BRMDL_WH;
					dcMem.StretchBlt( xD, yD, cxD, cy, 
						pSrcDC, xSrc, ySrc + THM_BRMDL_OFS, cxSrc, cy, SRCCOPY );
					yD += cy;
					cyBm -= cy;
				}

				// Draw right 'end'
				dcMem.StretchBlt( xD, yD, cxD, cyB, 
					pSrcDC, xSrc, ySrc + THM_BR_END_OFS, cxSrc, cyB, SRCCOPY );
			}
		}
	}

	// Copy bitmap in memory to the screen
	pDC->BitBlt( 0, 0, rcC.Width(), rcC.Height(), &dcMem, 0, 0, SRCCOPY );

	dcMem.SelectObject( pOldBm );
}

