// DICOM.cpp: implementation of the DICOM class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DICOM.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

DICOM::DICOM()
{
	//m_pDib=NULL;
	IsOn=TRUE;
	win = 0;
	winWidth = 0;
	color = TRUE;
}

DICOM::~DICOM()
{

}

BOOL DICOM::Load(const char *pszFilename,CString nameimg)
{
	CFile cf;

	// Read the bitmap file data try	
	if (!cf.Open(pszFilename, CFile::modeRead))
	return (FALSE);


	/*DWORD dwDibSize;*/
	dwDibSize = cf.GetLength();

	/*unsigned char *pDib;*/
	pDib = new unsigned char[dwDibSize];
	//m_pDib = pDib;
	
//	cf.~CFile();

	if (pDib == NULL)
		return (FALSE);

	try
	{
	
		if (cf.Read(pDib, dwDibSize) != dwDibSize)
		{
			delete []pDib;
			return (FALSE);
		}
	}
	catch (CFileException *e)
	{
		e->Delete();
		delete []pDib;
		return (FALSE);
	}

	unsigned char tag1,tag2,tag3,tag4;
	DWORD i;
	long DicomData,max,min,k;
	BYTE j;
	
	//name
	//
/*
	tag1 = 0x10;
	tag2 = 0x00;
	tag3 = 0x10;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			Name0 = (*(pDib+i+6))*65536+(*(pDib+i+5))*256+(*(pDib+i+4)); // / / length of the name
			Name = pDib+i+8;  //name of the starting position
			break;
		}
	}

	//get id
	/// / Find the number of patients
	tag1 = 0x10;
	tag2 = 0x00;
	tag3 = 0x20;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			Number0 = (*(pDib+i+6))*65536+(*(pDib+i+5))*256+(*(pDib+i+4));  // Number of Length
			Number = pDib+i+8;   
			break;
		}
	}

	//get study date
	tag1 = 0x08;
	tag2 = 0x00;
	tag3 = 0x20;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			date = (*(pDib+i+6))*65536+(*(pDib+i+5))*256+(*(pDib+i+4));  
			Date = pDib+i+8;   
			break;
		}
	}

	
	//get dob còn 0x40=get sex
	tag1 = 0x10;
	tag2 = 0x00;
	tag3 = 0x30;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			sex = *(pDib+i+8);  
			break;
		}
	}
	
	
	//get hospital name
	tag1 = 0x08;
	tag2 = 0x00;
	tag3 = 0x80;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			hName0 = (*(pDib+i+6))*65536+(*(pDib+i+5))*256+(*(pDib+i+4));
			hName = pDib+i+8;
			break;
		}
	}


	//get institution name
	tag1 = 0x08;
	tag2 = 0x00;
	tag3 = 0x81;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			hAddress0 = (*(pDib+i+7))*4096+(*(pDib+i+6))*256+(*(pDib+i+5))*16+(*(pDib+i+4));
			hAddress = pDib+i+8;
			break;
		}
	}*/



	//get rows
	tag1 = 0x28;
	tag2 = 0x00;
	tag3 = 0x10;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			height = (*(pDib+i+9))*256+(*(pDib+i+8));
			break;
		}
	}

	//get columns
	tag1 = 0x28;
	tag2 = 0x00;
	tag3 = 0x11;
	tag4 = 0x00;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			width = (*(pDib+i+9))*256+(*(pDib+i+8));
			break;
		}
	}
	
	
	//window center
	tag1 = 0x28;
	tag2 = 0x00;
	tag3 = 0x50;
	tag4 = 0x10;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			win = (*(pDib+i+9))*256+(*(pDib+i+8));/*(*(pDib+i+18)-48)+(*(pDib+i+17)-48)*10+(*(pDib+i+16)-48)*100+(*(pDib+i+15)-48)*1000;*/
		//	Win1=pDib+i+15;  //Êä³ö×Ö·û´®
			break;
		}
	}
	

	//window width
	tag1 = 0x28;
	tag2 = 0x00;
	tag3 = 0x51;
	tag4 = 0x10;
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			winWidth = (*(pDib+i+18)-48)+(*(pDib+i+17)-48)*10+(*(pDib+i+16)-48)*100+(*(pDib+i+15)-48)*1000;
			//Win2=pDib+i+15;      
			break;
		}
	}

	m_pDibBits = new unsigned char [width*height*3];

	m_pBIH = new BITMAPINFOHEADER;
	m_pBIH->biSize = 40; //bytes
	m_pBIH->biWidth = width;
	m_pBIH->biHeight = height;
	m_pBIH->biPlanes = 1;
	m_pBIH->biBitCount = 24;//Specifies the number of bits per pixel. 
	m_pBIH->biSizeImage = 0;
	m_pBIH->biClrUsed = 0;
	m_pBIH->biClrImportant = 0;
	m_pBIH->biCompression = 0;                            //BI_RGB;
	m_pBIH->biXPelsPerMeter = 3780; //Specifies the horizontal resolution, in pixels per meter, of the target device for the bitmap. 
	m_pBIH->biYPelsPerMeter =3780 /*500000*/; //
	//m_pBIH->bfType


	//ZeroMemory(&bh, sizeof(BITMAPFILEHEADER));
	bh.bfType = 0x4d42; //bitmap 
	bh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
	bh.bfSize = bh.bfOffBits + ((width*height)*3);


	//get pixel
	//start
	tag1 = 0xe0;
	tag2 = 0x7f;
	tag3 = 0x10;
	tag4 = 0x00;
	int numPixels = width * height;
	Info=new unsigned char[2*numPixels];
	for(i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			Info = pDib+i+8;  // point to the image data area
			break;
		}
	}

	int lut16[65536];
	long winMax=4096;
	long winMin=0;
	int range = winMax - winMin;
	double factor = 255.0 / range;

	for (int i = 0; i < 65536; ++i)
	{
		if (i <= winMin)
			lut16[i] = 0;
		else if (i >= winMax)
			lut16[i] = 255;
		else
		{
			lut16[i] = (byte)((i - winMin) * factor);
		}
	}


	for (k=0;k<width*height;k++)
	{
		long m_val;
		m_val=(*(Info+k*2))+(*(Info+k*2+1))*256;

		*(m_pDibBits+k*3) = lut16[m_val];
		*(m_pDibBits+k*3+1) = lut16[m_val];
		*(m_pDibBits+k*3+2) = lut16[m_val];

	}

	cf.~CFile();

	return TRUE;
}

BOOL DICOM::Draw(CDC *pDC, int nX, int nY, int nWidth, int nHeight, int mode)
{
// 	if (m_pDib == NULL)
// 	return (FALSE);


	if (nWidth == - 1)
	nWidth = width;
	if (nHeight == - 1)
	nHeight = height;

	StretchDIBits(pDC->m_hDC, nX+50, nY+50, nWidth, nHeight, 0, 0, m_pBIH->biWidth, m_pBIH->biHeight, m_pDibBits, (BITMAPINFO*)m_pBIH, BI_RGB, mode);

	
/*	pDC->TextOut(width,160,"You can change current Win and WinWidth");
	pDC->TextOut(width,180,"by using the direction key:");
	pDC->TextOut(width,220,"Current Win:");
	CString str0(Win1);
	pDC->TextOut(width+150,220,str0);
	
	pDC->TextOut(width,240,"Current WinWidth:");
	CString str00(Win2);
	pDC->TextOut(width+150,240,str00);

	CString str("Patient's Name");
	pDC->TextOut(width,0,str);
	str.Format("Patient's ID");
	pDC->TextOut(width,20,str);
	str.Format("Patient's Sex");
	pDC->TextOut(width,40,str);
	str.Format("Hospital's Name");
	pDC->TextOut(width,60,str);
	str.Format("Hospital's address");
	pDC->TextOut(width,80,str);
	str.Format("Date");
	pDC->TextOut(width,100,str);
	CString str1(Name);
	pDC->TextOut(width+150,0,str1);
	CString str2(Number);
	pDC->TextOut(width+150,20,str2);
	if(sex == 'F')
	{
		str.Format("Female");
		pDC->TextOut(width+150,40,str);
	}
	else
	{
		str.Format("Male");
		pDC->TextOut(width+150,40,str);
	}
	CString str3(hName);
	pDC->TextOut(width+150,60,str3);
	CString str4(hAddress);
	pDC->TextOut(width+150,80,str4);
	CString str5(Date);
	pDC->TextOut(width+150,100,str5);

*/

	return (TRUE);	
}

void DICOM::DicomData()
{
/*	long max=win+winWidth/2;
	long min=win-winWidth/2;
	long DicomData;
	int k;

	int zoom=3;

	for(k=0;k<width*height;k++)
	{
		DicomData = (*(Info+k*2))+(*(Info+k*2+1))*256;
		if(DicomData < min)
		{
			*(m_pDibBits+k*3) =   0;
			*(m_pDibBits+k*3+1) = 0;
			*(m_pDibBits+k*3+2) = 0;
		}
		else if(DicomData >max)
		{
			*(m_pDibBits+k*3) = 255;
			*(m_pDibBits+k*3+1) = 255;
			*(m_pDibBits+k*3+2) = 255;
		}
		else
		{
			*(m_pDibBits+k*3) =   (DicomData+winWidth/2-win)*256/winWidth;
			*(m_pDibBits+k*3+1) = (DicomData+winWidth/2-win)*256/winWidth;
			*(m_pDibBits+k*3+2) = (DicomData+winWidth/2-win)*256/winWidth;
		}
	}

	*/
}


void DICOM::SaveToDicom(unsigned char *m_pbit,const char *pszFilename)
{
	CFile cf;

	// Read the bitmap file data try
	cf.Open(pszFilename, CFile::modeWrite);

	long DicomData,max,min,k;
	max=win+winWidth/2;
	min=win-winWidth/2;

	//when we know DIcomdata--> see source code 
	for (int k=0;k<width*height;k++)
	{
		
		if ((*(m_pbit+k*3)==0)&&(*(m_pbit+k*3+1)==0)&&(*(m_pbit+k*3+2)==0))
		{
			DicomData=min;
		}
		else if ((*(m_pbit+k*3)==255)&&(*(m_pbit+k*3+1)==255)&&(*(m_pbit+k*3+2)==255))
		{
			DicomData=max;
		}

		else
		{
			//DicomData= 2*(*(m_pDibBits+k*3)*winWidth/256+win); // convert pixel into Dicomdata
			DicomData= (((*(m_pDibBits+k*3)+*(m_pDibBits+k*3+1)+*(m_pDibBits+k*3+2))/3)*winWidth)/256+win-winWidth/2;
			
		}
		
		long tmp1,tmp2/*=(DicomData/(2*256))*/;
		tmp1=DicomData/256;
		tmp2=DicomData-tmp1*256;
		*(Info+2*k+1)=tmp1;  //to easy calculation
		*(Info+2*k)=tmp2;

	}

	//determine 
	unsigned char tag1,tag2,tag3,tag4;
	tag1 = 0xe0;
	tag2 = 0x7f;
	tag3 = 0x10;
	tag4 = 0x00;
	for(int i=0;i<dwDibSize;i++)
	{
		if(*(pDib+i) == tag1 && *(pDib+i+1) == tag2 && *(pDib+i+2) == tag3 && *(pDib+i+3) == tag4)
		{
			pDib[i+8]=*Info;  // point to the image data area
			break;
		}
	}
	
	cf.Write(pDib,dwDibSize);



}

BOOL DICOM::SaveBitmap(HDC hDC,HBITMAP hBitmap,CString szPath)
{
/*	FILE * fp= NULL;
	fp = fopen(szPath.GetBuffer(1),"wb");
	if(fp == NULL)
		return false;

	BITMAP Bm;
	BITMAPINFO BitInfo;
	ZeroMemory(&BitInfo, sizeof(BITMAPINFO));
	BitInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	BitInfo.bmiHeader.biBitCount = 0;

	if(!::GetDIBits(hDC, hBitmap, 0, 0, NULL, &BitInfo, DIB_RGB_COLORS))
		return (false);

	Bm.bmHeight =BitInfo.bmiHeader.biHeight;
	Bm.bmWidth  = BitInfo.bmiHeader.biWidth;

	BITMAPFILEHEADER    BmHdr;

	BmHdr.bfType        = 0x4d42;   // 'BM' WINDOWS_BITMAP_SIGNATURE
	BmHdr.bfSize        = (((3 * Bm.bmWidth + 3) & ~3) * Bm.bmHeight) 
		+ sizeof(BITMAPFILEHEADER) 
		+ sizeof(BITMAPINFOHEADER);
	BmHdr.bfReserved1    = BmHdr.bfReserved2 = 0;
	BmHdr.bfOffBits      = (DWORD) sizeof(BITMAPFILEHEADER) 
		+ sizeof(BITMAPINFOHEADER);

	BitInfo.bmiHeader.biCompression = 0;
	// Writing Bitmap File Header ////
	fwrite(&BmHdr,sizeof(BITMAPFILEHEADER),1,fp);

	fwrite(&BitInfo.bmiHeader,sizeof(BITMAPINFOHEADER),1,fp);

	BYTE *pData = new BYTE[BitInfo.bmiHeader.biSizeImage + 5];

	if(!::GetDIBits(hDC, hBitmap, 0, 500, 
		pData, &BitInfo, DIB_RGB_COLORS))
		return (false);

	if(pData != NULL)
		fwrite(pData,1,BitInfo.bmiHeader.biSizeImage,fp);

	fclose(fp);
	delete (pData);
	return (true);

	*/

	return (true);
}

void DICOM::ComputeLookUpTable16()
{

// 	long winMax=4096;
// 	long winMin=0;
// 	int range = winMax - winMin;
// 	double factor = 255.0 / range;
// 	int i;
// 	for (i = 0; i < 65536; ++i)
// 	{
// 		if (i <= winMin)
// 			lut16[i] = 0;
// 		else if (i >= winMax)
// 			lut16[i] = 255;
// 		else
// 		{
// 			lut16[i] = (byte)((i - winMin) * factor);
// 		}
// 	}
	

}