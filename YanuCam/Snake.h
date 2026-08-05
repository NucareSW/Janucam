/************************************************************************
	 
	 Hung_Nucare_19.03.2013  

************************************************************************/
#pragma once

class CSnake
{
public:
	CSnake(void);
	~CSnake(void);

public:

	CPoint *Snake_Point;
	CPoint *Pre_Snake_Point;
	int Point_Num,Pre_Point_Num;
	int No_Of_Mov;
	float Coefficient;
	int  Img_Width,Img_Height;
	char *Img_Energy;
	BOOL Termination_Flag;
	int  Window_Width,Window_Height;	

	
	void SnakeAlgorithm();
	void StorePoints();
	CPoint MinEnergyPoint(int No_Of_Point);
	float InternalEnergy(int No_Of_Point,CPoint OffSet);
	float Energy1(int No_Of_Point,CPoint OffSet);
	float Energy2(int No_Of_Point,CPoint OffSet);
	CPoint MovePoint(int Index);
	float ExternalEnergy(int No_Of_Point,CPoint OffSet);
	void PointtoFrame(char *pData,int nCols,int nRows,int nBytes,int percent,int FrmCurr);
	float GetScore(CPoint ShouldMove,CPoint NowOffSet);
	double Energy3(int No_Of_Point,CPoint OffSet);

	double Energy4(int No_Of_Point,CPoint OffSet);//curvature
	CPoint ReadPoint(int Index);
	void WritePoint(CPoint temp,int Index);

	void Clear();
	void GradientImage(char *pData,int nCols,int nRows,int nBytes,int percent,int FrmCurr);
};