// DetZooGrph.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "DetZooGrph.h"


// CDetZooGrph

IMPLEMENT_DYNAMIC(CDetZooGrph, CWnd)

CDetZooGrph::CDetZooGrph()
{
	crBG = RGB(0,0,0);
	m_hMemDC=NULL;
	sizeIMGX=350;
	sizeIMGY=350;
	First=TRUE;
	FIRST=TRUE;
	First1=TRUE;
}

CDetZooGrph::~CDetZooGrph()
{
}


BEGIN_MESSAGE_MAP(CDetZooGrph, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()

// CDetZooGrph message handlers

void CDetZooGrph::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	GetClientRect(rcWindow);
	sizeIMGX=rcWindow.Width();
	sizeIMGY=rcWindow.Height();	
	//BYTE *bbits=new BYTE[si];
// 	if (FIRST==TRUE/*&&m_Data.CalStt==TRUE&&m_Data.First==FALSE/*&&m_Data.m_Done==FALSE*/)
// 	{
// 		CDC dcMem;
// 		CEnBitmap m_bitmap;
// 		m_bitmap.DeleteObject();
// 
// 
// 		int Bps = ::GetDeviceCaps(dc,BITSPIXEL);//always 32bit s pixels
// 		int size=sizeIMGX*sizeIMGY*Bps;
// 
// 		LPBYTE bbits;
// 		bbits=LPBYTE(malloc(size));
// 		memset(bbits,0,size);
// 
// 
// 		m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);
// 
// 		if (dcMem.CreateCompatibleDC(&dc))
// 		{
// 			CBitmap* pOldBM = dcMem.SelectObject(&m_bitmap);
// 			BITMAP BM;
// 			m_bitmap.GetBitmap(&BM);
// 			dc.BitBlt(0, 0, BM.bmWidth, BM.bmHeight, &dcMem, 0, 0, SRCCOPY);
// 			dcMem.SelectObject(pOldBM);
// 		}
// 		memset(bbits,0,size);
// 		free(bbits);
// 
// 		FIRST=FALSE;
// 
// 
// 	}

	//if start click after cliking stop --> dont delete all data in bbits
	//if (m_Data.m_Start=TRUE)
	// display image
	//else if(FIRST==FALSE/*&&m_Data.CalStt==TRUE&&m_Data.First==FALSE&&m_Data.RelStt==TRUE*/)
	
		//Calpara();
		CDC dcMem;
		CEnBitmap m_bitmap;
		int Bps = ::GetDeviceCaps(dc,BITSPIXEL);
		//sizeIMGX=256;
		//sizeIMGY=148;
		int size=sizeIMGX*sizeIMGY*Bps;

		LPBYTE bbits;
		bbits=LPBYTE(malloc(size));
		memset(bbits,0,size);


		bbits=DataImg1(Bps,bbits);

		m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);
		m_bitmap.GrayImage();
		if (dcMem.CreateCompatibleDC(&dc))
		{
			CBitmap* pOldBM = dcMem.SelectObject(&m_bitmap);
			BITMAP BM;
			m_bitmap.GetBitmap(&BM);
			dc.BitBlt(0, 0, BM.bmWidth, BM.bmHeight, &dcMem, 0, 0, SRCCOPY);
			dcMem.SelectObject(pOldBM);
			dcMem.DeleteDC();
		}
		memset(bbits,0,size);
		free(bbits);
	
}

//calculate parameters
void CDetZooGrph::Calpara()
{
	//first: open file, calculate size matrix
	char* str=new char[100];
	CString m_StringCamPara[5];
	FILE *f1;
	f1=fopen(_T("CamParaStt.txt"),"r");
	for (int i=0;i<5;i++)
	{
		fscanf(f1,"%s",str);
		m_StringCamPara[i]=CString(str);
	}
	fclose(f1);
	delete str;

	if (m_StringCamPara[0]=="256x256")
	{
		sizeIMGX=256;
		sizeIMGY=256;
	}
	else if (m_StringCamPara[0]=="128x128")
	{
		sizeIMGX=128;
		sizeIMGY=128;
	}

	else if (m_StringCamPara[0]=="64x64")
	{
		sizeIMGX=64;
		sizeIMGY=64;
	}
	else if (m_StringCamPara[0]=="")
	{
		MessageBox(_T("Notification"),_T("Please set all paprameters."),MB_OKCANCEL);
	}

}


void CDetZooGrph::CreateMemResouce(void)
{
	CRect r;
	//CDC * pDC = GetDC();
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

void CDetZooGrph::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	CreateMemResouce();
}

void CDetZooGrph::ShowPos(HDC hDC)
{
	//first step: create bitmap :256x256

	int x=10;
	//int y

}
void CDetZooGrph::CreateBmpInit()
{	

}

BYTE *CDetZooGrph::DataImg1(int Bps,BYTE *Data)
{

	for (int i=0;i<sizeIMGY;i++)
	{
		for (int j=0;j<sizeIMGX;j++)
		{			
			//convert i,j position into position in matrix 256x256
			int pos_x,pos_y;

			pos_x=j*float(MAGSIZEX)/float(sizeIMGX);
			pos_y=i*float(MAGSIZEY)/float(sizeIMGY);

			if (pos_x>0&&pos_x<MAGSIZEX&&pos_y>0&&pos_y<MAGSIZEY)
			{
				Data[i*4*sizeIMGX+j*4+1]=m_Data.PosIn[pos_y][pos_x];
				Data[i*4*sizeIMGX+j*4+2]=m_Data.PosIn[pos_y][pos_x];
				Data[i*4*sizeIMGX+j*4+3]=m_Data.PosIn[pos_y][pos_x];
			}
		}
	}
	return Data;
}
