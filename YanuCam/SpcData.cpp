
#include "StdAfx.h"
#include "SpcData.h"


CSpcData::CSpcData(void)
: m_ElapsedTime(0), m_TotalTime(0)
, m_EC(0)
, m_vScale(1)
, m_Smooth(0)
, m_Totalcount(0)
, ulNow(0)
, ulStartTime(0)
, ulLast(0)
, ulElapsed(0)
{

	DetectorID="Det01";
DetectorType="NaI+PMT";
Location="Laboratory";
m_Ch=Nochn;
m_ChCnt.SetSize(Nochn);
m_SmoCnt.SetSize(Nochn);
m_CPS.SetSize(2100);
TotalCount=0;
InstantCount=0;
m_TimeStarted=0;
m_ElapsedTime=0;
m_Time1stStarted = CTime::GetCurrentTime();
m_Time1stStarted_file=0;
nYMin =0;
nYMax =300;
A=1;
B=0;
ymin=0;
y2min=0;
xmin=0;
x2min=0;


ROI1=0;
ROI2=0;
ymax=0;
y2max=0;
xmax=0;
x2max=0;
m_ROIPeak=0;

m_ROICounts=0;
m_ROIFWHM=0;

CPS=0;
CPSMAX=300;
for(int i=0;i<20;i++) Peaks[i]=0;
/*
for(int i=0;i<=5;i++)
{
	ROI3[i]=0;
	ROI4[i]=0;
	m_ROIPeak2[i]=0;

}
*/

}

CSpcData::~CSpcData(void)
{
	Clear();
}

void CSpcData::Add(UINT Ch)
{
	
	m_Ch = Ch;
	TotalCount++;
	InstantCount++;
	m_ChCnt[m_Ch]++;
	
	nYMax = max(m_ChCnt[m_Ch],nYMax);
	
	CPS++;
	CPSMAX=max(CPSMAX,CPS);
	//m_CPS[TotalCount]=
}


void CSpcData::AddH(UINT Ch,UINT Coun)
{

	
	m_Ch= Ch;
	m_ChCnt[m_Ch]=Coun;
	TotalCount += Coun;

	if (m_ChCnt[m_Ch]>nYMax)
	{
		nXMax = m_Ch;
		nYMax = m_ChCnt[m_Ch];
	}
	else 
		nYMax = max(m_ChCnt[m_Ch],nYMax);	
}


void CSpcData::FindPeaks() 
{
	xmax,x2max=0;
	ymax,y2max=0;

	double x[Nochn]={};
	double y[Nochn]={};
	double y2[Nochn]={};
	int smoo[11]={1,2,4,7,11,16, 
					11,7,4,2,1};
	
	int smoo2[21]={1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1};
	
	int P=11;int P2=21;
	
	
	
	for(int i=0; i<Nochn; i++)				
	{
		x[i]=m_ChCnt[i];
	}

	
	
	

	for (int n=10;n<Nochn-11;n++)				
	{
		y2[n]=0;
		for(int k=0;k<P2;k++)
		{
			//y2[n] += (smoo2[k]*m_ChCnt[n-10+k]*1/21);
			y2[n] += (smoo2[k]*m_ChCnt[n-10+k]);		
		}
		y2[n] = (int)(y2[n]/21);

	}

	for (int n=10;n<Nochn-11;n++)				
	{
		y[n]=0;
		for(int k=0;k<P2;k++)
		{
			//y[n] += (smoo2[k]*y2[n-10+k]*1/21);		
			y[n] += (smoo2[k]*y2[n-10+k]);	
		}
		y[n] = (int)(y[n]/21);

	}
	
	for (int n=4;n<Nochn-4;n++)
	{
		if(n>50 && y[n]>ymax && y[n]>50) 
		{
			if (y[n-10]<y[n] && y[n+10]<y[n])	
			{
				if (n<50 || y[n-100]<0.8*y[n] && y[n+100]<0.8*y[n])   
				{
							
					{
						
						ymax=(int)y[n];	xmax=n;
					}
				}
			}
		}
	}
	for (int n=4;n<Nochn-4;n++)
	{
		if(n>50 && y[n]>y2max && y[n]>50)
		{
			if (y[n-10]<y[n] && y[n+10]<y[n])
			{
				if (n<50 || y[n-100]<0.8*y[n] && y[n+100]<0.8*y[n]) 
				{
					if(abs(xmax-n)>100)			
					{
						y2max=(ULONG)y[n];
						x2max=(DWORD)n;
					}
				}
			}
			
		}
	
	}
	
	

	int xtemp;
	ULONG ytemp;
	if(xmax>x2max) {ytemp=ymax;ymax=y2max;y2max=ytemp;xtemp=xmax;xmax=x2max;x2max=xtemp;} 
	
	ymax=m_ChCnt[xmax];
	y2max=m_ChCnt[x2max];
	
	if(!m_Smooth)
	{
		for(int ii=0;ii<Nochn;ii++)							
		{
			m_SmoCnt[ii]=(DWORD)y[ii];
			m_Smooth = TRUE;
		}
	}
	


}

void CSpcData::Clear()
{

	for(int i=0;i<m_ChCnt.GetSize();i++)
	{
		m_ChCnt[i]=0;
		m_SmoCnt[i]=0;
	}
	for(int i=0; i<20; i++)
	{
		Peaks[i]=0;
	}

	m_Smooth=FALSE;
	TotalCount=0;
	m_TimeStarted=0;
	m_TotalTime=0;
	m_ElapsedTime=0;
	m_Time1stStarted = 0;
	
	nYMin =0;
	nYMax =300;
	m_Ch=Nochn;
	
	m_Time1stStarted = CTime::GetCurrentTime();
	//A=1;
	//B=0;
	ymin=0;
	y2min=0;
	xmin=0;
	x2min=0;

	ymax=0;
	y2max=0;
	xmax=0;
	x2max=0;
	m_ROIPeak=0;
	m_ROICounts=0;
	ROI2=0;
	ROI1=0;
	
	Peak_Chanel=0;
	Value_Peak=0;
	
}

void CSpcData::ROIAnalysis2ROI(void)
{
	CUIntArray ROICount;
	ROICount.SetSize(ROI2-ROI1);
	m_ROICounts = 0;
	m_ROIPeak=0;
	for(int i=0;i<20;i++) Peaks[i]=0;
	
	double yy[Nochn]={};
	double yy2[Nochn]={};
	int yymax=0;
	int smoo2[21]={1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1};
	int P2=21;
	
	int smoo3[9] = {1,1,1,1,1,1,1,1,1};
	int P3=9;

	for (int n=ROI1;n<ROI2;n++)				
	{
		yy2[n]=0;
		for(int k=0;k<P2;k++)
		{
		yy2[n] += (smoo2[k]*m_ChCnt[n-10+k]);			// yy2[n]에 ROI를 smoo2로 스무딩된값 저장
		}
		yy2[n] = (int)(yy2[n]/P2);
		m_ROICounts = m_ROICounts+m_ChCnt[n];
	}



	for (int n=ROI1;n<ROI2;n++)				
	{
		yy[n]=0;
		for(int k=0;k<P2;k++)
		{
		yy[n] += (smoo2[k]*yy2[n-10+k]);			
		}
		yy[n] = (int)(yy[n]/P2);
		
	}

	for(int i=0; i<20;i++)
	{
		yymax=0;
		for (int n=ROI1;n<ROI2;n++)
		{
			if(n>50 && yy[n]>yymax) // && yy[n]>50)
			{
				if (yy[n-10]<yy[n] && yy[n+10]<yy[n])
				{
				
					{
						if(i>1 && abs((int)Peaks[i-1]-n)>50)			
						{
							yymax=(int)yy[n];	Peaks[i]=n;
						}
						else yymax=(int)yy[n]; Peaks[i]=n;
					}
					

				}
			}
		}

	}
	
	m_ROIPeak = Peaks[0];
	for(int i=0; i<20; i++)
	{
		if(m_ChCnt[m_ROIPeak]<m_ChCnt[Peaks[i]]) m_ROIPeak = Peaks[i];
	}


	if( m_ROIPeak > 5)
		m_ROIPeak = m_ROIPeak -4;

		
	return;


}


void CSpcData::ROIAnalysis(void)
{
	for(int iii=0;iii<=5;iii++){
		m_ROIPeak2[iii]=0;
		CUIntArray ROICount;
		ROICount.SetSize(ROI4[iii]-ROI3[iii]);
		m_ROICounts2[iii] = 0;
		m_ROIPeak2[iii]=0;
		for(int i=0;i<20;i++) Peaks[i]=0;
		
		double yy[Nochn]={};
		double yy2[Nochn]={};
		int yymax=0;
		int smoo2[21]={1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1};
		int P2=21;
		
		int smoo3[9] = {1,1,1,1,1,1,1,1,1};
		int P3=9;

		for (int n=ROI3[iii];n<ROI4[iii];n++)				
		{
			yy2[n]=0;
			for(int k=0;k<P2;k++)
			{
				yy2[n] += (smoo2[k]*m_ChCnt[n-10+k]);			// yy2[n]에 ROI를 smoo2로 스무딩된값 저장
			}

			yy2[n] = (int)(yy2[n]/P2);
			m_ROICounts2[iii] = m_ROICounts2[iii]+m_ChCnt[n];
		}



		for (int n=ROI3[iii];n<ROI4[iii];n++)				
		{
			yy[n]=0;
			for(int k=0;k<P2;k++)
			{
				yy[n] += (smoo2[k]*yy2[n-10+k]);			
			}
			yy[n] = (int)(yy[n]/P2);
			
		}

		for(int i=0; i<20;i++)
		{
			yymax=0;
			for (int n=ROI3[iii];n<ROI4[iii];n++)
			{
				if(n>50 && yy[n]>yymax) // && yy[n]>50)
				{
					if (yy[n-10]<yy[n] && yy[n+10]<yy[n])
					{
					
						{
							if(i>1 && abs((int)Peaks[i-1]-n)>50)			
							{
								yymax=(int)yy[n];	
								Peaks[i]=n;
							}
							else 
							{	yymax=(int)yy[n]; 
								Peaks[i]=n;
							}
						}
						

					}
				}
			}

		}
		
		m_ROIPeak2[iii] = Peaks[0];
		for(int i=0; i<20; i++)
		{
			if(m_ChCnt[m_ROIPeak2[iii]]<m_ChCnt[Peaks[i]]) 
				m_ROIPeak2[iii] = Peaks[i];
		}


		if( m_ROIPeak2[iii] > 5)
			m_ROIPeak2[iii] = m_ROIPeak2[iii] -4;



	}
	return;

	return;
}
void CSpcData::PeakList(void)
{




}

void CSpcData::AddTime(UINT m_pdata)
{
   m_Totalcount+=m_pdata;
   GetSystemTime(&sSysTime);

   ulNow=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;

   if(ulStartTime == 0)
   {
	   ulStartTime = ulNow;
	   ulLast = ulNow;

   }

   ulElapsed = (ulNow > ulStartTime) ? (ulNow - ulLast) : (ulLast - ulNow);

}

void CSpcData::ChCntSoomth(void)
{


	double x[Nochn]={};
	double y[Nochn]={};
	double y2[Nochn]={};
	int smoo[11]={1,2,4,7,11,16, 
					11,7,4,2,1};
	
	int smoo2[21]={1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1};
	
	int P=11;int P2=21;
	
	for (int n=10;n<Nochn-11;n++)				
	{
		y2[n]=0;
		for(int k=0;k<P2;k++)
		{
			//y2[n] += (smoo2[k]*m_ChCnt[n-10+k]*1/21);
			y2[n] += (smoo2[k]*m_ChCnt[n-10+k]);		
		}
		y2[n] = (int)(y2[n]/21);

	}

	for (int n=10;n<Nochn-11;n++)				
	{
		y[n]=0;
		for(int k=0;k<P2;k++)
		{
			//y[n] += (smoo2[k]*y2[n-10+k]*1/21);		
			y[n] += (smoo2[k]*y2[n-10+k]);	
		}
		y[n] = (int)(y[n]/21);

	}
	for(int ii=0;ii<Nochn;ii++)							
	{
		m_SmoCnt[ii]=(DWORD)y[ii];
		//m_Smooth = TRUE;
	}


}
