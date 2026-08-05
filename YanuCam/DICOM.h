// DICOM.h: interface for the DICOM class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DICOM_H__2F93EB42_FE7D_477A_BBEC_2CD3C9E06C7D__INCLUDED_)
#define AFX_DICOM_H__2F93EB42_FE7D_477A_BBEC_2CD3C9E06C7D__INCLUDED_

#include <math.h>

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class DICOM  
{
public:
	void DicomData();
	BOOL Draw( CDC *, int nX = 0, int nY = 0, int nWidth = -1, int nHeight = -1, int mode = SRCCOPY);
	BOOL Load(const char *pszFilename,CString nameimg);
	//unsigned char *Name;
	//unsigned char *Number;
	//unsigned char *hName;
	//unsigned char *hAddress;
	//unsigned char *Win1;
//	unsigned char *Win2;
	//unsigned char *Date;
	char sex;
	DWORD win;
	DWORD winWidth;
	int ByteNo;
	int rNo;
	unsigned char *Info;
		BITMAPINFOHEADER *m_pBIH;
		unsigned char *m_pDibBits;
	int Name0,hName0,hAddress0,Number0,date;
	long height;
	long width;
    bool color;

	//unsigned char *m_pDib;
    bool IsOn;
	DWORD dwDibSize;
	unsigned char *pDib;

	DICOM();
	virtual ~DICOM();
	char *winchar1;
	char *winchar2;
	void SaveToDicom(unsigned char *m_pbit,const char *pszFilename);
	/*BITMAPINFOHEADER m_pBIH;*/
   /* void SavetoBmp(CString *name);*/
	HBITMAP hBitmap;
	BOOL SaveBitmap(HDC hDC,HBITMAP hBitmap,CString szPath);
	
	void ComputeLookUpTable16();
	//int lut16[65536];
	BITMAPFILEHEADER bh;


};

#endif // !defined(AFX_DICOM_H__2F93EB42_FE7D_477A_BBEC_2CD3C9E06C7D__INCLUDED_)
