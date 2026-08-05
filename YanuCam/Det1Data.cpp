
#include "StdAfx.h"
#include "Det1Data.h"

CDet1Data::CDet1Data(void)
: ulNow(0)
, ulStartTime(0)
, ulLast(0)
, ulElapsed(0)
{
	
	CalTime=20000;//time for calibration
	scalex=double(double(sizex+1)/double(12000));
	scaley=double(double(sizey+1)/double(4000));
	sizeX=sizex+1;
	sizeY=sizey+1;
	for (int i=0;i<sizey+1;i++)
	{
		for (int j=0;j<sizex+1;j++)
		{
			PosIn[i][j]=0;
			PosInCnt[i][j]=0;			
			//float PosSum[OrginY][OrginX];
			PosInCnt_Ping[i][j]=0;
			PosInCnt_Pong[i][j]=0;

	
		}
	}

	for (int i=0;i<OrginY;i++)
	{
		for (int j=0;j<OrginX;j++)
		{
			PosSum[i][j]=0;
		}
	}



	CalStt=FALSE; 
	TotalCount=0;

	ymax=0;
	y2max=0;
	xmax=0;
	x2max=0;
	m_Smooth=0;
	m_SmoCnt.SetSize(NoChn);
	First=TRUE;
	RelStt=FALSE;




}
CDet1Data::~CDet1Data(void)
{

}


void CDet1Data::Add(float x_msb,float y_msb,float dx,float dy,int Ch)
{
	//test function of show image

	int posx,posy;
	double tempy=double(y_msb)/double(dy);
	double tempx=double(double(x_msb)/double(dy));
	tempx=tempx*1000;//scale for accuracy
	tempy=tempy*1000;
	tempy=-tempy;//revert
	posx=double(double(tempx*scalex)+(sizex+1)/2);
	posy=double(double(tempy*scaley)+(sizey+1)/2);


	
	if (posy<sizeY&&posy>0&&posx<sizeX&&posx>0)
	{
		PosInCnt[posy][posx]++;

	}

	


}

void CDet1Data::Add1(float x_msb,float y_msb,int Ch)
{
	//test function of show image

	int posx,posy;

	double rat=3;
	double tempx=(x_msb*double(256*3)/double(12)+double(256*3)/double(2)+double(MAGSIZEX-256*3)/double(2));
	double tempy=(y_msb*double(148*3)/double(4)+double(148*3)/double(2)+double(MAGSIZEY-148*3)/double(2));	

	//posy=int(MAGSIZEY-1-tempy);
	posy=int(tempy);
	posx=int(tempx);
	
	if (posy<sizeY&&posy>=0&&posx<sizeX&&posx>=0)
	{
		PosInCnt[posy][posx]++;

	}



}
void CDet1Data::AddPing(float x_msb,float y_msb,int Ch)
{
	//test function of show image

	int posx,posy;

	double rat=3;
	double tempx=(x_msb*double(256*3)/double(12)+double(256*3)/double(2)+double(MAGSIZEX-256*3)/double(2));
	double tempy=(y_msb*double(148*3)/double(4)+double(148*3)/double(2)+double(MAGSIZEY-148*3)/double(2));	

	//posy=int(MAGSIZEY-1-tempy);
	posy=int(tempy);
	posx=int(tempx);

	if (posy<sizeY&&posy>=0&&posx<sizeX&&posx>=0)
	{
		PosInCnt_Ping[posy][posx]++;

	}



}
void CDet1Data::AddPong(float x_msb,float y_msb,int Ch)
{
	//test function of show image

	int posx,posy;

	double rat=3;
	double tempx=(x_msb*double(256*3)/double(12)+double(256*3)/double(2)+double(MAGSIZEX-256*3)/double(2));
	double tempy=(y_msb*double(148*3)/double(4)+double(148*3)/double(2)+double(MAGSIZEY-148*3)/double(2));	

	//posy=int(MAGSIZEY-1-tempy);
	posy=int(tempy);
	posx=int(tempx);

	if (posy<sizeY&&posy>=0&&posx<sizeX&&posx>=0)
	{
		PosInCnt_Pong[posy][posx]++;

	}



}
void CDet1Data::AddTimer()
{
	GetSystemTime(&sSysTime);

	ulNow=(((((sSysTime.wHour * 60) +sSysTime.wMinute) * 60) +sSysTime.wSecond) * 1000) + sSysTime.wMilliseconds;

	if(ulStartTime == 0)
	{
		ulStartTime = ulNow;
		ulLast = ulNow;
	}

	ulElapsed = (ulNow > ulStartTime) ? (ulNow - ulLast) : (ulLast - ulNow);
}
void CDet1Data::AddPMTData(int en, int posx, int posy)
{
	int no;
	no=DefinePMT(posx,posy);
	//TotalCount[no]++;
	//PMTChCnt[en]++;

}
int CDet1Data::DefinePMT(int posx,int posy)
{
	int no;
	double dist;
	for (int i=0;i<32;i++)
	{
		//dist=(CoorPMT[i].x-posx)*(CoorPMT[i].x-posx)+(CoorPMT[i].y-posy)*(CoorPMT[i].y-posy);
		if (dist<=(Dia*Dia/4))
		{
			no=i;
		}
	}
	return no;
}
void CDet1Data::FindPeak(int m_ChCnt[1024] )
{
	FILE *f;
	f=fopen("test0803.txt","w");
	for (int i=0;i<1024;i++)
	{
		fprintf(f,"%3d\n",m_ChCnt[i]);
	}
	fclose(f);
	xmax,x2max=0;
	ymax,y2max=0;

	double x[NoChn]={};
	double y[NoChn]={};
	double y2[NoChn]={};
	int smoo[11]={1,2,4,7,11,16, 
		11,7,4,2,1};

	int smoo2[21]={1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1};

	int P=11;int P2=21;



	for(int i=0; i<NoChn; i++)				
	{
		x[i]=m_ChCnt[i];
	}

	for (int n=10;n<NoChn-11;n++)				
	{
		y2[n]=0;
		for(int k=0;k<P2;k++)
		{
			//y2[n] += (smoo2[k]*m_ChCnt[n-10+k]*1/21);
			y2[n] += (smoo2[k]*m_ChCnt[n-10+k]);		
		}
		y2[n] = (int)(y2[n]/21);

	}

	for (int n=4;n<NoChn-5;n++)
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
	for (int n=4;n<NoChn-5;n++)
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
		for(int ii=0;ii<NoChn;ii++)							
		{
			m_SmoCnt[ii]=(DWORD)y[ii];
			m_Smooth = TRUE;
		}
	}

}

void CDet1Data::ClearAll()
{
	ulNow=0;
	ulStartTime=0;
	ulLast=0;
	ulElapsed=0;

	CalTime=20000;//time for calibration
	scalex=double(double(sizex+1)/double(12000));
	scaley=double(double(sizey+1)/double(4000));
	sizeX=sizex+1;
	sizeY=sizey+1;
	for (int i=0;i<sizey+1;i++)
	{
		for (int j=0;j<sizex+1;j++)
		{
			PosIn[i][j]=0;
			PosInCnt[i][j]=0;

			PosInCnt_Ping[i][j]=0;
			PosInCnt_Pong[i][j]=0;

		}
	}

	for (int i=0;i<OrginY;i++)
	{
		for (int j=0;j<OrginX+1;j++)
		{
			PosSum[i][j]=0;
		}
	}

	ymax=0;
	y2max=0;
	xmax=0;
	x2max=0;
	m_Smooth=0;
	m_SmoCnt.SetSize(NoChn);
	First=TRUE;
	RelStt=FALSE;
	TotalCount=0;

}




