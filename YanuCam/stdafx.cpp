
// stdafx.cpp : source file that includes just the standard includes
// YanuCam.pch will be the pre-compiled header
// stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"


double mod(double a, double N) {return a - N*floor(a/N);} //return in range [0, N)
 MH_RGB0 HSV2RGB(MH_HSV m_hsv)
{
 	//http://www.rapidtables.com/convert/color/hsl-to-rgb.htm
 	
	MH_RGB0 rgb1;
	rgb1.R=0;
	rgb1.G=0;
	rgb1.B=0;

 	MH_RGB0 rgb0;
 
	double C=m_hsv.V*m_hsv.S;
	double m11=double(m_hsv.H)/double(60);
	double X=C*(1-abs(mod(m11,2)-1));
	double m=m_hsv.V-C;

	
 
 	if (m_hsv.H<60)
 	{
 		rgb1.R=C;
 		rgb1.G=X;
 		rgb1.B=0;
 
 	}
 	if (m_hsv.H>=60&&m_hsv.H<120)
 	{
 		rgb1.R=X;
 		rgb1.G=C;
 		rgb1.B=0;
 
 	}
 	if (m_hsv.H>=120&&m_hsv.H<180)
 	{
 		rgb1.R=0;
 		rgb1.G=C;
 		rgb1.B=X;
 
 	}
 	if (m_hsv.H>=180&&m_hsv.H<240)
 	{
 		rgb1.R=0;
 		rgb1.G=X;
 		rgb1.B=C;
 
 	}
 	if (m_hsv.H>=240&&m_hsv.H<300)
 	{
 		rgb1.R=X;
 		rgb1.G=0;
 		rgb1.B=C;
 
 	}
 	if (m_hsv.H>=300&&m_hsv.H<360)
 	{
 		rgb1.R=C;
 		rgb1.G=0;
 		rgb1.B=X;
 
 	}
 
 	rgb0.R=floor((rgb1.R+m)*255);
 	rgb0.G=floor((rgb1.G+m)*255);
 	rgb0.B=floor((rgb1.B+m)*255);
 
 
 	return rgb0;
 }
 
LPSTREAM GetPngResource(int ResourceID)
{
	LPSTREAM pStream;
	HRSRC hResource = FindResource(AfxGetApp()->m_hInstance, MAKEINTRESOURCE(ResourceID), TEXT("PNG"));
	if(!hResource) {AfxMessageBox(_T("connot open - PNG Resource"));  }    

	DWORD imageSize = SizeofResource(AfxGetApp()->m_hInstance, hResource);    
	HGLOBAL hGlobal = LoadResource(AfxGetApp()->m_hInstance, hResource);    
	LPVOID pData = LockResource(hGlobal);    

	HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, imageSize);
	LPVOID pBuffer = GlobalLock(hBuffer);

	CopyMemory(pBuffer,pData,imageSize);    
	GlobalUnlock(hBuffer);   


	HRESULT hr = CreateStreamOnHGlobal(hBuffer, TRUE, &pStream);

	return pStream;
}

void SH_Apply_Transparent_BackGround(CWnd* SuperWnd,CBufferDC* dc,int BG_Image_Resource,CRect MainRect,CRect TempRect)
{
	CRect SuperWnd_rect;
	SuperWnd->GetClientRect(&SuperWnd_rect);

	//CBufferDC dc(this);
	CPaintDC dc2(SuperWnd);
	//CBitmap  Bitmap; 

	CBitmap* m_bitmap;
	m_bitmap=new CBitmap();
	m_bitmap->LoadBitmap(BG_Image_Resource);
	if(!m_bitmap->m_hObject)
		return;

	CBitmap *pbmOld = NULL;
	//Bitmap.LoadBitmap( BG_Image_Resource );    
	BITMAP  bmpinfo;
	m_bitmap->GetBitmap( &bmpinfo );  

	CDC  dcMem;     
	dcMem.CreateCompatibleDC(&dc2);
	pbmOld = dcMem.SelectObject( m_bitmap );

	CDC BufferDC;
	CBitmap buffer_bmp;
	CBitmap* old1=NULL;

	BufferDC.CreateCompatibleDC(&dcMem);
	buffer_bmp.CreateCompatibleBitmap(&dcMem,SuperWnd_rect.Width(),SuperWnd_rect.Height());
	BITMAP  bmpinfo1;
	buffer_bmp.GetBitmap(&bmpinfo1);

	old1 = BufferDC.SelectObject(&buffer_bmp);
	BufferDC.SetStretchBltMode(COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
	BufferDC.StretchBlt( 0, 0, SuperWnd_rect.Width(), SuperWnd_rect.Height(), &dcMem, 0,0,bmpinfo.bmWidth,bmpinfo.bmHeight,SRCCOPY ); 

	dc->BitBlt(0,0,MainRect.right,MainRect.bottom,&BufferDC,TempRect.left,TempRect.top,SRCCOPY);

	dcMem.SelectObject( pbmOld );
	dcMem.DeleteDC(); 
	BufferDC.SelectObject(old1);
	BufferDC.DeleteDC();
	//dc2.DeleteDC();

    delete m_bitmap;
}
void OpenDB()
{
	//open database
	/**start*********************************************************************/	
	CString dir2;
	FILE *f;
	f=fopen("DBDir.txt","r");
	char buf;
	while(!feof(f))
	{

		fscanf(f,"%c",&buf);
		if(feof(f))break;
		dir2=dir2+buf;

	}

	fclose(f);
	CString attribute;
	CString m_dir=_T("c:/");
	CString m_path = dir2 + "\\DatabaseTB\\";  
	attribute.Format("DSN=TESTDB;DESCRIPTION=THISISTESTDB;FileType=Access;DataDirectory=%s;DBQ=%s;",m_dir,m_path);

	SQLConfigDataSource(NULL,ODBC_ADD_SYS_DSN,DNSTYPE,attribute);	

	/**end*********************************************************************/

}

  /* CGdiObject* PASCAL CDC::SelectGdiObject(HDC hDC, HGDIOBJ h)
   {
   	return CGdiObject::FromHandle(::SelectObject(hDC, h));
   }
   */
//because saved raw daa as char (-128 to 127)
//from 0-127:ok
//but from -128 to -1 corresponding 128 to 255
int Char2Int(char str)
{

	int m=0;
	m=int(str);
	if (m<0)
	{
			m=m+256;

	}
	//m=m+128;

	return m;

}
char Int2char(int n)
{
	char str=0;
	// 	if (n>0&&n<128) str=n;
	 	if(n>=128)
	 	{
	 		n=n-256;
	 		str=n;
	 	}

	//n=n-128;
	str=n;

	return str;
}
BOOL PointInPoly(CPoint *PointPolygon, CPoint p, int N)
{
	int counter = 0;
	int i;
	double xinters;
	CPoint p1,p2;

	p1 = PointPolygon[0];
	for (i=1;i<=N;i++) 

	{
		p2 = PointPolygon[i % N];
		if (p.y > MIN(p1.y,p2.y)) 
		{
			if (p.y <= MAX(p1.y,p2.y))
			{
				if (p.x <= MAX(p1.x,p2.x))
				{
					if (p1.y != p2.y) 
					{
						xinters = (p.y-p1.y)*(p2.x-p1.x)/(p2.y-p1.y)+p1.x;
						if (p1.x == p2.x || p.x <= xinters)
							counter++;
					}
				}
			}
		}
		p1 = p2;
	}
	if(counter%2==0)
	{
		return FALSE;
	}
	else
	{
		return TRUE;
	}

}

BYTE* DataImg_Float(BYTE *Data,unsigned short *pData,int maxvalue,int nCols,int nRows,int PosFrame,int Angle,CString str)
{
	//gray scale:BW
	if (str=="NULL")
	{
		//angle=0 degree
		if(Angle==0)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
					long temp=i*4*nCols+j*4;
					Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
				}
			}
		}

		//angle =90

		if (Angle==90)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(j)*nCols+nCols-i-1;
					Data[temp+2]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
				}
			}

		}

		//angle=180


		if (Angle==180)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
					long temp=i*4*nCols+j*4;
				
					Data[temp+2]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);					
				}
			}
		}

		//angle ==270
		if (Angle==270)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(nRows-j-1)*nCols+i;
					Data[temp+2]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
				}
			}
		}




	}


	if (str=="HOT")
	{

		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);			
				
				if (Data[temp+2]<255)
				{
					Data[temp+1]=0;
				}
				else
				{
					Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);	
				}
					
				if (Data[temp+1]<255)
				{
					Data[temp+0]=0;
				}
				else 
				{
					Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);
				}
									
			}
		}
	}


	//coolor
	if (str=="COOL")
	{
		int FrmLength=nCols*nRows;

		
			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
					if(pData[FrmLength*PosFrame+i*nCols+j]>0)
					{

						long temp=i*4*nCols+j*4;
						Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
						Data[temp+1]=255-float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
						Data[temp+0]=255/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
					}
				}
			}
		

	}

	//spring mode
	if (str=="SPRING")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=255/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
				Data[temp+0]=255-float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
			}
		}
	}

	//summer mode
	if (str=="SUMMER")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
				Data[temp+1]=255/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;						
				Data[temp+0]=0/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
			}
		}
	}

	//summer mode
	if (str=="AUTUMN")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=255/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
				Data[temp+0]=0/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
			}
		}
	}


		//winter mode
	if (str=="WINTER")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=0/*float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250)*/;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
				Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
			}
		}
	}


	//	//bone mode
	if (str=="BONE")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <123 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :123;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <141 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :141;						
				Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <50 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) : 50;				
			}
		}
	}


	//	//Copper mode
	if (str=="COPPER")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <255 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :255;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <141 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :141;						
				Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <50 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) : 50;				
			}
		}

	}

	//Pink 
	if (str=="PINK")
	{
		int FrmLength=nCols*nRows;

		for (int i=0;i<nRows;i++)
		{
			for (int j=0;j<nCols;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <255 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :255;					
				Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <192 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :192;						
				Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) <203 ? float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250) :203;				
			}
		}

	}
	
	return Data;

}
BYTE* DataImg(BYTE *Data,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CString str)
{
	int FrmLength=nCols*nRows*nBytes;
	
	//gray scale:BW
	if (str=="NULL")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;
				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) : 255  ; //red
				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) : 255; //blue
				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j]) : 255; //green
			}
		}
	}

	//hot color mode
	if (str=="HOT")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;
				
				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4 : 255  ; //Red
				
				if (Data[temp+2]<255)
				{
					Data[temp+1]=0;
				}
				else Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 : 255; //green

				if (Data[temp+1]<255)
				{
					Data[temp+0]=0;
				}
				else  Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 255;
			}
		}

	}

	//cool mode

	if (str=="COOL")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4 : 255  ; //Red
				
				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? 255-Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 : 0; //green

 				Data[temp+0]=255; //blue

			}
		}

	}

	//spring mode
	if (str=="SPRING")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=255  ; //Red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 255; //green

				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? 255-Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 : 0;

			}
		}

	}

	//summer mode
	if (str=="SUMMER")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 : 255  ;  //Red

				Data[temp+1]=255; //green

				Data[temp+0]=0;

			}
		}

	}

	//Autumn mod
	if (str=="AUTUMN")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=255  ;  //Red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 : 255; //green

				Data[temp+0]=0;

			}
		}

	}

	//winter mode
	if (str=="WINTER")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=0  ;  //Red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 255; //green

				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 255 ? 255-Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 0;

			}
		}

	}

	//bone mode
	if (str=="BONE")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;

				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 123 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1: 123  ; //red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 161 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 161; //blue

				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4 < 176 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*4: 176; //green
			}
		}

	}

	//Copper mode
	if (str=="COPPER")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;
	
				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2: 255  ; //red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 141? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 141; //blue

				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 50 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1: 50; //green
			}
		}

	}

	if (str=="PINK")
	{
		for (int i=0;i<nRows-1;i++)
		{
			for (int j=0;j<nCols-1;j++)
			{
				long temp=i*4*nCols+j*4;
				int a,b,c;
				a=255;
				b=182;
				c=193;

				Data[temp+2]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2 < 255 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*2: 255  ; //red

				Data[temp+1]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 192? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 : 192; //blue

				Data[temp+0]=Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1 < 203 ? Char2Int(pData[FrmLength*PosFrame+i*nCols+j])*1: 203; //green
			}
		}

	}



	return Data;

}
void PlayFrame1_Float_HDC(HDC hdc, unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str)
{
/*	int FrmLength=nCols*nRows*nBytes;

	unsigned short maxvalue=0;
	for(int i=0;i<FrmLength;i++)
	{
		long tmp=FrmLength*PosFrame+i;
		if (pData[tmp]>maxvalue)
		{
			maxvalue=pData[tmp];
		}
	}

	HDC dcMem;
	CBitmap m_bitmap;
	int Bps = 32;

	int	sizeIMGX=nCols;
	int sizeIMGY=nRows;
	int size=sizeIMGX*sizeIMGY*Bps;

	LPBYTE bbits;
	bbits=LPBYTE(malloc(size));
	memset(bbits,0,size);

	if (Angle==90||Angle==270)
	{
		sizeIMGY=nCols;
		sizeIMGX=nRows;
	}

	bbits=DataImg_Float(bbits,pData,maxvalue,nCols,nRows,PosFrame,Angle,str);

	m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);

	dcMem=CreateCompatibleDC(hdc);
//	if (dcMemCreateCompatibleDC(hdc))
	{
		CBitmap* pOldBM = SelectObject(dcMem,&m_bitmap);
		BITMAP BM;
		m_bitmap.GetBitmap(&BM);
		int wi=BM.bmWidth;
		int hi=BM.bmWidth;
		CRect rectAngRot;
		rectAngRot=rect;


		SetStretchBltMode(hdc,COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
		StretchBlt(&hdc,rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),&dcMem,0,0,BM.bmWidth, BM.bmHeight,SRCCOPY);
		SelectObject(dcMem,pOldBM);
		DeleteDC(dcMem);


	}
	//memset(bbits,0,size);
	free(bbits);
	// 
	// 	for (int i=0;i<nRows;i++) delete []PosSum1[i];
	// 	delete []PosSum1;

	*/

}


void PlayFrame1_Float(CDC* pDC, unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str)
{
	int FrmLength=nCols*nRows*nBytes;

	unsigned short maxvalue=0;
	for(int i=0;i<FrmLength;i++)
	{
		long tmp=FrmLength*PosFrame+i;
		if (pData[tmp]>maxvalue)
		{
			maxvalue=pData[tmp];
		}
	}
	
	CDC dcMem;
	CBitmap m_bitmap;
	int Bps = 32;

	int	sizeIMGX=nCols;
	int sizeIMGY=nRows;
	int size=sizeIMGX*sizeIMGY*Bps;

	LPBYTE bbits;
	bbits=LPBYTE(malloc(size));
	memset(bbits,0,size);
	
	if (Angle==90||Angle==270)
	{
		sizeIMGY=nCols;
		sizeIMGX=nRows;
	}

	//bbits=DataImg_Float_Clr(bbits,pData,maxvalue,nCols,nRows,PosFrame,Angle,str);
	bbits=DataImg_Float_Clr(bbits,pData,maxvalue,nCols,nRows,PosFrame,Angle,str);

	m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);

	if (dcMem.CreateCompatibleDC(pDC))
	{
		CBitmap* pOldBM = dcMem.SelectObject(&m_bitmap);
		BITMAP BM;
		m_bitmap.GetBitmap(&BM);
		int wi=BM.bmWidth;
		int hi=BM.bmWidth;
		CRect rectAngRot;
		rectAngRot=rect;


		pDC->SetStretchBltMode(COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
		pDC->StretchBlt(rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),&dcMem,0,0,BM.bmWidth, BM.bmHeight,SRCCOPY);
		dcMem.SelectObject(pOldBM);
		dcMem.DeleteDC();


	}
	//memset(bbits,0,size);
	free(bbits);
// 
// 	for (int i=0;i<nRows;i++) delete []PosSum1[i];
// 	delete []PosSum1;

}

double** FunctGauss(double **Gkernel,int sigma,int Kernal)
{
	double r;
	double sum1=0;
	int n1=Kernal/2;

	//generate kernalxkernal

	for (int i=-n1;i<n1+1;i++)
	{
		for (int j=-n1;j<n1+1;j++)
		{
			r=i*i+j*j;

			Gkernel[i+n1][j+n1]=(1/(PI*2*sigma*sigma))*exp(-r/(2*sigma*sigma));

			sum1=sum1+Gkernel[i+n1][j+n1];

		}
	}


	 // normalize the Kernel
	for (int i=0;i<2*n1+1;i++)
	{
		for (int j=0;j<2*n1+1;j++)
		{
			Gkernel[i][j]=Gkernel[i][j]/sum1;
		}
	}

	
	return Gkernel;

}
double Median_Sort(double *Gkernel,int sizew)
{
	double temp;
	int ix;


	for (int i=0;i<sizew*sizew;i++)
	{
		for (int j=i+1;j<sizew*sizew;j++)
		{
			if (Gkernel[i]>=Gkernel[j])
			{
				temp=Gkernel[i];
				Gkernel[i]=Gkernel[j];
				Gkernel[j]=temp;
			}

		}
	}
 
	return Gkernel[int (sizew*sizew/2)+1];
}
double Mean_Avg(double *Gkernel,int sizew)
{
	
	double Sum1=0;
	for (int i=0;i<sizew*sizew;i++)
	{
		Sum1=Sum1+Gkernel[i];
	}
	
	return (double(Sum1)/double(sizew*sizew));

}
double Min_Arr(double *Gkernel,int sizew)
{

	double Sum1=300;
	for (int i=0;i<sizew*sizew;i++)
	{
		if (Gkernel[i]<Sum1)
		{
			Sum1=Gkernel[i];
		}
	}

	return Sum1;

}

double Max_Arr(double *Gkernel,int sizew)
{

	double Sum1=0;

	for (int i=0;i<sizew*sizew;i++)
	{
		if (Gkernel[i]>Sum1)
		{
			Sum1=Gkernel[i];
		}
	}

	return Sum1;

}
double **ReadTaFile(CString name1, double **lut,int msizex,int msizey)
{
	FILE *f;
	f=fopen(name1,"r");	

	int cnt=0;
	int i=0,j=0;

	while(!feof(f))
	{
		double m1;
		fscanf(f,"%lf",&m1);
		i=int (cnt/msizex);
		j= cnt-i*msizex;

		if (i<msizey&&j<msizex)
		{
			lut[i][j]=m1;
		}
		cnt=cnt+1;
	}

	fclose(f);

	return lut;
}
int **ReadTaFile_Int(CString name1, int **lut,int msizex,int msizey)
{
// 	for (int i=0;i<msizey;i++)
// 	{
// 		for ( int j=0;j<msizex;j++)
// 		{
// 			lut[i][j]=0;
// 		}
// 	}


	FILE *f;
	f=fopen(name1,"r");	

	int cnt=0;
	int i=0,j=0;

	while(!feof(f))
	{
		double m1;
		fscanf(f,"%lf",&m1);
		i=int (cnt/msizex);
		j= cnt-i*msizex;

		if (i<msizey&&j<msizex)
		{
			lut[i][j]=int(m1);
		}
		cnt=cnt+1;
	}

	fclose(f);

	return lut;
}


double **ReadTaFile_Binary(CString name1, double **lut,int msizex,int msizey)
{
	FILE *f;
	f=fopen(name1,"rb");	

	int cnt=0;
	int i=0,j=0;

	while(!feof(f))
	{
		float m1;
		fread(&m1,1,sizeof(float),f);	
		i=int (cnt/msizex);
		j= cnt-i*msizex;

		if (i<msizey&&j<msizex)
		{
			lut[i][j]=m1;
		}
		cnt=cnt+1;
	}

	fclose(f);

	return lut;
}
int **ReadTaFile_Binary_Int(CString name1, int **lut,int msizex,int msizey)
{
	FILE *f;
	f=fopen(name1,"rb");	

	int cnt=0;
	int i=0,j=0;

	while(!feof(f))
	{
		float m1;
		fread(&m1,1,sizeof(float),f);	
		i=int (cnt/msizex);
		j= cnt-i*msizex;

		if (i<msizey&&j<msizex)
		{
			lut[i][j]=m1;
		}
		cnt=cnt+1;
	}

	fclose(f);

	return lut;
}




double **Flt_Smooth(double **out1,float in1[480][780])
{

	for (int i=0;i<MAGSIZEY;i++)
	{
		for(int j=0;j<MAGSIZEX;j++)
		{
			out1[i][j]=0;
		}
	}
	double h[3][3]={  { 0.0625 ,  0.1250,    0.0625},
	{0.1250   , 0.2500   , 0.1250},
	{0.0625  ,0.1250   , 0.0625}};


	for (int i=1;i<MAGSIZEY-1;i++)
	{
		for(int j=1;j<MAGSIZEX-1;j++)
		{
			out1[i][j]=out1[i][j]+in1[i-1][j-1]*h[0][0]+in1[i-1][j]*h[0][1]+in1[i-1][j+1]*h[0][2];

			out1[i][j]=out1[i][j]+in1[i][j-1]*h[1][0]+in1[i][j]*h[1][1]+in1[i][j+1]*h[1][2];

			out1[i][j]=out1[i][j]+in1[i+1][j-1]*h[2][0]+in1[i+1][j]*h[2][1]+in1[i+1][j+1]*h[2][2];				

		}
	}

	return out1;
}
float **imgresize(float **in1, float **out1)
{
	float sum1=0;
	for (int i=1;i<OrginY-1;i++)
	{
		for (int j=1;j<OrginX-1;j++)
		{
			sum1=sum1+in1[i*3-1][j*3-1]+in1[i*3-1][j*3]+in1[i*3-1][j*3+1];
			sum1=sum1+in1[i*3][j*3-1]+in1[i*3][j*3]+in1[i*3][j*3+1];
			sum1=sum1+in1[i*3+1][j*3-1]+in1[i*3+1][j*3]+in1[i*3+1][j*3+1];

			out1[i][j]=sum1;
			sum1=0;
		}
	}

	return out1;
}
//format :YYYYMMDD
CString Time_Modify_str(CString str)
{
	CString str1;
	str1=str;
	int mLength=str1.GetLength()-0;

	CString m_dd,m_mm,m_yy;

	int cnt=0;
	int index1[2];
	for (int i=0;i<mLength;i++)
	{
		if (str[i]=='/'||str[i]=='-')
		{
			index1[cnt]=i;
			cnt=cnt+1;

		}
	}

	m_dd=str1.Left(index1[0]);
	m_mm=str1.Mid(index1[0]+1,index1[1]-index1[0]-1);
	m_yy=str1.Mid(index1[1]+1,mLength-index1[1]-1);

	if (m_dd.GetLength()==1)
	{
		m_dd='0'+m_dd;
	}

	if (m_mm.GetLength()==1)
	{
		m_mm='0'+m_mm;
	}

	if (m_dd.GetLength()==4)
	{
		CString tmp1=m_yy;
		m_yy=m_dd;
		m_dd=tmp1;
	}




	str1=m_yy+m_mm+m_dd;
	//str1=m_yy+m_dd+m_mm;
	return str1;

}

CString InsertParseDate(CString datetime1)
{

	CString str1;

	int leng1=datetime1.GetLength();
	if (leng1<=8)
	{
		CString m_yy,m_dd,m_mm;


		m_yy=datetime1.Left(4);
		m_mm=datetime1.Mid(4,2);
		m_dd=datetime1.Right(2);

		str1=m_yy+"/"+m_mm+"/"+m_dd;
	}
	else str1=datetime1;


	return str1;
}
void UpdateSeries()
{
	int CurreSeris;
	CString id,study_name;

	CString m_inforpatient[7];
	FILE *f;
	f=fopen(_T("PatientInfor.txt"),"r");

	char* str1=new char[1000];
	int count=0;

	while(fgets(str1,1000,f))
	{
		m_inforpatient[count]=str1;
		m_inforpatient[count]=m_inforpatient[count].Left(m_inforpatient[count].GetLength()-1);
		count=count+1;
	}

	fclose(f);

	delete []str1;



	//set value
	CurreSeris=atoi(m_inforpatient[4]);
	
	id=m_inforpatient[0];
	study_name=m_inforpatient[2];


	//CurreSeris=CurreSeris+1;
	CurreSeris=ReturnNumImg();

	OpenDB();

	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	CString query;

	query.Format("UPDATE PatientList SET Series1='%d' WHERE PatientID1='%s' AND Study1='%s'",CurreSeris,id,study_name);


	db.ExecuteSQL(query);

	rs.Close();
	db.Close();

	
}

CString GetCurrentDateTime()
{

	CTime t=CTime::GetCurrentTime();
	CString m_strtime=t.Format(_T("%H:%M:%S"));

	CString hh=m_strtime.Left(2);
	CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
	CString minmin=tmp.Left(2);
	CString secs1=tmp.Right(2);

	CString time1=hh+minmin+secs1;

	COleDateTime m_date=COleDateTime::GetCurrentTime();
	CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);

	m_strdate=m_date.Format(_T("%Y/%m/%d"));


	CString date1=Time_Modify_str(m_strdate);

	CString timedatesys=date1+time1;

	return  timedatesys;

}
CString ReturnTimesys(CString id1,CString name_study1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
	OpenDB();

	/**end*********************************************************************/



	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString m_id11,m_study11;
		rs.GetFieldValue("PatientID1",m_id11);
		rs.GetFieldValue("Study1",m_study11);
		if (StrCmp(m_id11,id1)==0&&StrCmp(m_study11,name_study1)==0)
		{
			rs.GetFieldValue("timesystem1",name);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	return  name;
}
void screenCapturePart(int x, int y, int w, int h, LPCSTR fname)
{
	HDC hdcSource = GetDC(NULL);
	HDC hdcMemory = CreateCompatibleDC(hdcSource);

	int capX = GetDeviceCaps(hdcSource, HORZRES);
	int capY = GetDeviceCaps(hdcSource, VERTRES);

	HBITMAP hBitmap = CreateCompatibleBitmap(hdcSource, w, h);
	HBITMAP hBitmapOld = (HBITMAP)SelectObject(hdcMemory, hBitmap);

	BitBlt(hdcMemory, 0, 0, w, h, hdcSource, x, y, SRCCOPY);
	hBitmap = (HBITMAP)SelectObject(hdcMemory, hBitmapOld);

	DeleteDC(hdcSource);
	DeleteDC(hdcMemory);

	HPALETTE hpal = NULL;

	saveBitmap(fname, hBitmap, hpal);
}
void saveBitmap(LPCSTR filename, HBITMAP bmp, HPALETTE pal)
{
	bool result = false;
	PICTDESC pd;

	pd.cbSizeofstruct   = sizeof(PICTDESC);
	pd.picType      = PICTYPE_BITMAP;
	pd.bmp.hbitmap  = bmp;
	pd.bmp.hpal     = pal;

	LPPICTURE picture;
	HRESULT res = OleCreatePictureIndirect(&pd, IID_IPicture, false,
		reinterpret_cast<void**>(&picture));

// 	if (!SUCCEEDED(res))
// 		return false;

	LPSTREAM stream;
	res = CreateStreamOnHGlobal(0, true, &stream);

	if (!SUCCEEDED(res))
	{
		picture->Release();
		//return false;
	}

	LONG bytes_streamed;
	res = picture->SaveAsFile(stream, true, &bytes_streamed);

	HANDLE file = CreateFile(filename, GENERIC_WRITE, FILE_SHARE_READ, 0,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

	if (!SUCCEEDED(res) || !file)
	{
		stream->Release();
		picture->Release();
		//return false;
	}

	HGLOBAL mem = 0;
	GetHGlobalFromStream(stream, &mem);
	LPVOID data = GlobalLock(mem);

	DWORD bytes_written;

	result   = !!WriteFile(file, data, bytes_streamed, &bytes_written, 0);
	result  &= (bytes_written == static_cast<DWORD>(bytes_streamed));

	GlobalUnlock(mem);
	CloseHandle(file);

	stream->Release();
	picture->Release();
}
int ReturnNumImg()
{

	CString DirImg;
	FILE *f;
	f=fopen(_T("ImageDir.txt"),"r");
	char* str1=new char[1000];
	fgets(str1,1000,f);
	DirImg=CString(str1);
	fclose(f);
	delete []str1;

	DirImg=DirImg.Left(DirImg.GetLength()-1);

	CString rootFolderPath=DirImg;


	vector<CString> subFolderList;
	CFileFind   finder;
	bool        returnValue = false;
	char        fileName[_MAX_PATH];


	strcpy(fileName, rootFolderPath);
	strcat(fileName, _T("\\*.dcm"));

	BOOL bOk = finder.FindFile(fileName);
	int count=0;

	while (bOk)
	{
		bOk = finder.FindNextFile();

		if (finder.IsDots())
		{
			continue;
		}
		subFolderList.push_back(finder.GetFilePath());

	}

	finder.Close();


	int cnt=0;

	for (int i=0;i<subFolderList.size();i++)
	{
		CString temp1=DirImg;
		CString temp;
		temp=subFolderList[i].Left(temp1.GetLength());

		if (temp==temp1)
		{
			cnt=cnt+1;
		}
	}



	return cnt;


}
int Round(float x)
{
	int m=floor(x + 0.5);
	return m;
}
double **Flt_Smooth1(double **out1,double **in1)
{
	for (int i=0;i<MAGSIZEY;i++)
	{
		for(int j=0;j<MAGSIZEX;j++)
		{
			out1[i][j]=0;

		}
	}

	double h[3][3]={  { 0.0625 ,  0.1250,    0.0625},
	{0.1250   , 0.2500   , 0.1250},
	{0.0625  ,0.1250   , 0.0625}};


	for (int i=1;i<MAGSIZEY-1;i++)
	{
		for(int j=1;j<MAGSIZEX-1;j++)
		{
			out1[i][j]=out1[i][j]+in1[i-1][j-1]*h[0][0]+in1[i-1][j]*h[0][1]+in1[i-1][j+1]*h[0][2];

			out1[i][j]=out1[i][j]+in1[i][j-1]*h[1][0]+in1[i][j]*h[1][1]+in1[i][j+1]*h[1][2];

			out1[i][j]=out1[i][j]+in1[i+1][j-1]*h[2][0]+in1[i+1][j]*h[2][1]+in1[i+1][j+1]*h[2][2];				

		}
	}

	return out1;
}
double **imgresize3(double **out1, double **in1,int ysize_out, int xsize_out,int ysize_in, int xsize_in)
{
	int ntimes=Round(float(ysize_in)/float(ysize_out));
	int n_h=(float(ntimes)/float(2));

	double sum1=0;

	for(int i=1+n_h;i<ysize_out;i++)
	{
		for(int j=1+n_h;j<xsize_out;j++)
		{	
			if (((i*ntimes-2)<ysize_in)&& ((i*ntimes-1)<ysize_in)&& ((i*ntimes+0)<ysize_in))
			{
				if (((j*ntimes-2)<xsize_in)&&((j*ntimes-1)<xsize_in)&&((j*ntimes+0)<xsize_in))
				{
					sum1=sum1+in1[i*ntimes-2][j*ntimes-2]+in1[i*ntimes-2][j*ntimes-1]+in1[i*ntimes-2][j*ntimes+0];
					sum1=sum1+in1[i*ntimes-1][j*ntimes-2]+in1[i*ntimes-1][j*ntimes-1]+in1[i*ntimes-1][j*ntimes+0];
					sum1=sum1+in1[i*ntimes+0][j*ntimes-2]+in1[i*ntimes+0][j*ntimes-1]+in1[i*ntimes+0][j*ntimes+0];
					out1[i-1][j-1]=sum1;
					sum1=0;

				}
			}

		}
	}



	return out1;
}
double **Flt_Smooth2(double **out1,double **in1,int ysize,int xsize)
{
	for (int i=0;i<ysize;i++)
	{
		for(int j=0;j<xsize;j++)
		{
			out1[i][j]=0;

		}
	}

	double h[3][3]={  { 0.0625 ,  0.1250,    0.0625},
	{0.1250   , 0.2500   , 0.1250},
	{0.0625  ,0.1250   , 0.0625}};


	for (int i=1;i<ysize-1;i++)
	{
		for(int j=1;j<xsize-1;j++)
		{
			out1[i][j]=out1[i][j]+in1[i-1][j-1]*h[0][0]+in1[i-1][j]*h[0][1]+in1[i-1][j+1]*h[0][2];

			out1[i][j]=out1[i][j]+in1[i][j-1]*h[1][0]+in1[i][j]*h[1][1]+in1[i][j+1]*h[1][2];

			out1[i][j]=out1[i][j]+in1[i+1][j-1]*h[2][0]+in1[i+1][j]*h[2][1]+in1[i+1][j+1]*h[2][2];				

		}
	}

	return out1;
}



double Find_Variance(double *d,int NoCnt,double avg)
{
	double sum1=0;
	for (int i=0;i<NoCnt;i++)
	{
		sum1=sum1+(d[i]-avg)*(d[i]-avg);
	}
	
	double m_var;
	if (NoCnt==0)
	{
			m_var=22222222;
	}
	else
	{
		m_var=double(sum1)/double(NoCnt);
	}

	
	return m_var;

}

double Find_Median(double *d,int NoCnt)
{
	//double a[10]
	double m_medial=0;

	if(NoCnt==0)
	{
			m_medial=22222222;
	}
	else
	{
		double tmp=0;

		//sorting array  ascending order.
		for (int i=0;i<NoCnt;i++)
		{
			for (int j=i;j<NoCnt;j++)
			{
				if (d[i]>d[j])
				{
					tmp=d[i];
					d[i]=d[j];
					d[j]=tmp;
				}
			}
		}

		

		if (NoCnt%2==0) //Even number
		{
			int haf1=double(NoCnt)/double(2);

			m_medial=(d[haf1-1]+d[haf1])/2;
		}
		else
		{
			int haf1=double(NoCnt-1)/double(2);
			m_medial=d[haf1];
		}
	}
	return m_medial;

}
void PlayFrameBMP(CDC* pDC,  unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,CString str)
{

	int FrmLength=nCols*nRows*nBytes;

	unsigned short maxvalue=0;
	for(int i=0;i<FrmLength;i++)
	{
		long tmp=FrmLength*PosFrame+i;
		if (pData[tmp]>maxvalue)
		{
			maxvalue=pData[tmp];
		}
	}



	CDC dcMem;
	CBitmap m_bitmap;
	int Bps = 32;

	int	sizeIMGX=nCols;
	int sizeIMGY=nRows;
	int size=sizeIMGX*sizeIMGY*Bps;

	LPBYTE bbits;
	bbits=LPBYTE(malloc(size));
	memset(bbits,0,size);

	//bbits=DataImg(bbits,pData,nCols,nRows,PosFrame,nBytes,str);
	bbits=DataImg_Float(bbits,pData,maxvalue,nCols,nRows,PosFrame,0,str);


	m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);



	CImage image;	
	image.Attach(m_bitmap);	
	image.Save(_T("imgprint.bmp"), Gdiplus::ImageFormatBMP);

	// 
	// 	if (dcMem.CreateCompatibleDC(pDC))
	// 	{
	// 		CBitmap* pOldBM = dcMem.SelectObject(&m_bitmap);
	// 		BITMAP BM;
	// 		m_bitmap.GetBitmap(&BM);
	// 		int wi=BM.bmWidth;
	// 		int hi=BM.bmWidth;
	// 		CRect rectAngRot;
	// 		rectAngRot=rect;
	// 
	// 
	// 		pDC->SetStretchBltMode(COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
	// 		pDC->StretchBlt(rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),&dcMem,0,0,BM.bmWidth, BM.bmHeight,SRCCOPY);
	// 		dcMem.SelectObject(pOldBM);
	// 		dcMem.DeleteDC();
	// 
	// 
	// 	}
	memset(bbits,0,size);
	free(bbits);

}

//void ContrastFunction(CDC* pDC,unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str, int MinValue,int MaxValue, double factor1)
// {
// 	
// 	int FrmLength=nCols*nRows*nBytes;
// 
// 	unsigned short maxvalue=0;
// 	for(int i=0;i<FrmLength;i++)
// 	{
// 		long tmp=FrmLength*PosFrame+i;
// 		if (pData[tmp]>maxvalue)
// 		{
// 			maxvalue=pData[tmp];
// 		}
// 	}
// 
// 
// 	//create bitmap 24bits
// 	//CDC dcMem;
// 
// 	BITMAPINFO bmi;
// 	memset(&bmi, 0, sizeof(BITMAPINFO));
// 	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
// 	bmi.bmiHeader.biWidth = nCols;
// 	bmi.bmiHeader.biHeight = -nRows; // top-down
// 	bmi.bmiHeader.biPlanes = 1;
// 	bmi.bmiHeader.biBitCount = 32;
// 	bmi.bmiHeader.biCompression = BI_RGB;//BI_JPEG//BI_RGB;
// 	bmi.bmiHeader.biSizeImage=bmi.bmiHeader.biWidth*abs(bmi.bmiHeader.biHeight)*bmi.bmiHeader.biBitCount;
// 
// 
// 
// 	HDC hDC=pDC->GetSafeHdc();	
// 
// 
// 	int Bps = sizeof(RGBQUAD);
// 	int	sizeIMGX=nCols;
// 	int sizeIMGY=nRows;
// 	int size=sizeIMGX*sizeIMGY*Bps;
// 
// 	LPBYTE bbits=0;
// // 	bbits=LPBYTE(malloc(size));
// // 	memset(bbits,0,size);
// 
//  	if (Angle==90||Angle==270)
//  	{
//  		sizeIMGY=nCols;
//  		sizeIMGX=nRows;
//  	}
//  
//  
//  
//  	CBitmap bmp;
//  	int wi,hi;
//  	BITMAP bi;
//  
//  
//  	
//  	HBITMAP m_hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, (void**)&bbits, NULL, NULL);
// 	bbits=DataImg_Float_Contrast(bbits,pData,maxvalue,MaxValue,MinValue,factor1,sizeIMGX,sizeIMGY,PosFrame,Angle,str);
// 
// 	HDC hdcTemp = CreateCompatibleDC(hDC); 
// 	SelectObject(hdcTemp,m_hBmp);	
//  
//  	bmp.Attach(m_hBmp);		
// 	bmp.GetBitmap(&bi);	
//  	wi=bi.bmWidth;
//  	hi=bi.bmHeight;	
//  	bmp.DeleteObject();
//  	
// // 	BitBlt(hDC,rect.left,rect.top,rect.Width(),rect.Height(),hdcTemp,0,0,SRCCOPY);
//  	
//  	CRect rectAngRot;
//  	rectAngRot=rect;	
//  	StretchBlt(hDC,rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),hdcTemp,0,0,wi, hi,SRCCOPY);
//  	
// 	
// 
// 	 
//   	DeleteDC(hdcTemp);
//   	DeleteObject(m_hBmp);
//   	DeleteDC(hDC);
// 
// 	
// }
// //BYTE* DataImg_Float_Contrast(BYTE *Data,unsigned short *pData,int maxvalue,int maxvalue_contrast,int minvalue_contrast,double factor1,int nCols,int nRows,int PosFrame,int Angle,CString str)
// {
// 	float lowest=float(double(minvalue_contrast)/double(maxvalue)*double(255))*(1+factor1);
// 	float highest=float((maxvalue_contrast)/double(maxvalue)*double(255))*(1-factor1);							
// 
// 	if (str=="NULL")
// 	{
// 		//angle=0 degree
// 		if(Angle==0)
// 		{
// 			int FrmLength=nCols*nRows;
// 
// 			for (int i=0;i<nRows;i++)
// 			{
// 				for (int j=0;j<nCols;j++)
// 				{
// 					long temp=i*3*nCols+j*3;
// 					float tmp_R=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);	
// 					float tmp_G=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);	
// 					float tmp_B=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);		
// 
// 				
// 					Data[temp+2]=ReContrastValue(tmp_R,lowest,highest,factor1);					
// 					Data[temp+1]=ReContrastValue(tmp_G,lowest,highest,factor1);						
// 					Data[temp+0]=ReContrastValue(tmp_B,lowest,highest,factor1);					
// 				}
// 			}
// 
// 
// 		}
// 
// 	}
// 
// 	if (str=="COOL")
// 	{
// 		int FrmLength=nCols*nRows;
// 
// 		for (int i=0;i<nRows;i++)
// 		{
// 			for (int j=0;j<nCols;j++)
// 			{
// 				
// 				long temp=i*nCols*4 + j *4; 
// 			
//  				if (pData[FrmLength*PosFrame+i*nCols+j]>0)
//  				{
// 					
//   					float tmp_R=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);
//   					float tmp_G=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);
//   					float tmp_B=255;
//   					int tmp_val=ReContrastValue(tmp_R,lowest,highest,factor1);	
//   					
//   					
// 					Data[temp+2]=tmp_val;	
// 
// 					if (tmp_val==255)
// 					{
// 						Data[temp+1]=255-tmp_val;
// 					}
// 					else 
// 					{
// 						Data[temp+1]=255-tmp_G;
// 						Data[temp+1]=255-tmp_val;
// 					}
// 
// 		
// 					Data[temp+0]=255;
// 
// // 					Data[temp+0]=255;
// // 					Data[temp+1]=ReContrastValue(tmp_G,lowest,highest,factor1);		//green		
// // 
// // 					if((ReContrastValue(tmp_G,lowest,highest,factor1))==255)
// // 					{
// // 						Data[temp+2]=ReContrastValue(tmp_R,lowest,highest,factor1);	
// // 					}
// // 					else
// // 					{
// // 						Data[temp+2]=tmp_R;
// // 
// // 					}
// 
//  				}
// 
// // 						            Data[temp+3]=0;
// // 				 					Data[temp+2]=0;		//red			
// // 									Data[temp+1]=0;		//green				
// // 				 					Data[temp+0]=255;		//blue
// 	
// 			}
// 		}
// 
// 	}
// 
// 	return Data;
// 
// }
float ReContrastValue(float m_val,int lowest,int highest)
{
	float m1=m_val;

 	m1=(m_val-lowest)*float(255)/float(highest-lowest);
 
 	m1 = m1 < 0   ? 0   : m1;  
 	m1 = m1 > 255 ? 255 : m1;

// 
//   	if(m_val>lowest&&m_val<highest)
//   	{
//   		m1=(m_val-lowest)*float(255)/float(highest-lowest);
//   	}
//   	else if(m_val<=lowest)
//   	{
//   		m1=0;
//   	}
//   	else if (m_val>=highest)
//   	{
//   		m1=255;
//   	}
//   	
//   	if (m1<0) m1=0;
//   	if(m1>=255)m1=255;

	return m1;

}
float ReContrastValue_24bit(float m_val,int lowest,int highest,float contrast_ratio)
{
	float m1=m_val;

	float tmp1=float(highest-lowest)/float(2);

	float min1=float(lowest)-float(lowest)*float(contrast_ratio);
	
	float max1=float(highest)+float(float(16777216)-float(highest))*float(contrast_ratio);
		
	max1=16777216;
	min1=0;


	m1=(m_val-lowest)*float(max1-min1)/float(highest-lowest);

	m1 = m1 < 0   ? 0   : m1;  
	m1 = m1 > 16777216 ? 16777216 : m1;

	// 
	//   	if(m_val>lowest&&m_val<highest)
	//   	{
	//   		m1=(m_val-lowest)*float(255)/float(highest-lowest);
	//   	}
	//   	else if(m_val<=lowest)
	//   	{
	//   		m1=0;
	//   	}
	//   	else if (m_val>=highest)
	//   	{
	//   		m1=255;
	//   	}
	//   	
	//   	if (m1<0) m1=0;
	//   	if(m1>=255)m1=255;

	return m1;

}

// void PlayFrame1_Float_RGB(CDC* pDC,float **Red,float **Green, float **Blue,int nCols,int nRows,CRect rect,int Angle,CString str)
// {
// 	int FrmLength=nCols*nRows;	
// 	CDC dcMem;
// 	CBitmap m_bitmap;
// 	int Bps = 32;
// 
// 	int	sizeIMGX=nCols;
// 	int sizeIMGY=nRows;
// 	int size=sizeIMGX*sizeIMGY*Bps;
// 
// 	LPBYTE bbits;
// 	bbits=LPBYTE(malloc(size));
// 	memset(bbits,0,size);
// 
// 	if (Angle==90||Angle==270)
// 	{
// 		sizeIMGY=nCols;
// 		sizeIMGX=nRows;
// 	}
// 
// 	bbits=DataImg_Float_RGB(bbits,Red,Green,Blue,nCols,nRows,Angle,str);
// 
// 	m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);
// 
// 	if (dcMem.CreateCompatibleDC(pDC))
// 	{
// 		CBitmap* pOldBM = dcMem.SelectObject(&m_bitmap);
// 		BITMAP BM;
// 		m_bitmap.GetBitmap(&BM);
// 		int wi=BM.bmWidth;
// 		int hi=BM.bmWidth;
// 		CRect rectAngRot;
// 		rectAngRot=rect;
// 
// 
// 		pDC->SetStretchBltMode(COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
// 		pDC->StretchBlt(rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),&dcMem,0,0,BM.bmWidth, BM.bmHeight,SRCCOPY);
// 		dcMem.SelectObject(pOldBM);
// 		dcMem.DeleteDC();
// 
// 
// 	}
// 	//memset(bbits,0,size);
// 	free(bbits);
// 	// 
// 	// 	for (int i=0;i<nRows;i++) delete []PosSum1[i];
// 	// 	delete []PosSum1;
// 
// }
// BYTE* DataImg_Float_RGB(BYTE *Data,float **Red,float **Green, float **Blue,int nCols,int nRows,int Angle,CString str)
// {
// 	//gray scale:BW
// 	//if (str=="NULL")
// 	{
// 		//angle=0 degree
// 		if(Angle==0)
// 		{
// 			int FrmLength=nCols*nRows;
// 
// 			for (int i=0;i<nRows;i++)
// 			{
// 				for (int j=0;j<nCols;j++)
// 				{
// 					long temp=i*4*nCols+j*4;
// 					Data[temp+3]=0;		//anpha Bitmap 32 bits
// 					
// 					Data[temp+2]=int(Red[i][j]);	//red				
// 					Data[temp+1]=int(Green[i][j]);	//blue					
// 					Data[temp+0]=int(Blue[i][j]);		//green			
// 				}
// 			}
// 		}
// 	}
// 
// 
// 	
// 
// 	return Data;
// 
// }
WCHAR *CString2Wchar(WCHAR *wcString,CString text_infor)
{
	int maxLenW = text_infor.GetLength() * 2;
	MultiByteToWideChar(CP_ACP,0,text_infor, -1, wcString, maxLenW );

	return wcString;

}
BOOL LoadBMPImage( LPCTSTR sBMPFile, CBitmap* bitmap, CPalette *pPal )
{
	CFile file;
	if( !file.Open( sBMPFile, CFile::modeRead) )
		return FALSE;

	BITMAPFILEHEADER bmfHeader;

	// Read file header
	if (file.Read((LPSTR)&bmfHeader, sizeof(bmfHeader)) != sizeof(bmfHeader))
		return FALSE;

	// File type should be 'BM'
	if (bmfHeader.bfType != ((WORD) ('M' << 8) | 'B'))
		return FALSE;

	// Get length of the remainder of the file and allocate memory
	DWORD nPackedDIBLen = file.GetLength() - sizeof(BITMAPFILEHEADER);
	HGLOBAL hDIB = ::GlobalAlloc(GMEM_FIXED, nPackedDIBLen);
	if (hDIB == 0)
		return FALSE;

	// Read the remainder of the bitmap file.
	if (file.Read((LPSTR)hDIB, nPackedDIBLen) != nPackedDIBLen )
	{
		::GlobalFree(hDIB);
		return FALSE;
	}


	BITMAPINFOHEADER &bmiHeader = *(LPBITMAPINFOHEADER)hDIB ;
	BITMAPINFO &bmInfo = *(LPBITMAPINFO)hDIB ;

	// If bmiHeader.biClrUsed is zero we have to infer the number
	// of colors from the number of bits used to specify it.
	int nColors = bmiHeader.biClrUsed ? bmiHeader.biClrUsed : 
		1 << bmiHeader.biBitCount;

	LPVOID lpDIBBits;
	if( bmInfo.bmiHeader.biBitCount > 8 )
		lpDIBBits = (LPVOID)((LPDWORD)(bmInfo.bmiColors + bmInfo.bmiHeader.biClrUsed) + 
		((bmInfo.bmiHeader.biCompression == BI_BITFIELDS) ? 3 : 0));
	else
		lpDIBBits = (LPVOID)(bmInfo.bmiColors + nColors);

	// Create the logical palette
	if( pPal != NULL )
	{
		// Create the palette
		if( nColors <= 256 )
		{
			UINT nSize = sizeof(LOGPALETTE) + (sizeof(PALETTEENTRY) * nColors);
			LOGPALETTE *pLP = (LOGPALETTE *) new BYTE[nSize];

			pLP->palVersion = 0x300;
			pLP->palNumEntries = nColors;

			for( int i=0; i < nColors; i++)
			{
				pLP->palPalEntry[i].peRed = bmInfo.bmiColors[i].rgbRed;
				pLP->palPalEntry[i].peGreen = bmInfo.bmiColors[i].rgbGreen;
				pLP->palPalEntry[i].peBlue = bmInfo.bmiColors[i].rgbBlue;
				pLP->palPalEntry[i].peFlags = 0;
			}

			pPal->CreatePalette( pLP );

			delete[] pLP;
		}
	}

	CClientDC dc(NULL);
	CPalette* pOldPalette = NULL;
	if( pPal )
	{
		pOldPalette = dc.SelectPalette( pPal, FALSE );
		dc.RealizePalette();
	}

	HBITMAP hBmp = CreateDIBitmap( dc.m_hDC,                // handle to device context 
		&bmiHeader,     // pointer to bitmap size and format data 
		CBM_INIT,       // initialization flag 
		lpDIBBits,      // pointer to initialization data 
		&bmInfo,        // pointer to bitmap color-format data 
		DIB_RGB_COLORS);                // color-data usage 
	bitmap->Attach( hBmp );

	if( pOldPalette )
		dc.SelectPalette( pOldPalette, FALSE );

	::GlobalFree(hDIB);
	//                 bitmap->Attach(hBmp); // bug fix by Jeremy Blake
	return TRUE;
}
MH_RGB0 Float2RGB(double data1,CString Clrmode,double min1,double max1)
{
	//double min1=0;
	//double max1=255;
	MH_RGB0 rgb1;

	rgb1.R=0;rgb1.G=0;rgb1.B=0;



	//0
	if (Clrmode=="BW_LINEAR")
	{	
		double temp=data1;
		rgb1.R=temp;
		rgb1.G=temp;
		rgb1.B=temp;
	}

	//1
	if (Clrmode=="WB_LINEAR")
	{	
		double temp=255-data1;
		rgb1.R=temp;
		rgb1.G=temp;
		rgb1.B=temp;
	}

	//2

	if (Clrmode=="BWB_LINEAR")
	{	
		double temp = 2*(data1-min1) * 255/(max1-min1);

		if (temp > 255)
			temp = 511-temp;
		if (temp < 0)
			temp = 0;

		rgb1.R=temp;
		rgb1.G=temp;
		rgb1.B=temp;
	}

	//3
	if (Clrmode=="WBW_LINEAR")
	{	
		double temp = 2*(data1-min1) * 255/(max1-min1);
		if (temp > 255)
			temp = 511-temp;
		if (temp < 0)
			temp = 0;

		rgb1.R=255-temp;
		rgb1.G=255-temp;
		rgb1.B=255-temp;
	}

	//4
	if (Clrmode=="RED_TEMP")
	{	
		double scale =double(255)/double(max1-min1);
		double temp = (data1-min1)/(max1-min1);

		if (temp > 1.0)
		{
			rgb1.R=255;
			rgb1.G=255;
			rgb1.B=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			rgb1.R=0;
			rgb1.G=0;
			rgb1.B=0;
			// m_rgb0.A[i]=0;
		}
		else 
		{
			rgb1.R=temp >= 0.70 ? 255 : scale*(data1-min1)/0.70;
			rgb1.G=temp >= 0.50 ? 2*scale*(data1-min1/2.0-max1/2.0) : 0;
			rgb1.B=temp >= 0.50 ? 2*scale*(data1-min1/2.0-max1/2.0) : 0;	
			//m_rgb0.A[i] = (double(255)*temp)/double(255);
		} 		
	}

	//5
	if (Clrmode=="INV_RED_TEMP")
	{	
		double datum=(max1-data1)+min1;
		double scale =double(255)/double(max1-min1);
		double temp = (datum-min1)/(max1-min1);

		if (temp > 1.0)
		{
			rgb1.R=255;
			rgb1.G=255;
			rgb1.B=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			rgb1.R=0;
			rgb1.G=0;
			rgb1.B=0;
			//m_rgb0.A[i]=0;
		}
		else 
		{
			rgb1.R=temp >= 0.70 ? 255 : scale*(datum-min1)/0.70;
			rgb1.G=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;
			rgb1.B=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;	
			// m_rgb0.A[i] = 1-(double(255)*temp)/double(255);
		} 
	}

	//6
	if (Clrmode=="BLUE_TEMP")
	{	
		double datum=data1;
		double scale =double(255)/double(max1-min1);
		double temp = (datum-min1)/(max1-min1);		
		double r,g,b;
		if (temp > 1.0)
		{
			r=255;
			g=255;
			b=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			r=0;
			g=0;
			b=0;
			//m_rgb0.A[i]=0;
		}
		else 
		{
			r=temp >= 0.70 ? 255 : scale*(datum-min1)/0.70;
			g=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;
			b=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;	
			// m_rgb0.A[i] = 1-(double(255)*temp)/double(255);
		} 

		rgb1.R = b;
		rgb1.G = g;
		rgb1.B= r;
	}

	//7
	if (Clrmode=="INV_BLUE_TEMP")
	{	
		double datum=(max1-data1)+min1;
		double scale =double(255)/double(max1-min1);
		double temp = (datum-min1)/(max1-min1);
		double r,g,b;
		if (temp > 1.0)
		{
			r=255;
			g=255;
			b=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			r=0;
			g=0;
			b=0;
			//m_rgb0.A[i]=0;
		}
		else 
		{
			r=temp >= 0.70 ? 255 : scale*(datum-min1)/0.70;
			g=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;
			b=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;	
			// m_rgb0.A[i] = 1-(double(255)*temp)/double(255);
		} 

		rgb1.R = b;
		rgb1.G = g;
		rgb1.B= r;
	}


	//8
	if (Clrmode=="GREEN_TEMP")
	{	
		double datum=data1;
		double scale =double(255)/double(max1-min1);
		double temp = (datum-min1)/(max1-min1);
		double r,g,b;
		if (temp > 1.0)
		{
			r=255;
			g=255;
			b=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			r=0;
			g=0;
			b=0;
			//m_rgb0.A[i]=0;
		}
		else 
		{
			r=temp >= 0.70 ? 255 : scale*(datum-min1)/0.70;
			g=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;
			b=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;	
			// m_rgb0.A[i] = 1-(double(255)*temp)/double(255);
		} 


		rgb1.R = g;
		rgb1.G = r;
		rgb1.B= b;
	}

	//9
	if (Clrmode=="INV_GREEN_TEMP")
	{	

		double datum=(max1-data1)+min1;
		double scale =double(255)/double(max1-min1);
		double temp = (datum-min1)/(max1-min1);
		double r,g,b;
		if (temp > 1.0)
		{
			r=255;
			g=255;
			b=255;
			//m_rgb0.A[i]=double(255)/double(255);

		}
		else if (temp < 0.0)
		{
			r=0;
			g=0;
			b=0;
			//m_rgb0.A[i]=0;
		}
		else 
		{
			r=temp >= 0.70 ? 255 : scale*(datum-min1)/0.70;
			g=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;
			b=temp >= 0.50 ? 2*scale*(datum-min1/2.0-max1/2.0) : 0;	
			// m_rgb0.A[i] = 1-(double(255)*temp)/double(255);
		} 

		rgb1.R = g;
		rgb1.G = r;
		rgb1.B= b;
	}

	//10
	if (Clrmode=="HOT_METAL")
	{	

		double datum=(data1)+min1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;

		}

		rgb1.R = r;
		rgb1.G = g;
		rgb1.B = b;
	}

	//11

	if (Clrmode=="INV_HOT_METAL")
	{	

		double datum=(max1-data1)+min1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;


		}
		rgb1.R = r;
		rgb1.G = g;
		rgb1.B = b;
	}


	//12
	if (Clrmode=="HOT_METAL_CONTOUR")
	{	

		double datum=data1;
		double temp = 2*(datum-min1) * 0xFF/(max1-min1);
		double r,g,b;	

		if (temp > 255)
			temp = 511-temp;
		if (temp < 0)
			temp = 0;

		datum=temp;
		temp = ((datum-min1)/(max1-min1)); 

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;


		}

		rgb1.R = r;
		rgb1.G = g;
		rgb1.B = b;
	}

	//13
	if (Clrmode=="INV_HOT_METAL_CONTOUR")
	{	
		double datum=data1;
		double temp = 2*(datum-min1) * 0xFF/(max1-min1);
		double r,g,b;	

		if (temp > 255)
			temp = 511-temp;
		if (temp < 0)
			temp = 0;

		datum=temp;
		temp = ((datum-min1)/(max1-min1)); 

		temp=1-temp;
		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;

		}


		rgb1.R = r;
		rgb1.G = g;
		rgb1.B = b;
	}


	//14
	if (Clrmode=="HOT_BLUE")
	{	
		double datum=data1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;


		}		


		rgb1.R = b;
		rgb1.G = g;
		rgb1.B = r;
	}

	//15
	if (Clrmode=="INV_HOT_BLUE")
	{	
		double datum=(max1-data1)+min1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;

		}		


		rgb1.R = b;
		rgb1.G = g;
		rgb1.B = r;
	}

	//16
	if (Clrmode=="HOT_GREEN")
	{	
		double datum=data1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;

		}		

		rgb1.R = g;
		rgb1.G = r;
		rgb1.B = b;
	}

	//17
	if (Clrmode=="INV_HOT_GREEN")
	{	
		
		double datum=(max1-data1)+min1;
		//double datum=i;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	

		if (temp > 1.0)
		{
			r = 255;
			g =255;
			b =255;
		}
		else if (temp < 0.0)
		{
			r = 0;
			g =0;
			b =0;

		}

		else 
		{
			/* several "magic" numbers are used, i.e. I have no idea how they're derived, 
			but they work.....
			red: distributed between 0-181 (out of 255)
			green: distributed between 128-218 (out of 255)
			blue: distributed between 192-255 (out of 255)
			*/
			r = (temp >= (182.0/255.0)) ? 0xFF : 0xFF*temp*(255.0/182); 
			g = (temp <  (128.0/255.0)) ? 0x00 : ((temp >= (219.0/255.0)) ? 0xFF : 0xFF*(temp-128.0/255.0)*(255.0/91.0));
			b = (temp >= (192.0/255.0)) ? 0xFF*(temp-192.0/255)*(255.0/63.0) : 0x00 ;
		}		
		rgb1.R = g;
		rgb1.G = r;
		rgb1.B = b;
	}



	//18
	if (Clrmode=="SPECTRUM")
	{	
		double datum=data1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;
		hsv.V = 1.0;

		if (temp > 1.0)
		{
			hsv.H = 360.0;
			//rgba.a = 0xFF;
		} else if (temp < 0.0)
		{
			hsv.H = 0.0;
			//rgba.a = 0;
		} else
		{
			hsv.H = 360.0*temp; 
			//rgba.a = 0xFF*temp;
		}


		MH_RGB0 rgb = HSV2RGB(hsv);

		rgb1.R= rgb.R;
		rgb1.G = rgb.G;
		rgb1.B = rgb.B;

	}

	//19

	if (Clrmode=="INV_SPECTRUM")
	{	
		double datum=(max1-data1)+min1;
		//double datum=i;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;
		hsv.V = 1.0;

		if (temp > 1.0)
		{
			hsv.H = 360.0;
			//rgba.a = 0xFF;
		} else if (temp < 0.0)
		{
			hsv.H = 0.0;
			//rgba.a = 0;
		} else
		{
			hsv.H = 360.0*temp; 
			//rgba.a = 0xFF*temp;
		}


		MH_RGB0 rgb = HSV2RGB(hsv);	


		rgb1.R= rgb.R;
		rgb1.G = rgb.G;
		rgb1.B = rgb.B;

	}

	//20

	if (Clrmode=="NIH_WHITE")
	{	
		double datum=data1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;

		if (temp < 0.0) 
			hsv.V = 0.0;
		else if (temp > 0.2)
			hsv.V = 1.0;
		else
			hsv.V= 5*temp;

		if (temp > 1.0) 
		{ 
			hsv.S = hsv.H = 0.0;
			//rgba.a = 0xFF;
		} 
		else if (temp < 0.0) 
		{
			hsv.H = 300.0;
			//rgba.a = 0;
		} else
		{
			hsv.H = 300.0*(1.0-temp); 
			//rgba.a = 0xFF * temp;
		}

		MH_RGB0 rgb = HSV2RGB(hsv);


		rgb1.R= rgb.R;
		rgb1.G = rgb.G;
		rgb1.B = rgb.B;

	}

	//21
	if (Clrmode=="INV_NIH_WHITE")
	{	
		double datum=(max1-data1)+min1;
		//double datum=i;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;

		if (temp < 0.0) 
			hsv.V = 0.0;
		else if (temp > 0.2)
			hsv.V = 1.0;
		else
			hsv.V= 5*temp;

		if (temp > 1.0) 
		{ 
			hsv.S = hsv.H = 0.0;
			//rgba.a = 0xFF;
		} 
		else if (temp < 0.0) 
		{
			hsv.H = 300.0;
			//rgba.a = 0;
		} else
		{
			hsv.H = 300.0*(1.0-temp); 
			//rgba.a = 0xFF * temp;
		}

		MH_RGB0 rgb = HSV2RGB(hsv);


		rgb1.R= rgb.R;
		rgb1.G = rgb.G;
		rgb1.B = rgb.B;

	}

	//22
	if (Clrmode=="NIH")
	{	
		double datum=data1;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;

		if (temp < 0.0)
			hsv.V= 0.0;
		else if (temp > 0.2)
			hsv.V = 1.0;
		else
			hsv.V = 5*temp;

		if (temp > 1.0) 
		{
			hsv.H = 0.0;
			//rgba.a = 0xFF;
		} else if (temp < 0.0) 
		{
			hsv.H = 300.0;
			//rgba.a = 0;
		} else 
		{
			hsv.H = 300.0*(1.0-temp); 
			//rgba.a = 0xFF*temp;
		}

		MH_RGB0 rgb = HSV2RGB(hsv);

		//updated  20141117
		double thshld=2;
		if (rgb.R<=thshld&&rgb.G<=thshld&&rgb.B<=thshld)
		{
			rgb1.R= 255;
			rgb1.G = 255;
			rgb1.B = 255;

		}
		else
		{
			rgb1.R= rgb.R;
			rgb1.G = rgb.G;
			rgb1.B = rgb.B;
		}

	}

	//23
	if (Clrmode=="INV_NIH")
	{	
		double datum=(max1-data1)+min1;
		//double datum=i;
		double temp = ((datum-min1)/(max1-min1)); /* between 0.0 and 1.0 */
		double r,g,b;	
		MH_HSV hsv;

		hsv.S= 1.0;

		if (temp < 0.0)
			hsv.V= 0.0;
		else if (temp > 0.2)
			hsv.V = 1.0;
		else
			hsv.V = 5*temp;

		if (temp > 1.0) 
		{
			hsv.H = 0.0;
			//rgba.a = 0xFF;
		} else if (temp < 0.0) 
		{
			hsv.H = 300.0;
			//rgba.a = 0;
		} else 
		{
			hsv.H = 300.0*(1.0-temp); 
			//rgba.a = 0xFF*temp;
		}

		MH_RGB0 rgb = HSV2RGB(hsv);

		rgb1.R= rgb.R;
		rgb1.G = rgb.G;
		rgb1.B = rgb.B;

	}

	return rgb1;

}

BYTE* DataImg_Float_Clr(BYTE *Data,unsigned short *pData,int maxvalue,int nCols,int nRows,int PosFrame,int Angle,CString str)
{
	if (str=="NULL") //BW_linear
	{
		//angle=0 degree
		if(Angle==0)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
 					long temp=i*4*nCols+j*4;
 					Data[temp+2]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);					
 					Data[temp+1]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);						
 					Data[temp+0]=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(250);			
				}
			}
		}

		//angle =90

		if (Angle==90)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(j)*nCols+nCols-i-1;
					Data[temp+2]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
				}
			}

		}

		//angle=180


		if (Angle==180)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
					long temp=i*4*nCols+j*4;

					Data[temp+2]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(250);					
				}
			}
		}

		//angle ==270
		if (Angle==270)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(nRows-j-1)*nCols+i;
					Data[temp+2]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
					Data[temp+1]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);						
					Data[temp+0]=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(250);					
				}
			}
		}
	}

	
	//BW_linear

	//ANGLE =0


	if (str!="NULL") //BW_linear
	{
		//angle=0 degree
		if(Angle==0)
		{
			int FrmLength=nCols*nRows;
			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
 					long temp=i*4*nCols+j*4;
 					double data1=float(pData[FrmLength*PosFrame+i*nCols+j])/float(maxvalue)*float(255);
 					MH_RGB0 rgb=Float2RGB(data1,str,0,255);
 
   					Data[temp+2]=rgb.R;	//red				
   					Data[temp+1]=rgb.G;		//green				
   					Data[temp+0]=rgb.B;			//blue		
 
				}
			}

		}


		if (Angle==90)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(j)*nCols+nCols-i-1;
					double data1=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(255);	
					MH_RGB0 rgb=Float2RGB(data1,str,0,255);

					Data[temp+2]=rgb.R;	//red				
					Data[temp+1]=rgb.G;		//green				
					Data[temp+0]=rgb.B;			//blue	

				}
			}
		}


		//angle=180

		if (Angle==180)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nRows;i++)
			{
				for (int j=0;j<nCols;j++)
				{
					long temp=i*4*nCols+j*4;
					double data1=float(pData[FrmLength*PosFrame+(nRows-i-1)*nCols+(nCols-j-1)])/float(maxvalue)*float(255);
					MH_RGB0 rgb=Float2RGB(data1,str,0,255);

					Data[temp+2]=rgb.R;	//red				
					Data[temp+1]=rgb.G;		//green				
					Data[temp+0]=rgb.B;			//blue		
				}
			}
		}

		//angle ==270
		if (Angle==270)
		{
			int FrmLength=nCols*nRows;

			for (int i=0;i<nCols;i++)//260
			{
				for (int j=0;j<nRows;j++)//160
				{
					long temp=i*4*nRows+j*4;
					long tmp1=(nRows-j-1)*nCols+i;
					double data1=float(pData[FrmLength*(PosFrame+1)-tmp1])/float(maxvalue)*float(255);
					MH_RGB0 rgb=Float2RGB(data1,str,0,255);

					Data[temp+2]=rgb.R;	//red				
					Data[temp+1]=rgb.G;		//green				
					Data[temp+0]=rgb.B;			//blue		
				}
			}
		}



	}
	



	return Data;

}
unsigned short* GaussFilt(unsigned short*dataout,unsigned short*datain,int row1,int col1,long length1,int nframe1,int m_sigma)
{
	int sizek=0;
	int sigma_1=0;
	if(m_sigma%2==0)
	{
		sizek=m_sigma+1;
		sigma_1=double(m_sigma)/double(2);
	}
	else
	{
		sizek=m_sigma;
		sigma_1=double(m_sigma-1)/double(2);
	}

	if (sigma_1>0)
	{
		
		double **Gkernel;
		Gkernel=new double *[sizek];
		for (int i=0;i<sizek;i++)
		{
			Gkernel[i]=new double [sizek];
		}

		Gkernel=FunctGauss(Gkernel,m_sigma,sizek);

		for (int i=0;i<length1;i++)
		{
			dataout[i]=0;
		}

		double sum1=0;
		int FrmLength=row1*col1;

		for (int nFrm=0;nFrm<nframe1;nFrm++)
		{
			for (int i=int(sizek/2);i<row1-int(sizek/2);i++)
			{
				for (int j=int(sizek/2);j<col1-int(sizek/2);j++)
				{
					int temp=FrmLength*nFrm+i*col1+j;
					int cnt=0;

					for (int k=0;k<sizek;k++)
					{
						for (int q=0;q<sizek;q++)
						{
							int temp2=FrmLength*nFrm+(i+int(sizek/2)-k)*col1+j+int(sizek/2)-q;

							if (temp2<0||temp2>=length1) continue;

							sum1=sum1+(datain[temp2])*Gkernel[k][q];							
							cnt=cnt+1;
						}
					}						

					dataout[temp]=(int(sum1));										
					sum1=0;
				}
			}
		}

	}


	return dataout;

}

//function: Extend Image
double **ImgEx(double **out1, double **in1, int ysize_out, int xsize_out, int ysize_in, int xsize_in)
{
	//Step 1: Smooth

	double ZoomSize = double(ysize_out) / double(ysize_in);
	
	double sum1 = 0;

	int posx, posy;
	double tmpx, tmpy;
	int cnt = 0;
	for (int i = 0; i < ysize_out; i++)
	{
		for (int j = 0; j < xsize_out; j++)
		{
			tmpx = double(j) / ZoomSize + 0.5;
			tmpy = double(i) / ZoomSize + 0.5;

			posx = floor(tmpx);
			posy= floor(tmpy);

			if (posx < 0)
			{
				if (posy < 0)
				{
					out1[i][j] = in1[0][0];
				}
				else if (posy > 0 && posy < ysize_in)
				{
					out1[i][j] = in1[posy][0];
				}
				else if (posy >= ysize_in)
				{
					out1[i][j] = in1[ysize_in-1][0];
				}

			}
			else if (posx >= 0 && posx < xsize_in)
			{
				if (posy < 0)
				{
					out1[i][j] = in1[0][posx];
				}
				else if (posy > 0 && posy < ysize_in)
				{
					out1[i][j] = in1[posy][posx];
				}
				else if (posy >= ysize_in)
				{
					out1[i][j] = in1[ysize_in - 1][posx];
				}
			}
			else if (posx >= xsize_in)
			{
				if (posy < 0)
				{
					out1[i][j] = in1[0][xsize_in-1];
				}
				else if (posy > 0 && posy < ysize_in)
				{
					out1[i][j] = in1[posy][xsize_in - 1];
				}
				else if (posy >= ysize_in)
				{
					out1[i][j] = in1[ysize_in - 1][xsize_in - 1];
				}
			}
		}
	}
	
	// 2times :Convolution smooth
	out1 = ConvSmoo(out1, in1, ysize_out, xsize_out);
	
	out1 = ConvSmoo(out1, out1, ysize_out, xsize_out);

	return out1;
}

//Processing image

double **ConvSmoo(double **out1, double **in1,int ysize, int xsize)
{
	
	double h[3][3] = { { 0.0625 ,  0.1250,    0.0625 },
	{ 0.1250   , 0.2500   , 0.1250 },
	{ 0.0625  ,0.1250   , 0.0625 } };


	double sum1 = 0;
	double cnt = 0;
	for (int i = 0; i<ysize; i++)
	{
		for (int j = 0; j<xsize; j++)
		{
			sum1 = 0;
			cnt = 0;
			
			for (int k = -1; k < 2; k++)
			{
				for (int q = -1; q < 2; q++)
				{
					if (i + k >= 0 && i + k < ysize)
					{
						if (j + q >= 0 && j + q < xsize)
						{
							sum1=sum1+ in1[i + k][j + q]*h[k + 1][q + 1];
							cnt = cnt + 1;
						}
					}
				}
			}
			
				
			out1[i][j] = sum1 / cnt;
			
		}
	}

	return out1;
}

