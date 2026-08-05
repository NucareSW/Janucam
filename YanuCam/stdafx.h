
// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently,
// but are changed infrequently
#define IP "127.0.0.1"
#define PORT 7777

#define POINT_NUM  20
#pragma once
#define DNSTYPE "Microsoft Access Driver (*.mdb)"

#ifndef _SECURE_ATL
#define _SECURE_ATL 1
#endif

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // Exclude rarely-used stuff from Windows headers
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // some CString constructors will be explicit

// turns off MFC's hiding of some common and often safely ignored warning messages
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions


#include <afxdisp.h>        // MFC Automation classes



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC support for Internet Explorer 4 Common Controls
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // MFC support for ribbons and control bars

#include "afxdb.h" //database library
#include "odbcinst.h"//database odbc
#include <afxdhtml.h>
#include <afxsock.h>
#include "String.h"

#define MAGSIZEX   780
#define MAGSIZEY   480
#define OrginX 260  //256-1=255
#define OrginY 160
#define sizex 779//=originX/resolut
#define sizey 479
#define NoMaxWndSmoo 20
#define d0_cut 15
#define dx_cut 15

#define MAX_PATH   260 /* max. length of full pathname */
#define PROG_TIMER	102
#define PROG_START  103
#define PROG_STOP   104
#define PROG_FINISH   105
#define PROG_RUNNING 106
#define PROG_WRITEBMP 107
#define PROG_WRITEDATA 108
#define COUNT_STOP 109
#define COUNT_PROG_WRITEBMP 110
#define BOUNDARY_LINE 3
#define SENSITVE_VERTEX 10

#define GAUS_SIGMA   3

#define TS_STOP		0
#define TS_START	1
#define TS_RESET	2
#define  Contrast_Q_ratio 0.5


#define PROG_SNAKE 300

#define MIN(x,y) (x < y ? x : y)
#define MAX(x,y) (x > y ? x : y)

const double PI = 3.14159265358979323846; 

//#pragma comment(lib, "CyAPI.lib") 

#include <iostream>
#include <fstream>
#include <string>

#ifndef RGBA
#define RGBA(r,g,b,a)        ((COLORREF)( (((DWORD)(BYTE)(a))<<24) |     RGB(r,g,b) ))
#endif


#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_IA64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='ia64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif







#include <algorithm>
#include <vector>   //벡터 어레이를 사용하기 위한
using namespace std;

#include "BufferDC.h"

#include <ole2.h>
#include <GdiPlus.h>
using namespace Gdiplus;
#pragma comment(lib, "gdiplus.lib") 

#include <iostream>
#include <olectl.h>

LPSTREAM GetPngResource(int ResourceID); //png 리소스를 얻는다.

typedef struct SH_Btn_attribute{

	LPSTREAM Img_now;

	CRect rect;
	CString Title;
	Color BG_Color;
	bool IsMouse_on;
	bool IsMouse_Clicked;

	LPSTREAM Img_Mouse_Click;
	LPSTREAM Img_Mouse_On;
	LPSTREAM Img_bg;
}SH_Btn;

typedef int* IntPtr;

typedef struct MH_HSV{

	double H; // 0 ≤ H < 360
	double S;//0 ≤ S ≤ 1 
	double V;//0 ≤ L ≤ 1:
};

typedef struct MH_RGB{

	double R[256];
	double G[256];
	double B[256];
	//double A[256]; //aplha [0 1]
};

typedef struct MH_RGB0{

	double R;
	double G;
	double B;
	//double A[256]; //aplha [0 1]
};

double mod(double a, double N); 
MH_RGB0 HSV2RGB(MH_HSV m_hsv);

void SH_Apply_Transparent_BackGround(CWnd* SuperWnd,CBufferDC* dc,int BG_Image_Resource,CRect MainRect,CRect TempRect);
#include "CyAPI.h"
#pragma comment(lib, "CyAPI.lib") 

#include "resource.h"

#include "ButtonNC.h"
#include "ButtonPNG.h"
#include "skinlistctrl.h"
#include "GaussDlg.h"
#include "MedianFilt.h"
#include "MeanFlt.h"
#include "MaxFlt.h"
#include "MinFilt.h"


#include "BitmapPickerCombo.h"
#include "ColorCtrl.h"
#include "MemDC1.h" 
// #include "ColorMap.h"
#include "ClrBk.h"

#include "ColorCtrl_Frm1.h"
#include "ClrBk_Frm1.h"

#include "ColorCtrl_Frm2.h"
#include "ClrBk_Frm2.h"

#include "Det1Grph.h"	
#include "DrawROI.h"
#include "Graphwnd.h"
#include "ROIGrph.h"
#include "AnaROI.h"
#include "CompareROI.h"
#include "CompareROI1.h"
//#include "CompareROI_graph.h"
#include "TextProgressCtrl.h"
#include "HistGrph.h"
#include  "ColorBar.h"

#include "TabConstant.h"
#include "DisSeriImgGrph.h"

#include "ThyroidSumTab.h"
#include "ThyroidInfoTab.h"
#include "ThyroidParaTab.h"
#include "NewStopCon.h"
#include "AnalyzerSubTab.h"
#include "AcqAcqSubTabCtrl.h"

#include "EditPatient.h"

#include "ThyroidCtrlTab.h"
#include "ThyroidInfor.h"
#include "ThyroidAcq.h"
//#include "ThyroidAna.h"
#include "ThyroidAna1.h"
#include "ThyroidCpy.h"
#include "AddCamPre.h"
#include "SelectimgDlg.h"
#include "Result_QC.h"
#include "QC.h"
#include "QCDaily.h"

#include "ThyroidStd.h"
#include "BreastStd.h"
#include "JointStd.h"
#include "WndResizer.h"
#include "NewPatient.h"
#include "CorrectPatientInfor.h"
#include "GetWorkList.h"
#include "FilterSetting.h"
#include "DicomLib.h"


void OpenDB();
int Char2Int(char str);
char Int2char(int n);
BOOL PointInPoly(CPoint *PointPolygon, CPoint p, int N);
BYTE* DataImg(BYTE *Data,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CString str);
BYTE* DataImg_Float(BYTE *Data,unsigned short *pData,int maxvalue,int nCols,int nRows,int PosFrame,int Angle,CString str);

//void PlayFrame1(CDC* pDC,char *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,CString str);
void PlayFrameBMP(CDC* pDC, unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,CString str);
void PlayFrame1_Float(CDC* pDC,unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str);


//double FunctGass(int x,int y,int sig,double xmu,double ymu);
double** FunctGauss(double **Gkernel,int sigma,int Kernal);
double Median_Sort(double *Gkernel,int sizew);
double Mean_Avg(double *Gkernel,int sizew);
double Min_Arr(double *Gkernel,int sizew);
double Max_Arr(double *Gkernel,int sizew);

double **ReadTaFile(CString name1, double **lut,int msizex,int msizey);
int **ReadTaFile_Int(CString name1, int **lut,int msizex,int msizey);
double **ReadTaFile_Binary(CString name1, double **lut,int msizex,int msizey);
int **ReadTaFile_Binary_Int(CString name1, int **lut,int msizex,int msizey);
double **Flt_Smooth(double **out1,float in1[480][780]);
float **imgresize(float **in1, float **out1);

CString Time_Modify_str(CString str);

 void UpdateSeries();

 CString GetCurrentDateTime();

 CString InsertParseDate(CString datetime1);
 CString ReturnTimesys(CString id1,CString name_study1);
 void screenCapturePart(int x, int y, int w, int h, LPCSTR fname);
void saveBitmap(LPCSTR filename, HBITMAP bmp, HPALETTE pal);
int ReturnNumImg();
int Round(float x);
double **Flt_Smooth1(double **out1,double **in1);
double **imgresize3(double **out1, double **in1,int ysize_out, int xsize_out,int ysize_in, int xsize_in);
double **Flt_Smooth2(double **out1,double **in1,int ysize,int xsize);

double Find_Variance(double *d,int NoCnt,double avg);
double Find_Median(double *d,int NoCnt);
void PlayFrame1_Float_HDC(HDC hdc, unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str);
//void ContrastFunction(CDC* pDC,unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str, int MinValue,int MaxValue, double factor1);
// BYTE* DataImg_Float_Contrast(BYTE *Data,unsigned short *pData,int maxvalue,int maxvalue_contrast,int minvalue_contrast,double factor1,int nCols,int nRows,int PosFrame,int Angle,CString str);
float ReContrastValue(float m_val,int lowest,int highest);
float ReContrastValue_24bit(float m_val,int lowest,int highest,float contrast_ratio);
//void PlayFrame1_Float_RGB(CDC* pDC,float **Red,float **Green, float **Blue,int nCols,int nRows,CRect rect,int Angle,CString str);
//BYTE* DataImg_Float_RGB(BYTE *Data,float **Red,float **Green, float **Blue,int nCols,int nRows,int Angle,CString str);
WCHAR *CString2Wchar(WCHAR *wcString,CString text_infor);
BOOL LoadBMPImage( LPCTSTR sBMPFile, CBitmap* bitmap, CPalette *pPal );
MH_RGB0 Float2RGB(double data1,CString Clrmode,double min1,double max1);
/*void PlayFrame1_Float_Clr(CDC* pDC, unsigned short *pData,int nCols,int nRows, int PosFrame,int nBytes,CRect rect,int Angle,CString str,CString Clr_Mode);*/
BYTE* DataImg_Float_Clr(BYTE *Data,unsigned short *pData,int maxvalue,int nCols,int nRows,int PosFrame,int Angle,CString str);
unsigned short* GaussFilt(unsigned short*dataout,unsigned short*datain,int row1,int col1,long length1,int nframe1,int m_sigma);
double **ImgEx(double **out1, double **in1, int ysize_out, int xsize_out, int ysize_in, int xsize_in);
double **ConvSmoo(double **out1, double **in1, int ysize, int xsize);