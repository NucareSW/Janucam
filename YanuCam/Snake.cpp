#include "StdAfx.h"
#include "Snake.h"

CSnake::CSnake(void)
{
	Snake_Point=NULL;
	Termination_Flag=FALSE;
	No_Of_Mov=0;
	Pre_Snake_Point=NULL;
	Coefficient=0;
	Img_Energy=0;
}

CSnake::~CSnake(void)
{
	Clear();
}

void CSnake::SnakeAlgorithm()
{
	Termination_Flag=FALSE;

	CPoint temp, SnakePoint;
	No_Of_Mov=0;

	StorePoints();

	for (int i=0;i<Point_Num;i++)
	{
		temp=MinEnergyPoint(i);

		SnakePoint = this->ReadPoint(i);
		if(SnakePoint.x!=temp.x && SnakePoint.y!=temp.y)
		{
			No_Of_Mov++;
			this->WritePoint(temp,i);
		}
	}
	if (No_Of_Mov==0)
	{
		Termination_Flag=TRUE;
	}
}

void CSnake::StorePoints()
{
	if (Pre_Snake_Point==NULL)
	{
		Pre_Point_Num=Point_Num;
		Pre_Snake_Point=new CPoint[Point_Num];
	}
	else
	{
		if (Pre_Point_Num!=Point_Num)
		{
			delete []Pre_Snake_Point;
			Pre_Point_Num=Point_Num;
			Pre_Snake_Point=new CPoint[Point_Num];
		}
			
	}

	for(int i=0;i<Point_Num;i++)
	{
		CPoint temp=Snake_Point[i];
		Pre_Snake_Point[i]=Snake_Point[i];
	}

}

CPoint CSnake::MinEnergyPoint(int No_Of_Point)
{
	float MinEnergy=1000000;
	float Energy;
	float MaxEnergy=-1000;

	float i_x,i_y,_ix,_iy;
	float Direction_X,Direction_Y;

	CPoint MinPoint,OffSet;
	Coefficient = 0.7;

	for(int i=-1;i<2;i++)
	{	
		for(int j=-1;j<2;j++)
		{
			OffSet.x=i;OffSet.y=j;
			Energy = this->Coefficient*this->InternalEnergy(No_Of_Point,OffSet)+(1-this->Coefficient)*(this->ExternalEnergy(No_Of_Point,OffSet));

			if(Energy<MinEnergy)
			{
				MinEnergy = Energy;
				MinPoint  = OffSet;
			}
		}
	}


	OffSet.x = OffSet.y =0;
	Energy = this->Coefficient*this->InternalEnergy(No_Of_Point,OffSet)+(1-this->Coefficient)*(this->ExternalEnergy(No_Of_Point,OffSet));
	if(Energy == MinEnergy)
		MinPoint = OffSet;
	OffSet = MinPoint;
	MinPoint.x = this->ReadPoint(No_Of_Point).x + OffSet.x;
	MinPoint.y = this->ReadPoint(No_Of_Point).y + OffSet.y;

	return MinPoint; //absolutely position

}
float CSnake::InternalEnergy(int No_Of_Point,CPoint OffSet)
{
	float Lamida1 = 0;
	float Lamida2=0;
	float Lamida3=0;
	float Lamida4=0;

	Lamida1=0;
	Lamida2 = 0.6;
	Lamida3 = 0.2;
	Lamida4 = 0.2;

	float Enr_temp=0;
	Enr_temp=Lamida1*this->Energy1(No_Of_Point,OffSet)+ Lamida2*this->Energy2(No_Of_Point,OffSet)+ Lamida3* this->Energy3(No_Of_Point,OffSet)+ Lamida4*this->Energy4(No_Of_Point,OffSet);
	
	return Enr_temp;
}

float CSnake::Energy1(int No_Of_Point,CPoint OffSet)
{
	double ix,iy;
	double _ix,_iy,i_x,i_y;
	
	ix = Pre_Snake_Point[No_Of_Point].x+OffSet.x;
	iy = Pre_Snake_Point[No_Of_Point].y+OffSet.y;	

	int i=(No_Of_Point+1)%Point_Num;
	int j=(No_Of_Point-1+Point_Num)%Point_Num;

	i_x= Pre_Snake_Point[(No_Of_Point+1)%Point_Num].x;
	i_y= Pre_Snake_Point[(No_Of_Point+1)%Point_Num].y;

	_ix= Pre_Snake_Point[(No_Of_Point-1+Point_Num)%Point_Num].x;
	_iy= Pre_Snake_Point[(No_Of_Point-1+Point_Num)%Point_Num].y;

	double Result1;

	Result1 = 0.5*((2*ix - _ix - i_x)*(2*ix - _ix - i_x) + (2*iy - _iy - i_y)*(2*iy - _iy - i_y))
		/((ix-_ix)*(ix-_ix)+(iy-_iy)*(iy-_iy)+(ix-i_x)*(ix-i_x)+(iy-i_y)*(iy-i_y));
	return Result1;

}
float CSnake::Energy2(int No_Of_Point,CPoint OffSet)
{
	int ix,iy;
	int _ix,_iy;

	return GetScore(MovePoint(No_Of_Point),OffSet);

}
double CSnake::Energy3(int No_Of_Point,CPoint OffSet)
{
	int StaticNo = -1;
	float _ix,_iy,i_x,i_y;
	double Dis=0;
	float  ix,iy;
	float  TempIx,TempIy;
	static float MaxDis,MinDis;

	ix = this->Pre_Snake_Point[No_Of_Point].x;
	iy = this->Pre_Snake_Point[No_Of_Point].y;


	if(StaticNo != No_Of_Point)
	{
		StaticNo = No_Of_Point;

		i_x= this->Pre_Snake_Point[(No_Of_Point+1)%this->Point_Num].x;
		i_y= this->Pre_Snake_Point[(No_Of_Point+1)%this->Point_Num].y;

		_ix= this->Pre_Snake_Point[(No_Of_Point-1+this->Point_Num)%this->Point_Num].x;
		_iy= this->Pre_Snake_Point[(No_Of_Point-1+this->Point_Num)%this->Point_Num].y;

		if(No_Of_Point ==0)
		{
			Dis = 0;
			for(int i=0;i<this->Point_Num;i++)
			{
				Dis += (
					(this->Pre_Snake_Point[(i+1)%this->Point_Num].x-this->Pre_Snake_Point[i].x)*
					(this->Pre_Snake_Point[(i+1)%this->Point_Num].x-this->Pre_Snake_Point[i].x)
					+
					(this->Pre_Snake_Point[(i+1)%this->Point_Num].y-this->Pre_Snake_Point[i].y)*
					(this->Pre_Snake_Point[(i+1)%this->Point_Num].y-this->Pre_Snake_Point[i].y)
					);
			}
			Dis /= (this->Point_Num); 
		}

		float TempDis;
		MaxDis =-1;
		MinDis =10000;
		for(int i=0;i<9;i++)
		{
			TempIx = ix-1 + i%3;
			TempIy = iy-1 + i%3;
			////Max,Min Dis
			TempDis = fabs(Dis-(TempIx-i_x)*(TempIx-i_x)-(TempIy-i_y)*(TempIy-i_y));

			if(TempDis>MaxDis)	MaxDis = TempDis;
			if(TempDis<MinDis)	MinDis = TempDis;
		}

		TempIx = ix + OffSet.x;
		TempIy = iy + OffSet.y;
		
	}

	return (fabs(Dis-(TempIx-i_x)*(TempIx-i_x)-(TempIy-i_y)*(TempIy-i_y))-MinDis)/(MaxDis-MinDis);

}

double CSnake::Energy4(int No_Of_Point,CPoint OffSet)//curvature
{
	int StaticNo = -1;
	float ix,iy;
	float TempIx,TempIy;

	ix = this->Pre_Snake_Point[No_Of_Point].x;
	iy = this->Pre_Snake_Point[No_Of_Point].y;

	float _ix,_iy,i_x,i_y;
	float MaxCurv=-1;

	if(StaticNo != No_Of_Point)
	{
		StaticNo = No_Of_Point;

		i_x= this->Pre_Snake_Point[(No_Of_Point+1)%this->Point_Num].x;
		i_y= this->Pre_Snake_Point[(No_Of_Point+1)%this->Point_Num].y;

		_ix= this->Pre_Snake_Point[(No_Of_Point-1+this->Point_Num)%this->Point_Num].x;
		_iy= this->Pre_Snake_Point[(No_Of_Point-1+this->Point_Num)%this->Point_Num].y;

		float TempCurv;

		MaxCurv =-1;

		for(int i=0;i<9;i++)
		{
			TempIx = ix-1 + i%3;
			TempIy = iy-1 + i%3;

			TempCurv = (_ix+i_x-2*TempIx)*(_ix+i_x-2*TempIx)+(_iy+i_y-2*TempIy)*(_iy+i_y-2*TempIy);
			if(TempCurv>MaxCurv)
				MaxCurv = TempCurv;
		}
	}

	TempIx = ix + OffSet.x;
	TempIy = iy + OffSet.y;

	return ((_ix+i_x-2*TempIx)*(_ix+i_x-2*TempIx)+(_iy+i_y-2*TempIy)*(_iy+i_y-2*TempIy))/MaxCurv;

}
CPoint CSnake::MovePoint(int Index)
{
	int ix,iy;
	int _ix,_iy;
	int ix_,iy_;
	float Energy,MaxEnergy=-1;
	float Dx,Dy;
	int i,j;
	CPoint OffSet;
	CPoint Opposite;
	OffSet.x=0;
	OffSet.y=0;

	if (ExternalEnergy(Index,OffSet)<0.392)
	{
		ix = this->Pre_Snake_Point[Index].x;
		iy = this->Pre_Snake_Point[Index].y;
		ix_= this->Pre_Snake_Point[(Index+1)%this->Point_Num].x;
		iy_= this->Pre_Snake_Point[(Index+1)%this->Point_Num].y;
		_ix= this->Pre_Snake_Point[(Index-1+this->Point_Num)%this->Point_Num].x;
		_iy= this->Pre_Snake_Point[(Index-1+this->Point_Num)%this->Point_Num].y;
		
		Dx = _ix-ix + ix_-ix;
		Dy = _iy-iy + iy_-iy;

		CPoint i1,i2;
		float i1len,i2len;
		i1.x = _ix-ix; i1.y =_iy-iy;
		i2.x = ix_-ix; i2.y =iy_-iy; 
		Opposite.x = i1.x+i2.x;
		Opposite.y = i1.y+i2.y;
		i1len = fabs(sqrt(double(i1.x*i1.x + i1.y*i1.y)));
		i2len = fabs(sqrt(double(i2.x*i2.x + i2.y*i2.y)));

		i1.x /= -1*i1len; i1.y /= -1*i1len;
		i2.x /= -1*i2len; i2.y /= -1*i2len;

		i1.x = i1.x*i2len; i1.y = i1.y*i2len;
		i2.x = i2.x*i1len; i2.y = i2.y*i1len;

		Dx = i1.x+i2.x;
		Dy = i1.y+i2.y;

		float Direction_X ,Direction_Y;
		Direction_X = ix_ - _ix;
		Direction_Y = iy_ - _iy;
		Direction_X = -1*Direction_Y;
		Direction_Y = ix_ - _ix;

		if((Direction_X*Dx+Direction_Y*Dy)<0)
		{
			for(i=-1;i<2;i++)
				for(j=-1;j<2;j++)
				{
					Energy = i*Dx+j*Dy;
					if(Energy>MaxEnergy)
					{
						MaxEnergy = Energy;
						OffSet.x =i;
						OffSet.y =j;
					}
				}
		}
		else
		{
			MaxEnergy = -1;
			for(i=-1;i<2;i++)
				for(j=-1;j<2;j++)
				{
					Energy = i*Opposite.x +j*Opposite.y;
					if(Energy>MaxEnergy)
					{
						MaxEnergy = Energy;
						OffSet.x =i;
						OffSet.y =j;
					}
				}
		}
	}




	return OffSet;



}

float CSnake::ExternalEnergy(int No_Of_Point,CPoint OffSet)
{
	float Img_Energy1;
	CPoint temp;

	LPSTR lpPtr;
	temp=Snake_Point[No_Of_Point];
	
	temp.x += OffSet.x;
	temp.y += OffSet.y;

	if (temp.x > 0&&temp.x < Img_Width && temp.y> 0&&temp.y<Img_Height)
	{
		lpPtr =	(char *)Img_Energy + \
			Img_Height*this->Img_Width-((int)temp.y+1)*Img_Width + (int)temp.x;

		Img_Energy1 = (unsigned char)*(lpPtr);
		int m=10;
	}
	
	else Img_Energy1 = 255;
	Img_Energy1 /= 255;
	return Img_Energy1;

}

void CSnake::PointtoFrame(char *pData,int nCols,int nRows,int nBytes,int percent,int FrmCurr)
{
	//Img_Width=nCols*percent/100;
	//Img_Height=nRows*percent/100;


	long FrmLength=nCols*nRows*nBytes;

 	if (Img_Energy!=NULL)
 		delete []Img_Energy;

	Img_Energy=new char[FrmLength];


	for (int i=0;i<nRows-1;i++)
	{
		for (int j=0;j<nCols-1;j++)
		{
			long temp=i*4*nCols+j*4;

			Img_Energy[temp]=pData[FrmLength*FrmCurr+i*nCols+j];
			Img_Energy[temp+1]=pData[FrmLength*FrmCurr+i*nCols+j];
			Img_Energy[temp+2]=pData[FrmLength*FrmCurr+i*nCols+j];
			Img_Energy[temp+3]=pData[FrmLength*FrmCurr+i*nCols+j];

		}
	}

}

float CSnake::GetScore(CPoint ShouldMove,CPoint NowOffSet)
{
	return sqrt(double((ShouldMove.x - NowOffSet.x)*(ShouldMove.x - NowOffSet.x)+
		(ShouldMove.y - NowOffSet.y)*(ShouldMove.y - NowOffSet.y) )) / 2*sqrt(double(2));
}

CPoint CSnake::ReadPoint(int Index)
{
	CPoint tem;
	tem.x = this->Snake_Point[Index].x+(float)(Window_Width/2-this->Img_Width/2);

	tem.y = this->Snake_Point[Index].y+(float)(Window_Height/2-this->Img_Height/2);
	return tem;
}

void CSnake::WritePoint(CPoint temp,int Index)
{
	int m_x=temp.x-(float)(Window_Width/2-this->Img_Width/2);
	int m_y=temp.y-(float)(Window_Height/2-this->Img_Height/2);
	Snake_Point[Index].x = temp.x-(float)(Window_Width/2-this->Img_Width/2);

	Snake_Point[Index].y = temp.y-(float)(Window_Height/2-this->Img_Height/2);
	
}

void CSnake::Clear()
{
	/*
	if (Snake_Point!=NULL)
	{
		delete []Snake_Point;
		Point_Num=0;
	}
	*/
	delete [] Img_Energy;
	Img_Energy=NULL;
}

void CSnake::GradientImage(char *pData,int nCols,int nRows,int nBytes,int percent,int FrmCurr)
{
	DWORD   BufSize,LineBytes;

	float TempNum;

	LPSTR     lpPtr;
	LPSTR     lpTempPtr;
	BYTE curColor;

	PointtoFrame(pData,nCols,nRows,nBytes, percent, FrmCurr);	

	//char *Energy_temp;
	LineBytes=nCols*nBytes;
	long FrmLength=nCols*nRows*nBytes;

	BufSize=FrmLength;
	//Energy_temp=0;
// 	if (Energy_temp!=NULL)
// 		delete []Energy_temp;
// 	Energy_temp=new char[20000];



// 	if (Img_Energy!=NULL)
// 		delete []Img_Energy;

	//Img_Energy=new char[FrmLength];
	//lpTempPtr=new char[FrmLength];


	//convert image to gradient

	float Template_Horz_Sobel[9]={-1,0,1,-(float)sqrt(double(2)),0,(float)sqrt(double(2)),-1,0,1};
	float Template_Horz_Sobel_Vert[9]={-1,-(float)sqrt(double(2)),-1,0,0,0,1,(float)sqrt(double(2)),1};
	float Template_M1_Sobel[9]={2,1,0,1,0,-1,0,-1,-2};
	float Template_M3_Sobel[9]={0,-1,-2,1,0,-1,2,1,0};

	float CoefArray[9];
	float coef=(float)1.0;

	for (int i=0;i<9;i++)
	{
		CoefArray[i]=Template_Horz_Sobel[i];
	}

	lpPtr=(char *)Img_Energy;
	lpTempPtr=(char *)Img_Energy;

	for(int y=1;y<nRows-1;y++)
	{
		for (int x=1;x<nCols-1;x++)
		{
			 //lpPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];

			 lpTempPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];
			
			 TempNum=(float)((unsigned char)*(lpPtr+LineBytes-1))*CoefArray[0]; 

			 TempNum+=(float)((unsigned char)*(lpPtr+LineBytes))*CoefArray[1];

			 TempNum+=(float)((unsigned char)*(lpPtr+LineBytes+1))*CoefArray[2];

			 TempNum+=(float)((unsigned char)*(lpPtr-1))*CoefArray[3];

			 TempNum+=(float)((unsigned char)*lpPtr)*CoefArray[4];

			 TempNum+=(float)((unsigned char)*(lpPtr+1))*CoefArray[5];

			 TempNum+=(float)((unsigned char)*(lpPtr-LineBytes-1))*CoefArray[6];

			 TempNum+=(float)((unsigned char)*(lpPtr-LineBytes))*CoefArray[7];

			 TempNum+=(float)((unsigned char)*(lpPtr-LineBytes+1))*CoefArray[8];

// 			TempNum*=coef;
// 
// 			if (TempNum>255)  *lpTempPtr=(BYTE)255;
// 			 
// 			else if(TempNum<0.0) 
// 				*lpTempPtr=(unsigned char)fabs(TempNum);
// 
// 			else *lpTempPtr=(BYTE)TempNum;			
		}
	}


	//difference at vertical sobel
	
	for (int i=0;i<9;i++)
	{
		CoefArray[i] = Template_Horz_Sobel_Vert[i];
	}


	for (int y=1;y<nRows-1;y++)
	{
		for (int x=1;x<nCols-1;x++)
		{
			//lpPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];

			lpTempPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];

			TempNum=(float)((unsigned char)*(lpPtr+LineBytes-1))*CoefArray[0];

			TempNum+=(float)((unsigned char)*(lpPtr+LineBytes))*CoefArray[1];

			TempNum+=(float)((unsigned char)*(lpPtr+LineBytes+1))*CoefArray[2];

			TempNum+=(float)((unsigned char)*(lpPtr-1))*CoefArray[3];

			TempNum+=(float)((unsigned char)*lpPtr)*CoefArray[4];

			TempNum+=(float)((unsigned char)*(lpPtr+1))*CoefArray[5];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes-1))*CoefArray[6];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes))*CoefArray[7];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes+1))*CoefArray[8];

			TempNum*=coef;

// 			if(TempNum>255.0) *lpTempPtr=(BYTE)255;
// 			else
// 			{
// 				if(TempNum<0.0) 
// 					TempNum=fabs(TempNum);
// 				curColor =*lpTempPtr;
// 				if((BYTE)TempNum>curColor)
// 				{
// 					*lpTempPtr=(BYTE)TempNum;
// 				}
// 			}


		}
	}

	for(int i=0;i<9;i++)
	{
		CoefArray[i] = Template_M1_Sobel[i];
	}

	for (int y=1;y<nRows-1;y++)
	{
		for (int x=1;x<nCols-1;x++)
		{
			//lpPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];

			lpTempPtr=(char *)Img_Energy[BufSize-LineBytes-y*LineBytes+x];

			TempNum=(float)((unsigned char)*(lpPtr+LineBytes-1))*CoefArray[0];

			TempNum+=(float)((unsigned char)*(lpPtr+LineBytes))*CoefArray[1];

			TempNum+=(float)((unsigned char)*(lpPtr+LineBytes+1))*CoefArray[2];

			TempNum+=(float)((unsigned char)*(lpPtr-1))*CoefArray[3];

			TempNum+=(float)((unsigned char)*lpPtr)*CoefArray[4];

			TempNum+=(float)((unsigned char)*(lpPtr+1))*CoefArray[5];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes-1))*CoefArray[6];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes))*CoefArray[7];

			TempNum+=(float)((unsigned char)*(lpPtr-LineBytes+1))*CoefArray[8];


// 			TempNum*=coef;
// 
// 			if(TempNum>255.0) *lpTempPtr=(BYTE)255;
// 			else
// 			{
// 				if(TempNum<0.0) 
// 					TempNum=fabs(TempNum);
// 				curColor =*lpTempPtr;
// 				if((BYTE)TempNum>curColor)
// 				{
// 					*lpTempPtr=(BYTE)TempNum;
// 				}
// 			}
		}
	}


	Img_Energy=lpTempPtr;
}