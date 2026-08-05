// Result_QC.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "Result_QC.h"


// CResult_QC


// CResult_QC

// CResult_QC

IMPLEMENT_DYNAMIC(CResult_QC, CWnd)

CResult_QC::CResult_QC()
{
	m_hMemDC=NULL;
	m_hMemBitmap=NULL;

	PRINTMODE = FALSE;


	IU_UFOV=0;
	DU_UFOV=0;

	IU_CFOV=0;
	DU_CFOV=0;

	energy_res_ufov=0;
	energy_res_cfov=0;
	ratio=1;




}

CResult_QC::~CResult_QC()
{
}


BEGIN_MESSAGE_MAP(CResult_QC, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CResult_QC message handlers
void CResult_QC::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	pDC = GetDC();
	hDC = dc.m_hDC;
	GetClientRect(rcWindow);
	DrawSpc(m_hMemDC);
	BitBlt(hDC,0,0,rcWindow.Width(),rcWindow.Height(),m_hMemDC,0,0,SRCCOPY);
	ReleaseDC(pDC);

}




void CResult_QC::DrawSpc(HDC hDC)
{	

	DrawBG(hDC);
	DataRect();
	DrawResult(hDC);

}

void CResult_QC::CreateMemResouce(void)
{
	CRect r;
	pDC = GetDC();

	GetClientRect(r);

	if(m_hMemDC == NULL)
		m_hMemDC = CreateCompatibleDC(pDC->m_hDC);

	if(m_hMemBitmap != NULL)
		DeleteObject(m_hMemBitmap);

	m_hMemBitmap = CreateCompatibleBitmap(pDC->m_hDC, r.Width(), r.Height());
	SelectObject(m_hMemDC, m_hMemBitmap);

	ReleaseDC(pDC);
	DeleteObject(m_hMemBitmap);
}
void CResult_QC::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();
}
void CResult_QC::DrawBG(HDC hDC)
{

	HBRUSH hBrush;
	HBRUSH hOldBrush ;
	if(PRINTMODE==TRUE)
	{
		hBrush= CreateSolidBrush(RGB(255,255,255));
		hOldBrush= (HBRUSH)SelectObject(hDC, hBrush);
	}else{
		hBrush= CreateSolidBrush(RGB(255,255,255));
		hOldBrush= (HBRUSH)SelectObject(hDC, hBrush);

	}
	FillRect(hDC, rcWindow, hBrush);  


	DeleteObject(hOldBrush);
	DeleteObject(hBrush);

}
void CResult_QC::DataRect(void)
{

	rcData.left=rcWindow.left+60*ratio;//+60;
	rcData.top=rcWindow.top+30*ratio;//+30;
	rcData.bottom=rcWindow.bottom-50*ratio;//+50;
	rcData.right=rcWindow.right-30*ratio;//+30;
}


void CResult_QC::DrawResult(HDC hDC)
{

	SetBkMode(hDC, TRANSPARENT);	
	// CREATE FONT
	LOGFONT lf;
	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 18*ratio;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	HPEN hAxisLine; 
	HPEN hOldPen; 


	SetTextColor(hDC,RGB(0,0,0));	
	hAxisLine	= CreatePen(PS_SOLID, 1, RGB(0,0,0));
	hOldPen=  (HPEN)SelectObject(hDC, hAxisLine);



	//draw top line

	MoveToEx(hDC, (int)(rcWindow.left), rcWindow.top+rcWindow.Height()*0.15/2, NULL);
	LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.15/2);

	//draw right side line

	MoveToEx(hDC, (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.15/2, NULL);
	LineTo(hDC, (int)rcWindow.right,rcWindow.top + rcWindow.Height()*0.3);

	//draw right left line

	//MoveToEx(hDC, (int)(rcWindow.left), rcWindow.top+rcWindow.Height()*0.15/2, NULL);
	//LineTo(hDC, (int)rcWindow.left, rcWindow.top +rcWindow.Height()*0.3);


	SIZE sizeText;
	CString XAxisName="UFOV";
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.1,XAxisName, XAxisName.GetLength());

	XAxisName="CFOV";
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.1,XAxisName, XAxisName.GetLength());

	XAxisName="Parameters";
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.05,rcWindow.top+rcWindow.Height()*0.1,XAxisName, XAxisName.GetLength());
	//
	//	MoveToEx(hDC, (int)(rcWindow.left), rcWindow.Height()*0.05, NULL);
	//	LineTo(hDC, (int)(rcWindow.right), rcWindow.Height()*0.05);

	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.7), rcWindow.top+rcWindow.Height()*0.15/2, NULL);
	LineTo(hDC, (int)(rcWindow.left+rcWindow.Width()*0.7), rcWindow.top+rcWindow.Height()*0.525);

	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.4), rcWindow.top+rcWindow.Height()*0.15/2, NULL);
	LineTo(hDC, (int)(rcWindow.left+rcWindow.Width()*0.4), rcWindow.top+rcWindow.Height()*0.525);


	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.2, NULL);
	LineTo(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.525);



	MoveToEx(hDC, (int)(rcWindow.left), rcWindow.top+rcWindow.Height()*0.2, NULL);
	LineTo(hDC, (int)(rcWindow.right),rcWindow.top+ rcWindow.Height()*0.2);


	///*************************end  *************************/

	//bar phantom_x

	///*************************start *************************/
	//XAxisName="Linear X";
	//TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.3,XAxisName, XAxisName.GetLength());

	//XAxisName="SR";
	//TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.2,XAxisName, XAxisName.GetLength());

	//XAxisName="ASR";
	//TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());

	//XAxisName="DSR_stand";
	///TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.30,XAxisName, XAxisName.GetLength());

	//XAxisName="DSR_mean.";
	//TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.35,XAxisName, XAxisName.GetLength());



	//update

	// 	XAxisName=CheckInput(spa_h_ufov);
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.2,XAxisName, XAxisName.GetLength());

	// 	
	// 	XAxisName=CheckInput(spa_h_cfov);
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.2,XAxisName, XAxisName.GetLength());


	//update

	// 	XAxisName=CheckInput(abs_spa_h_ufov);
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());
	// 
	// 	
	// 	XAxisName=CheckInput(abs_spa_h_cfov);
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());


	//update
	// 	
	// 	XAxisName=CheckInput(diff_spa_stand_h_ufov);	
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.3,XAxisName, XAxisName.GetLength());

	// 	
	// 	XAxisName=CheckInput(diff_spa_stand_h_cfov);	
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.3,XAxisName, XAxisName.GetLength());

	//update

	// 	XAxisName=CheckInput(diff_spa_mean_h_ufov);	
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.35,XAxisName, XAxisName.GetLength());


	// 	XAxisName=CheckInput(diff_spa_mean_h_cfov);	
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.35,XAxisName, XAxisName.GetLength());



	//MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.24, NULL);
	//LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.24);

	//MoveToEx(hDC, (int)rcWindow.left+(rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.29, NULL);
	//LineTo(hDC,  (int)(rcWindow.right),rcWindow.top+ rcWindow.Height()*0.29);

	//MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.34, NULL);
	//LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.34);


	//
	//MoveToEx(hDC, (int)(rcWindow.left),rcWindow.top+ rcWindow.Height()*0.4, NULL);
	//LineTo(hDC, (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.4);



	///*************************end  *************************/


	//bar phantom_y
	///*************************start *************************/
	// 	XAxisName="Linear Y";
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.5,XAxisName, XAxisName.GetLength());
	// 
	// 	XAxisName="SR";
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.45,XAxisName, XAxisName.GetLength());
	// 
	// 	XAxisName="ASR";
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.50,XAxisName, XAxisName.GetLength());
	// 
	// 	XAxisName="DSR_stand";
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.55,XAxisName, XAxisName.GetLength());
	// 
	// 	XAxisName="DSR_mean.";
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.60,XAxisName, XAxisName.GetLength());
	// 


	//update

	// 	XAxisName=CheckInput(spa_v_ufov);	
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.45,XAxisName, XAxisName.GetLength());
	// 
	// 
	// 	XAxisName=CheckInput(spa_v_cfov);
	// 	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.45,XAxisName, XAxisName.GetLength());
	// 
	// 
	// 	//update
	//  	XAxisName=CheckInput(abs_spa_v_ufov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.50,XAxisName, XAxisName.GetLength());
	//  
	//  
	// 
	// 	XAxisName=CheckInput(abs_spa_v_cfov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.50,XAxisName, XAxisName.GetLength());
	//  
	//  
	//  	//update
	//  
	// 	XAxisName=CheckInput(diff_spa_stand_v_ufov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.55,XAxisName, XAxisName.GetLength());
	//  
	// 
	// 	XAxisName=CheckInput(diff_spa_stand_v_cfov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.55,XAxisName, XAxisName.GetLength());
	//  
	//  	//update
	// 
	// 	XAxisName=CheckInput(diff_spa_mean_v_ufov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.60,XAxisName, XAxisName.GetLength());
	// 
	//  
	// 
	// 	XAxisName=CheckInput(diff_spa_mean_v_cfov);
	//  	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.60,XAxisName, XAxisName.GetLength());
	// // 


	//  	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.49, NULL);
	//  	LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.49);
	//  
	//  	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15),rcWindow.top+ rcWindow.Height()*0.54, NULL);
	//  	LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.54);
	//  
	//  	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15), rcWindow.top+rcWindow.Height()*0.59, NULL);
	//  	LineTo(hDC,  (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.59);
	// 
	// 	
	// 
	// 	MoveToEx(hDC, (int)(rcWindow.left),rcWindow.top+ rcWindow.Height()*0.65, NULL);
	// 	LineTo(hDC, (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.65);

	///*************************end  *************************/


	//Flood data
	///*************************start *************************/

	XAxisName="Flood" ;
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.35,XAxisName, XAxisName.GetLength());

	XAxisName="IU ";
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());

	XAxisName="DU ";
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.2,rcWindow.top+rcWindow.Height()*0.425,XAxisName, XAxisName.GetLength());


	//update

	XAxisName=CheckInput(IU_UFOV);
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());


	XAxisName=CheckInput(IU_CFOV);
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.25,XAxisName, XAxisName.GetLength());

	//update

	XAxisName=CheckInput(DU_UFOV);
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.5,rcWindow.top+rcWindow.Height()*0.425,XAxisName, XAxisName.GetLength());


	XAxisName=CheckInput(DU_CFOV);
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.8,rcWindow.top+rcWindow.Height()*0.425,XAxisName, XAxisName.GetLength());



	MoveToEx(hDC, (int)(rcWindow.left+rcWindow.Width()*0.15),rcWindow.top+ rcWindow.Height()*0.35, NULL);
	LineTo(hDC,  (int)(rcWindow.right),rcWindow.top+ rcWindow.Height()*0.35);


	MoveToEx(hDC, (int)(rcWindow.left),rcWindow.top+ rcWindow.Height()*0.525, NULL);
	LineTo(hDC, (int)(rcWindow.right), rcWindow.top+rcWindow.Height()*0.525);


	///*************************end  *************************/

	//Note

	memset(&lf, 0, sizeof(lf));
	strcpy_s(lf.lfFaceName, _T("Verdana"));
	lf.lfHeight = 18*ratio;
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	//HPEN hAxisLine; 
	//HPEN hOldPen; 


	///*************************start *************************/

	XAxisName="IU:Integral Uniform  (%)" ;
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.6,XAxisName, XAxisName.GetLength());

	XAxisName="DU:Differential Uniform  (%)" ;
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.7,XAxisName, XAxisName.GetLength());

	XAxisName="N/A: No Answer " ;
	TextOut(hDC,rcWindow.left+rcWindow.Width()*0.01,rcWindow.top+rcWindow.Height()*0.8,XAxisName, XAxisName.GetLength());



	///*************************end  *************************/
}

CString CResult_QC::CheckInput(double m_val)
{
	CString str="";
	if (m_val==0)
	{
		str="N/A";
	}
	else str.Format(_T("%.5f"),m_val);

	return str;
}

void CResult_QC::ClearAll()
{

	IU_UFOV=0;
	DU_UFOV=0;

	IU_CFOV=0;
	DU_CFOV=0;

	energy_res_ufov=0;
	energy_res_cfov=0;
	ratio=1;
}