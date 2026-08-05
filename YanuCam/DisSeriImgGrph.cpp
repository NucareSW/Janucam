// DisSeriImgGrph.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "DisSeriImgGrph.h"
#include "ThyroidAna1.h"

// CDisSeriImgGrph

IMPLEMENT_DYNAMIC(CDisSeriImgGrph, CWnd)

CDisSeriImgGrph::CDisSeriImgGrph()
{
	yoffset=0;
	nImg=0;
	NoColmn=4;
	FirstReadImg=TRUE;

	nCols=260;
	nRows=160;
	nFrame=0;

	nFrameSize=0;
	nBytesP=0;
	nLength=0;

	Dirimg=0;
	PosImg=0;

	ImgSelect=0;
	PreImg=0;
	LBtnFlg=FALSE;
	AnROIFLG=FALSE;

	size_x=0;//initialize size image,automatic resize
	size_y=255;//defaults

	pData=0;
	pDataTemp=0;
	pDataTemp1=0;


	avg_img=0;
	NoFrmArr=0;
	TimeFramArr=0;
	MaxCnt=0;

	MaxFrm=0;
	nMaxCnt=0;

	MaxCnt_pdata=0;
	MinCnt_pdata=65535;
	MaxCnt_pDataTemp=0;
	TotalPixel=0;
	Min_contrast=65535;Max_contrast=0;

	
}

CDisSeriImgGrph::~CDisSeriImgGrph()
{
	if (Dirimg)	delete [] Dirimg;
	Dirimg=0;

	if (PosImg)	delete [] PosImg;
	PosImg=0;

	if (nImg>0)
	{
		if (pData)
		{	
			int nBytes =2;
			long Length=nCols*nRows*nBytes*MaxFrm;

 			for (int i=0;i<nImg;i++) 
 			{
 				//memset(pData[i],0,Length+16);
				delete []pData[i];
 			}
 			delete []pData;		
			pData=0;
			//memset(pData,0,Length);
		

		}


	}

	if (pDataTemp>0)
	{
		int nBytes =2;
		long Length=nCols*nRows*nBytes*MaxFrm;

		delete [] pDataTemp;
		pDataTemp=0;		
		
		delete [] pDataTemp1;
		pDataTemp1=0;
		
	}


	if (NoFrmArr>0)
	{
		delete NoFrmArr;
		NoFrmArr=0;

		delete TimeFramArr;
		TimeFramArr=0;

		delete MaxCnt;
		MaxCnt=0;
	}
	


}


BEGIN_MESSAGE_MAP(CDisSeriImgGrph, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_CREATE()
	ON_WM_VSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()
// CDisSeriImgGrph message handlers




void CDisSeriImgGrph::OnPaint()
{
	CThyroidAna1 *pDlg=(CThyroidAna1*)GetParent();
	if(pDlg->Tab_stt==1)
	{
		if (nImg>0)
		{

			if (pData)
			{	
				int nBytes =2;
				long Length=nCols*nRows*nBytes*MaxFrm;

				for (int i=0;i<nImg;i++) 
				{
					//memset(pData[i],0,Length+16);
					delete []pData[i];
				}
				delete []pData;		
				pData=0;
				//memset(pData,0,Length);


			}

			if (Dirimg)	delete [] Dirimg;
			Dirimg=0;

			if (PosImg)	delete [] PosImg;
			PosImg=0;

			if (NoFrmArr>0)
			{
				delete NoFrmArr;
				NoFrmArr=0;

				delete TimeFramArr;
				TimeFramArr=0;

				delete MaxCnt;
				MaxCnt=0;
			}


			if (pDataTemp>0)
			{
				int nBytes =2;
				long Length=nCols*nRows*nBytes*MaxFrm;

				delete [] pDataTemp;
				pDataTemp=0;		

				delete [] pDataTemp1;
				pDataTemp1=0;
			}


			FirstReadImg=TRUE;

			//update information when changing tab
			nImg=SearchImgID();


			int nRows1=nImg/NoColmn;
			if (nImg%NoColmn>0)	nRows1=nRows1+1;

			m_siVert.nMin = 0;
			m_siVert.nMax = (nRows1)*255; //set size of sreen
			m_siVert.nPage = (nRows1)*255*0.05; //size of scroll	
			m_siVert.nPos = 100;
			m_siVert.cbSize = (nRows1)*255;
			m_siVert.fMask = SIF_ALL;
		}
		pDlg->Tab_stt=0;
	}



	


	USES_CONVERSION;
	CBufferDC dc(this);

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	//_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	_G->SetTextRenderingHint((TextRenderingHint)3); //안티알리아싱

	SH_Apply_Transparent_BackGround(GetParent(),&dc,IDB_BG_INFOR,m_MainRect,tempRect);

	//--------------	-----------------------------------------------------------------------
	FontFamily fontFamily(L"Arial");///텍스트-윤고딕320
	Gdiplus::Font font(&fontFamily,13,FontStyleRegular,UnitPixel);
	Gdiplus::Font Title(&fontFamily,15,FontStyleBold,UnitPixel);

	Gdiplus::Font smallTitle(&fontFamily,13,FontStyleBold,UnitPixel);
	CString text_infor;

	Gdiplus::Font smallTitle1(&fontFamily,11,FontStyleBold,UnitPixel);


	//initialize

	//show image

	//size_x=260;
	
	//NoColmn=((m_MainRect.Width()-35-5*10)/size_x);

	int ThumnBoxCountX = NoColmn;
	int ThumnBoxCountY=nImg/NoColmn+1;
	if (nImg==0) ThumnBoxCountY=2; //initialize
	
	size_x=(m_MainRect.Width()-35-5*10)/(NoColmn);
	//size_x=260;
	//size_y=255;
	size_y=double(size_x)/double(double(nCols)/double(nRows));
	
	for(int i=0;i<ThumnBoxCountY;i++)
	{
		for (int j=0;j<ThumnBoxCountX;j++)
		{

			CRect rect1;
			rect1=CRect(size_x*j+(j+1)*10,size_y*i+(i+1)*10+yoffset,size_x*(j+1)+(j+1)*10,size_y*(i+1)+(i+1)*10+yoffset);
			Draw_box(_G,rect1);
		}
	}



		
	//read dicom image when initialize
	if (nImg>0)
	{
		if (FirstReadImg==TRUE)
		{
			ReadDICOM_FLoat();
			FirstReadImg=FALSE;

			PosImg=new CPoint[nImg];
		}
	}
	

	
	//show image
	//show first frame of image
	//show first frame of image
	
	if (FirstReadImg==FALSE)
	{
		for (int i=0;i<nImg;i++)
		{
		    int temrow,temcol;
			temrow=i/NoColmn;
			temcol=i-temrow*NoColmn;

			nBytesP=1;

			CRect rect1=CRect(size_x*temcol+(temcol+1)*10,size_y*temrow+(temrow+1)*10+yoffset,size_x*(temcol+1)+(temcol+1)*10,size_y*(temrow+1)+(temrow+1)*10+yoffset);
			PlayFrame1_Float(&dc,pData[i],nCols,nRows,0,nBytesP,rect1,0,"NULL");

			PosImg[i]=CPoint(rect1.left,rect1.top);



			//write information
			CString strtmp=Dirimg[i];
			CString date1=strtmp.Left(strtmp.GetLength()-4);
			CString time1=date1.Right(6);

			date1=date1.Left(date1.GetLength()-6);
			CString date2=date1.Right(8);

			date2=date2+"-"+time1;

			date2=date2+" (YYMMDD-hhmmss)";
			
		
		
			CString noFrame_str;
			noFrame_str.Format("%d",NoFrmArr[i]);
		
			 noFrame_str="No.Frames:  "+noFrame_str;
			
			CString timFrime;

			int m1=float(TimeFramArr[i])/float(1000); //unit ms

			timFrime.Format("%d",m1);

			timFrime="Time Frame(s): "+timFrime;


			text_infor.Format(_T("%s"),date2);
			_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF(rect1.left+5, rect1.top+15),&SolidBrush(Color(220,220,220))); 
			text_infor.ReleaseBuffer();


			text_infor.Format(_T("%s"),noFrame_str);
			_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF(rect1.left+5, rect1.bottom-45),&SolidBrush(Color(220,220,220))); 
			text_infor.ReleaseBuffer();

			text_infor.Format(_T("%s"),timFrime);
			_G->DrawString(T2W(text_infor.GetBuffer()),-1,&smallTitle1,PointF(rect1.left+5, rect1.bottom-15),&SolidBrush(Color(220,220,220))); 
			text_infor.ReleaseBuffer();	



		}	

	}


	//draw rectangle
	if (ImgSelect>0&&LBtnFlg==TRUE)
	{
		int index=ImgSelect-1;
		CRect rect1=CRect(PosImg[index].x,PosImg[index].y,PosImg[index].x+size_x,PosImg[index].y+size_y);

		_G->DrawRectangle(&Pen(Color(255*0.75,255,0,0)),rect1.left,rect1.top,rect1.Width()+1,rect1.Height()+1);		
	}


//	_G->DrawImage(&Image(m_img_TopLine),-100,23,m_MainRect.Width()+100,Image(m_img_TopLine).GetHeight());

	Graphics G(dc.GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());
	delete _G;


	//ReleaseDC(&dc);


}

void CDisSeriImgGrph::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);
	GetClientRect(&m_MainRect);
	// TODO: Add your message handler code here
	if (m_sb)
	{
		m_sb.MoveWindow(CRect(m_MainRect.right-35,m_MainRect.top,m_MainRect.right-20,m_MainRect.bottom));
	}
	m_sb.RedrawWindow();


	
}

void CDisSeriImgGrph::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);
	tempRect.left = x;
	tempRect.top = y;
	// TODO: Add your message handler code here
}
void CDisSeriImgGrph::Draw_box(Graphics *G, CRect Rect)
{

	G->FillRectangle(&SolidBrush(Color(255*0.35,0,0,0)),Rect.left,Rect.top,Rect.Width(),Rect.Height());
	G->DrawRectangle(&Pen(Color(255*0.75,0,0,0)),Rect.left,Rect.top,Rect.Width()-1,Rect.Height()-1);
}
int CDisSeriImgGrph::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CString m_inforpatient[7];
	FILE *f;
	f=fopen(_T("PatientInfor.txt"),"r");

	int count=0;
	char* str1=new char[1000];

	while(fgets(str1,1000,f))
	{
		m_inforpatient[count]=str1;
		m_inforpatient[count]=m_inforpatient[count].Left(m_inforpatient[count].GetLength()-1);
		count=count+1;
	}

	fclose(f);
	delete []str1;

	nImg=SearchImgID();
	
	
	m_sb.Create(WS_VISIBLE|WS_CHILD|SBS_VERT,CRect(0,0,0,0),this,1001);

	memset (&m_siVert, '\0', sizeof (SCROLLINFO));

	
 	int nRows= nImg/NoColmn;
 	if (nImg%NoColmn>0)	nRows=nRows+1;
 
 	m_siVert.nMin = 0;
 	m_siVert.nMax = (nRows)*255; //set size of sreen
 	m_siVert.nPage = (nRows)*255*0.05; //size of scroll	
 	m_siVert.nPos = 100;
 	m_siVert.cbSize = (nRows)*255;
 	m_siVert.fMask = SIF_ALL;

	return 0;
}

void CDisSeriImgGrph::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	switch (nSBCode)
	{
	case SB_TOP:			//	Scroll to far left/top.
		m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_ENDSCROLL:		//	End scroll.
		return;
	case SB_LINEUP:		//	Scroll left/up.
		m_siVert.nPos -= 1;
		if (m_siVert.nPos < m_siVert.nMin)
			m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_LINEDOWN:		//	Scroll right/down.
		m_siVert.nPos += 1;
		if (m_siVert.nPos > m_siVert.nMax)
			m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_PAGEUP:		//	Scroll one page left/up.
		m_siVert.nPos -= m_siVert.nPage;
		if (m_siVert.nPos < m_siVert.nMin)
			m_siVert.nPos = m_siVert.nMin;
		break;
	case SB_PAGEDOWN:		//	Scroll one page right/down.
		m_siVert.nPos += m_siVert.nPage;
		if (m_siVert.nPos > m_siVert.nMax)
			m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_BOTTOM:			//	Scroll to far right/bottom.
		m_siVert.nPos = m_siVert.nMax;
		break;
	case SB_THUMBPOSITION:	//	Scroll to absolute position. The current position is specified by the nPos parameter.
		m_siVert.nPos = nPos;
		break;
	case SB_THUMBTRACK:		//	Drag scroll box to specified position. The current position is specified by the nPos parameter
		m_siVert.nPos = nPos;
		break;
	}
	m_siVert.fMask = SIF_ALL;
	m_sb.SetScrollInfo (&m_siVert, TRUE);
	yoffset=-m_siVert.nPos;
	RedrawWindow();
}
void CDisSeriImgGrph::ReadDICOM_FLoat()
{
	if (nImg>0) 
	{

		//int MaxFrm=0;
		for (int i=0;i<nImg;i++)
		{
			CDicomLib dicom;
			CString szName=Dirimg[i];
			NoFrmArr[i]=dicom.CalNumFrame(szName);
			TimeFramArr[i]=dicom.CalTimeFrame(szName);

			if (NoFrmArr[i]>MaxFrm)
			{
				MaxFrm=NoFrmArr[i];
			}
		}




		//nFrame=50;
		int nBytes =2;
		long Length=nCols*nRows*nBytes*MaxFrm;

		pData=new unsigned short *[nImg];

		for (int i=0;i<nImg;i++)
		{
			pData[i]=new unsigned short[Length/2];

			for (int j=0;j<Length/2;j++)
			{			
				pData[i][j]=0;
			}

		}


		char *pData_tmp;
		pData_tmp=new char[Length];
		for (int i=0;i<Length;i++)
		{			
			pData_tmp[i]=NULL;
		}




		for (int i=0;i<nImg;i++)
		{
			CDicomLib dicom;
			CString szName=Dirimg[i];


			pData_tmp=dicom.LoadWOConvert(pData_tmp,szName,nCols,nRows,NoFrmArr[i],nBytes);

			long nLength1=nCols*nRows*NoFrmArr[i];

		//	FILE *f;
		//	f=fopen("datachck.txt","w");

			for (int j=0;j<nLength1;j++)
			{
				unsigned char c1=(unsigned char)pData_tmp[j*2];
				unsigned char c2=(unsigned char)pData_tmp[j*2+1];
				unsigned short m1=c1+c2*256;
				pData[i][j]=m1;
			//	fprintf(f,"%d\n",m1);
			}			

		//	fclose(f);
		}



		//initialize memory of pdataTemp
		pDataTemp=new unsigned short[Length/2];
		pDataTemp1=new unsigned short[Length/2];	

		for (int i=0;i<Length/2;i++)
		{
			pDataTemp[i]=0;
			pDataTemp1[i]=0;
		}


		if (pData_tmp) 
		{

			delete [] pData_tmp;
			pData_tmp=NULL;


		}






	}

}

int CDisSeriImgGrph::SearchImgID()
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
 
 	//initially DirImage
 	if (cnt>0)
 	{
 		Dirimg=new CString[cnt];
		NoFrmArr=new int[cnt];	
		TimeFramArr=new int[cnt];	
		MaxCnt=new int[cnt];
 
 	}


 
 	cnt=0;
 
 	for (int i=0;i<subFolderList.size();i++)
 	{
//  		CString temp1=DirImg;
//  		CString temp;
//  		temp=subFolderList[i].Left(temp1.GetLength());
 
 		//if (temp==temp1)
 		//{
 			Dirimg[cnt]=subFolderList[i];				
 			cnt=cnt+1;
 		//}
 	}


	return cnt;


}

// void CDisSeriImgGrph::PlayFrame1(CBufferDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect)
// {
// 
// 	CDC dcMem;
// 	CEnBitmap m_bitmap;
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
// 	bbits=DataImg(bbits,pData,nCols,nRows,PosFrame,nBytes);
// 	m_bitmap.CreateBitmap(sizeIMGX,sizeIMGY,1,Bps,bbits);
// 	m_bitmap.GrayImage();
// 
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
// 		pDC->SetStretchBltMode(COLORONCOLOR); //스트레치블릿 확대시 그림 찢어지는현상을 해결해줌
// 		pDC->StretchBlt(rectAngRot.left,rectAngRot.top,rectAngRot.Width(),rectAngRot.Height(),&dcMem,0,0,BM.bmWidth, BM.bmHeight,SRCCOPY);
// 		dcMem.SelectObject(pOldBM);
// 		dcMem.DeleteDC();
// 	}
// 	memset(bbits,0,size);
// 	free(bbits);
// 
// 
// }


void CDisSeriImgGrph::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (nImg>0)
	{
 	
 		ImgSelect=ReIndexImg(point);

		//reset
		if (ImgSelect>=0&&ImgSelect<=nImg)
		{
			if (ImgSelect!=PreImg)
			{

				//reset
				CThyroidAna1 *pDlg=(CThyroidAna1*)GetParent();
				pDlg->ROIAna.Clear();
				pDlg->ROIAna.Clrmap_mode="NULL";
				pDlg->AngRota=0;
				pDlg->Curr_Clrmap=IDR_MN_BW;
				pDlg->Pre_Clrmap=IDR_MN_BW;
				pDlg->Curr_Filter=0;
				pDlg->Pre_Filter=0;



				pDlg->ROIGrph.ClearAll();
				pDlg->ROIGrph.m_IntenData.Clear();
				pDlg->ROIGrph.Count_ROI=0;
				pDlg->ROIGrph.RedrawWindow();

				//reset histogram graph
				pDlg->HistGrwnd.m_hist.Clear();
				//pDlg->RedrawWindow();
				RedrawWindow();			

			}
		
		

			PreImg=ImgSelect;
			if (ImgSelect>0)
			{			
				CThyroidAna1 *pDlg=(CThyroidAna1*)GetParent();    

				LBtnFlg=TRUE; 
				AnROIFLG=TRUE;		

				ULONG Sum1=0;

				nFrame=NoFrmArr[ImgSelect-1];
				nLength=nCols*nRows*nFrame;		

			
				MaxCnt_pdata=0;
				Min_contrast=65535;
				Max_contrast=0;

				int *Histtmp=new int[65535];
				for (int i=0;i<65535;i++)
				{
					Histtmp[i]=0;
				}

				TotalPixel=0;
				//save
				int cnt=0;

				pDlg->HistGrwnd.m_hist.Clear();
				pDlg->HistGrwnd.min_pt=CPoint(pDlg->HistGrwnd.rcData.left,pDlg->HistGrwnd.rcData.bottom);
				pDlg->HistGrwnd.max_pt=CPoint(pDlg->HistGrwnd.rcData.right,pDlg->HistGrwnd.rcData.top);
			


				int max1=0;


				for (int i=0;i<nLength;i++)
				{
					pDataTemp[i]=pData[ImgSelect-1][i];				
					pDataTemp1[i]=pData[ImgSelect-1][i];


					int m1=pDataTemp[i];

					if (m1>max1)
					{
						max1=m1;
					}
					Sum1=Sum1+m1;

					if(m1>0)
					{
						cnt=cnt+1;
						Histtmp[m1]=Histtmp[m1]+1;
					}

					if (pDlg->HistGrwnd.m_hist.MaxValue<pDataTemp[i])
					{	
						pDlg->HistGrwnd.m_hist.MaxValue=pDataTemp[i];
					}	

					//calculate histogram
					
					unsigned short m_ch1=pDataTemp[i];						

					m_ch1=int((double(m_ch1)/double(pDlg->HistGrwnd.m_hist.MaxValue)*double(4096)));

					if (m_ch1>4095||m_ch1<=0) continue;
					pDlg->HistGrwnd.m_hist.Add(m_ch1);						
					
				}


				pDataTemp=GaussFilt(pDataTemp,pData[ImgSelect-1],nRows,nCols,nLength,nFrame,GAUS_SIGMA);
				pDataTemp1=GaussFilt(pDataTemp1,pData[ImgSelect-1],nRows,nCols,nLength,nFrame,GAUS_SIGMA);

// 				FILE *f;
// 
// 
// 				f=fopen(_T("data111.txt"),"w");
// 				
// 				for (int i=0;i<nLength;i++)
// 				{
// 					float m1=pDataTemp[i];
// 
// 					fprintf(f,"%lf\n",m1);
// 					
// 					
// 				}
// 
// 				fclose(f);


				if(cnt==0)cnt=1;
				avg_img=double(Sum1)/double(cnt);
				TotalPixel=cnt;
	
				MaxCnt_pdata=pDlg->HistGrwnd.m_hist.MaxValue;
				MaxCnt_pDataTemp=pDlg->HistGrwnd.m_hist.MaxValue;	

				pDlg->ROIAna.nFrame=nFrame;

				//calculate maximum and minimum for contrast function
				double  tmp;
				tmp=double(cnt)*double(Contrast_Q_ratio)/double(100);

				for (int i=0;i<65535;i++)
				{
					if (Histtmp[i]>0)
					{				
			
						if (Histtmp[i]>tmp)
						{
							if (i<Min_contrast)
							{
								Min_contrast=i;
							}
						}

						//find maximum value for contrast
						if (Histtmp[i]<tmp)
						{
							if (i>Max_contrast)
							{
								Max_contrast=i;
							}
						}

					}
				}


				delete [] Histtmp;

				//initialize memory

				//start
				if(pDlg->ROIGrph.TotalCnt_roi) 
				{
					delete [] pDlg->ROIGrph.TotalCnt_roi;
				}
				if(pDlg->ROIGrph.Totalpixel_roi) delete [] pDlg->ROIGrph.Totalpixel_roi;
				if(pDlg->ROIGrph.Max_roi) delete [] pDlg->ROIGrph.Max_roi;
				if(pDlg->ROIGrph.Min_roi) delete [] pDlg->ROIGrph.Min_roi;
				if(pDlg->ROIGrph.Avg_roi) delete [] pDlg->ROIGrph.Avg_roi;
				if(pDlg->ROIGrph.Var_roi) delete [] pDlg->ROIGrph.Var_roi;
				if(pDlg->ROIGrph.Std_roi) delete [] pDlg->ROIGrph.Std_roi;
				if(pDlg->ROIGrph.Median_roi) delete []pDlg->ROIGrph.Median_roi;
				if(pDlg->ROIGrph.Size_roi) delete [] pDlg->ROIGrph.Size_roi;

				pDlg->ROIGrph.TotalCnt_roi=new double [nFrame];
				pDlg->ROIGrph.Totalpixel_roi=new double [nFrame];
				pDlg->ROIGrph.Max_roi=new double [nFrame];
				pDlg->ROIGrph.Min_roi=new double [nFrame];
				pDlg->ROIGrph.Avg_roi=new double [nFrame];
				pDlg->ROIGrph.Var_roi=new double [nFrame];
				pDlg->ROIGrph.Std_roi=new double [nFrame];
				pDlg->ROIGrph.Median_roi=new double [nFrame];
				pDlg->ROIGrph.Size_roi=new double [nFrame];

				for (int i=0;i<nFrame;i++)
				{
					pDlg->ROIGrph.TotalCnt_roi[i]=0;
					pDlg->ROIGrph.Totalpixel_roi[i]=0;
					pDlg->ROIGrph.Max_roi[i]=0;
					pDlg->ROIGrph.Min_roi[i]=0;
					pDlg->ROIGrph.Avg_roi[i]=0;
					pDlg->ROIGrph.Var_roi[i]=0;
					pDlg->ROIGrph.Std_roi[i]=0;
					pDlg->ROIGrph.Median_roi[i]=0;
					pDlg->ROIGrph.Size_roi[i]=0;

				}

				

				//end


				int m1=float(TimeFramArr[ImgSelect-1])/float(1000); //unit ms
				pDlg->ROIAna.timeFrm=m1;
				timeFrm=m1;

				pDlg->ROIGrph.Totaltime=timeFrm*nFrame;
				pDlg->ROIGrph.nFrame=nFrame;
				pDlg->ROIGrph.TimeFrame=timeFrm;
				

				pDlg->ROIGrph.nMaxCnt=max1/*MaxCnt[ImgSelect-1]*/;
				//nMaxCnt=MaxCnt[ImgSelect-1];
				nMaxCnt=max1;

				pDlg->CurrFrame=0;
				pDlg->AngRota=0;

				pDlg->RedrawWindow(CRect(pDlg->m_rect_plan.left-10,pDlg->m_rect_plan.top-10,pDlg->m_rect_plan.right+50,pDlg->m_rect_plan.bottom));

				pDlg->RedrawWindow(CRect(pDlg->m_MainRect.Width()*0.75-10,pDlg->m_MainRect.bottom*0.4+15-10,pDlg->m_MainRect.Width()*0.8,pDlg->m_MainRect.bottom*0.4+15+20));

				pDlg->ROIAna.Vertex_Rect_Pre=-1;
				pDlg->ROIAna.Vertex_Cir_Pre=-1;
				
				pDlg->ROIAna.Vertex_Poly_Pre=-1;

				pDlg->ROIAna.RedrawWindow(); 
				

				pDlg->LoadDICOM(ImgSelect-1);

				RedrawWindow();		

				// Update histogram
				//show histogram
				//pDataTemp=pDataTemp+128;
				//pDlg->HistGrwnd.m_hist.Clear();
				//pDlg->HistGrwnd.First=TRUE;
				//pDlg->HistGrwnd.min_pt=CPoint(pDlg->HistGrwnd.rcData.left,pDlg->HistGrwnd.rcData.bottom);
				//pDlg->HistGrwnd.max_pt=CPoint(pDlg->HistGrwnd.rcData.right,pDlg->HistGrwnd.rcData.top);

				//show histogram
// 				for (int i=0;i<nLength;i++)
// 				{
// 					unsigned short m_ch1=pDataTemp[i];						
// 					
// 					m_ch1=int((double(m_ch1)/double(pDlg->HistGrwnd.m_hist.MaxValue)*double(4096)));
// 
// 					if (m_ch1>4095||m_ch1<=0) continue;
// 					pDlg->HistGrwnd.m_hist.Add(m_ch1);
// 				}			

			

				pDlg->HistGrwnd.RedrawWindow();
				//reset
				pDlg->Reset_Zoom_Bright_Contrast();


			}

			

		}
		

	}


	CWnd::OnLButtonDown(nFlags, point);
}
void CDisSeriImgGrph::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (nImg>0)
	{
		int index;
		index=ReIndexImg(point);

		if (index>0&&ImgSelect==index)
		{
			LBtnFlg=FALSE;
			AnROIFLG=FALSE;

			ImgSelect=0;
			CThyroidAna1 *pDlg=(CThyroidAna1*)GetParent();   
			pDlg->ROIAna.Clrmap_mode="NULL";
			pDlg->AngRota=0;
			pDlg->Curr_Clrmap=IDR_MN_BW;		
			pDlg->Pre_Clrmap=IDR_MN_BW;
			pDlg->Curr_Filter=0;
			pDlg->Pre_Filter=0;


			pDlg->ROIGrph.ClearAll();
			pDlg->ROIGrph.m_IntenData.Clear();
			pDlg->ROIGrph.Count_ROI=0;
			pDlg->ROIGrph.RedrawWindow();


			pDlg->ROIAna.RedrawWindow();        
			pDlg->HistGrwnd.m_hist.Clear();
			pDlg->HistGrwnd.min_pt=CPoint(pDlg->HistGrwnd.rcData.left,pDlg->HistGrwnd.rcData.bottom);
			pDlg->HistGrwnd.max_pt=pDlg->HistGrwnd.min_pt;
			//pDlg->RedrawWindow();
	
			pDlg->HistGrwnd.m_hist.Clear();
			pDlg->HistGrwnd.RedrawWindow();


			RedrawWindow();	

		}
	}

	CWnd::OnLButtonDblClk(nFlags, point);
}

int CDisSeriImgGrph::ReIndexImg(CPoint p1)
{
	int index=-1;
	float rate;
	rate =1;
	
	for (int i=0;i<nImg;i++)
	{
		//rectangle, it's image boundary 
		CPoint PointImg[4];
 		PointImg[0]=PosImg[i];
 		PointImg[1].x=PosImg[i].x+size_x;
 		PointImg[1].y=PosImg[i].y;
 		PointImg[2].x=PosImg[i].x+size_x;
		PointImg[2].y=PosImg[i].y+size_y*rate;
		PointImg[3].x=PosImg[i].x;
 		PointImg[3].y=PosImg[i].y+size_y*rate;
 
 
 		if (PointInPoly(PointImg,p1,4)==TRUE)
 		{
 			index=i+1;
 		}

	}

	return index;


}
void CDisSeriImgGrph::CLearALL()
{
	if (Dirimg)	delete [] Dirimg;
	Dirimg=0;

	if (PosImg)	delete [] PosImg;
	PosImg=0;

	if (nImg>0)
	{
		if (pData)
		{	
			int nBytes =2;
			long Length=nCols*nRows*nBytes*MaxFrm;

			for (int i=0;i<nImg;i++) 
			{
				//memset(pData[i],0,Length+16);
				delete []pData[i];
			}
			delete []pData;		
			pData=0;
			//memset(pData,0,Length);
			free(pData);

		}


	}

	if (pDataTemp>0)
	{
		delete pDataTemp;
		pDataTemp=0;

		//	memset(pDataTemp,0,Length);
		free(pDataTemp);


		delete pDataTemp1;
		pDataTemp1=0;

		//	memset(pDataTemp1,0,Length);
		free(pDataTemp1);
	}


	if (NoFrmArr>0)
	{
		delete NoFrmArr;
		NoFrmArr=0;

		delete TimeFramArr;
		TimeFramArr=0;

		delete MaxCnt;
		MaxCnt=0;
	}

	yoffset=0;
	nImg=0;
	NoColmn=4;
	FirstReadImg=TRUE;

	nCols=260;
	nRows=160;
	nFrame=0;

	nFrameSize=0;
	nBytesP=0;
	nLength=0;

	Dirimg=0;
	PosImg=0;

	ImgSelect=0;
	PreImg=0;
	LBtnFlg=FALSE;
	AnROIFLG=FALSE;

	size_x=0;//initialize size image,automatic resize
	size_y=255;//defaults

	pData=0;
	pDataTemp=0;
	pDataTemp1=0;


	avg_img=0;
	NoFrmArr=0;
	TimeFramArr=0;
	MaxCnt=0;

	MaxFrm=0;
	nMaxCnt=0;

	MaxCnt_pdata=0;
	MinCnt_pdata=65535;
	MaxCnt_pDataTemp=0;
	TotalPixel=0;

	Min_contrast=65535;Max_contrast=0;
}