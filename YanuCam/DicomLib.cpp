// DicomLib.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "DicomLib.h"
#include "DicomDiction.h"

// CDicomLib

IMPLEMENT_DYNAMIC(CDicomLib, CCmdTarget)


CDicomLib::CDicomLib()
{
	nBitsAllocated=0;
	nSamplesPerPixel=0;
	nCols=0; nRows=0;
	nHighBit=0;
	nFrameSize=0;
	nNumFrames=0;
	nBytesP=0;
	TimeFrm=20; //20 seconds for 1 frame
}

CDicomLib::~CDicomLib()
{
	/*
	if (DicomRecord.GetSize())
	{
		for(int i=0 ;i<DicomRecord.GetSize();i++)
		{
			delete [] DicomRecord[i].EleDescript;
			delete [] DicomRecord[i].Value;
		}
		DicomRecord.RemoveAll();
	}

	if(m_pInfoRecord)
	{
		delete [] m_pInfoRecord;
	}

	*/

}


BEGIN_MESSAGE_MAP(CDicomLib, CCmdTarget)
END_MESSAGE_MAP()



// CDicomLib message handlers
BOOL CDicomLib::Save(LPCSTR fileName, float *pData,int Cols,int Rows,int nBytes)
{
	BOOL Sucess;
	Sucess=SaveDICOMFile(fileName,pData,Cols,Rows,nBytes);
	if (Sucess==NULL) return FALSE;

	return TRUE;
}
/*
All fields will be written following list:

{0x0002,0x0000,"0x0002 group :Meta Element Group Length","UL"},
{0x0002,0x0001,"File Meta Information Version","OB"},
{0x0002,0x0002,"Media Storage SOP Class UID","UI"},
{0x0002,0x0003,"Media Storage SOP Instance UID","UI"},
{0x0002,0x0010,"Transfer Syntax UID","UI"},
{0x0002,0x0012,"Implementation Class UID","UI"},
{0x0002,0x0013,"Implementation Version Name","SH"},


{0x0008,0x0012,"Instance Creation Date","DA"},
{0x0008,0x0016,"SOP Class UID ","UI"},
{0x0008,0x0018,"SOP Instance UID ","UI"},
{0x0008,0x0020,"Study Date ","DA"},
{0x0008,0x0070,"Manufacturer","LO"},



//0001: group about Patient Name, Patient ID, DOB...

{0x0010,0x0010,"Patient's Name","PN"},
{0x0010,0x0020,"Patient ID ","LO"},
{0x0010,0x0030,"Patient's Birth Date","DA"},




//0028 Information about Image
{0x0028,0x0002," Samples per Pixel ","US"},
{0x0028,0x0004," Photometric Interpretation ","CS"},
{0x0028,0x0008," Number of Frames ","IS"},
{0x0028,0x0010," Rows ","US"},
{0x0028,0x0011," Columns ","US"},
{0x0028,0x0030," Pixel Spacing ","DS"},
{0x0028,0x0100," Bits Allocated ","US"},
{0x0028,0x0101," Bits Stored ","US"},
{0x0028,0x0102," High Bit ","US"},
{0x0028,0x0103," Pixel Representation ","US"},

structure of information header ( 0x0028,0x0103," Pixel Representation ","US"},
28 00 03 01  size(2byte) Value  

*/
BOOL CDicomLib::SaveDICOMFile(LPCSTR fileName,float *pData,int Cols,int Rows,int nBytes)
{

	char *InForDic=new char[1000000];


	for (int i=0;i<1000000;i++)
	{
		InForDic[i]=NULL;
	}

	CString VL[100];

	int BitAlo=16;
	int BitStore=16;
	int HighBit=15;
	int PixelRe=1;
	nBytes=BitAlo/8;


	FILE *f;

	char* str1=new char[1000];
	f=fopen(_T("NoFrame.txt"),"r");	
	fgets(str1,1000,f);
	int nFrame=atoi(str1);
	fclose(f);
	delete []str1;

	char *intStr = new char[10];
	itoa(nFrame,intStr,10);
	CString nFrame_str=CString(intStr);
	delete []intStr;


	CString strmp;
	CString m_Infor1[7];
	CString m_Infor[7];

	f=fopen(_T("PatientInfor.txt"),"r");

	str1=new char[1000];
	int count=0;

	while(fgets(str1,1000,f))
	{
		if (count==1)
		{
			m_Infor1[count]=InsertCaret(str1);
		}
		else if (count==3||count==5)
		{
			m_Infor1[count]=Time_Modify(str1);
		}
		else
		{	
			CString tmp=str1;
			m_Infor1[count]=tmp.Left(tmp.GetLength()-1);

		}		
		count=count+1;

	}

	fclose(f);


	for(int i=0;i<7;i++)
	{
		m_Infor[i]=m_Infor1[i];

	}


	delete []str1;




	//insert header
	InForDic[128]=68;
	InForDic[129]=73;
	InForDic[130]=67;
	InForDic[131]=77;

	//insert field 1
	int Pos1=0;

	char gTag0,gTag1;
	char eTag0,eTag1;
	CString SOP_UID;
	SOP_UID="1.2.840.10008.5.1.4.1.1.20";//Nuclear Medicine Storage
	CString NucareID="20061906";
	Pos1=132;



	//	{0x0002,0x0000,"0x0002 group :Meta Element Group Length","UL"},
	//	{0x0002,0x0001,"File Meta Information Version","OB"},
	//	{0x0002,0x0002,"Media Storage SOP Class UID","UI"},
	//	{0x0002,0x0003,"Media Storage SOP Instance UID","UI"},
	//	{0x0002,0x0010,"Transfer Syntax UID","UI"},
	//	{0x0002,0x0012,"Implementation Class UID","UI"},
	//	{0x0002,0x0013,"Implementation Version Name","SH"},
	//	{0x0002,0x0016,"Source Application Entity Title","AE"},
	//	{0x0002,0x0100,"Private Information Creator UID","UI"},
	//	{0x0002,0x0102,"Private Information","OB"},  ////!!!


	CString currenttime=GetTimeSystem();
	CString datesys=GetDateSystem();

	VL[2]=SOP_UID;
	VL[3]=SOP_UID+"."+datesys+currenttime+".1";
	VL[5]=SOP_UID+"."+NucareID;

	VL[4]="1.2.840.10008.1.2.1";  //little endian	
	VL[6]="Nucare 1.0";
	VL[7]="Nucare";


	//	{0x0002,0x0000,"0x0002 group :Meta Element Group Length","UL"},

	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x00;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x4c;//L

	InForDic[Pos1+6]=0x04;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	int vtag0=0;
	int vtag1=0;


	int sizeMediaLength=14+2+(8+VL[2].GetLength())+(8+VL[3].GetLength())+(8+VL[4].GetLength())+(8+VL[5].GetLength())+(8+VL[6].GetLength())+(8+VL[7].GetLength());

	if (sizeMediaLength>256)
	{
		vtag1=double(sizeMediaLength)/double(256);
		vtag0=sizeMediaLength-vtag1*256;
	}
	if (sizeMediaLength<256)
	{
		vtag0=sizeMediaLength;
	}

	InForDic[Pos1+8]=vtag0; //length
	InForDic[Pos1+9]=vtag1;
	InForDic[Pos1+10]=0x00;
	InForDic[Pos1+11]=0x00;



	//	{0x0002,0x0001,"File Meta Information Version","OB"},
	Pos1=Pos1+12;
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x01;


	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x4f;//O
	InForDic[Pos1+5]=0x42;//B

	InForDic[Pos1+6]=0x00;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=0x02;
	InForDic[Pos1+9]=0x00;
	InForDic[Pos1+10]=0x00;
	InForDic[Pos1+11]=0x00;
	InForDic[Pos1+12]=0x00;
	InForDic[Pos1+13]=0x01;


	//{0x0002,0x0002,"Media Storage SOP Class UID","UI"},



	Pos1=Pos1+14;
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x02;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=VL[2].GetLength()+1;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<	VL[2].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[2],i);
	}
	InForDic[Pos1+8+VL[2].GetLength()]=0;


	//	{0x0002,0x0003,"Media Storage SOP Instance UID","UI"},


	Pos1=Pos1+8+VL[2].GetLength()+1;
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x03;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;



	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=VL[3].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[3].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[3],i);
	}



	//	{0x0002,0x0010,"Transfer Syntax UID","UI"},
	Pos1=Pos1+8+VL[3].GetLength();
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x10;


	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I


	InForDic[Pos1+6]=VL[4].GetLength()+1;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;


	for (int i=0;i<VL[4].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[4],i);
	}
	InForDic[Pos1+8+VL[4].GetLength()]=0;



	//{0x0002,0x0012,"Implementation Class UID","UI"},
	VL[5]=SOP_UID+"."+NucareID;

	Pos1=Pos1+8+VL[4].GetLength()+1;
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x12;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=VL[5].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;


	for (int i=0;i<VL[5].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[5],i);
	}



	//	{0x0002,0x0013,"Implementation Version Name","SH"},

	Pos1=Pos1+8+VL[5].GetLength();
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x13;


	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x53;//S
	InForDic[Pos1+5]=0x48;//H

	InForDic[Pos1+6]=VL[6].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[6].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[6],i);
	}

	//{0x0002,0x0016,"Source Application Entity Title","AE"},

	Pos1=Pos1+8+VL[6].GetLength();
	gTag0=0x00;		gTag1=0x02;		eTag0=0x00;		eTag1=0x16;


	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x41;//A
	InForDic[Pos1+5]=0x45;//E

	InForDic[Pos1+6]=VL[7].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;


	for (int i=0;i<VL[7].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[7],i);
	}	


	//insert

	//{0x0008,0x0005,"Specific Character Set","CS"},
	//{0x0008,0x0012,"Instance Creation Date","DA"},
	//{0x0008,0x0016,"SOP Class UID ","UI"},
	//{0x0008,0x0018,"SOP Instance UID ","UI"},
	//{0x0008,0x0020,"Study Date ","DA"},
	//{0x0008,0x0022,"Acquisition Date ","DA"},
	//{0x0008,0x0030,"Study Time ","TM"},	
	//{0x0008,0x0032,"Acquisition Time ","TM"},
	//{0x0008,0x0060,"Modality","CS"},
	//
	//{0x0008,0x0070,"Manufacturer","LO"},
	//{0x0008,0x0080,"Institution Name","LO"},
	//{0x0008,0x0081,"Institution Address","ST"},
	//{0x0008,0x1030,"Study Description","LO"},
	//{0x0008,0x0016,"SOP Class UID ","UI"},

	//{0x0008,0x0012,"Instance Creation Date","DA"},




	//{0x0008,0x0016,"SOP Class UID ","UI"},	
	VL[8]=SOP_UID;
	Pos1=Pos1+8+VL[7].GetLength();

	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x16;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=VL[8].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[8].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[8],i);
	}


	//{0x0008,0x0018,"SOP Instance UID ","UI"},
	VL[9]=VL[3];
	Pos1=Pos1+8+VL[8].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x18;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=VL[9].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[9].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[9],i);
	}


	//{0x0008,0x0020,"Study Date ","DA"},
	VL[10]=datesys;
	Pos1=Pos1+8+VL[9].GetLength();

	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x20;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x44;//U
	InForDic[Pos1+5]=0x41;//I

	InForDic[Pos1+6]=VL[10].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[10].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[10],i);
	}



	//{0x0008,0x0022,"Acquisition Date ","DA"},
	VL[11]=datesys;

	Pos1=Pos1+8+VL[10].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x22;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x44;//U
	InForDic[Pos1+5]=0x41;//I

	InForDic[Pos1+6]=VL[11].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[11].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[11],i);
	}


	//{0x0008,0x0030,"Study Time ","TM"},

	VL[12]=currenttime;

	Pos1=Pos1+8+VL[11].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x30;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x54;//T
	InForDic[Pos1+5]=0x4D;//M

	InForDic[Pos1+6]=VL[12].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[12].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[12],i);
	}

	//{0x0008,0x0032,"Acquisition Time ","TM"},
	VL[13]=currenttime;

	Pos1=Pos1+8+VL[12].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x32;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x54;//T
	InForDic[Pos1+5]=0x4D;//M

	InForDic[Pos1+6]=VL[13].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[13].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[13],i);
	}


	//0x0008,0x0060
	//Modality "NM":Nuclear Medicine
	VL[14]="NM";

	Pos1=Pos1+8+VL[13].GetLength();

	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x60;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x43;//C
	InForDic[Pos1+5]=0x53;//S	

	InForDic[Pos1+6]=VL[14].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[14].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[14],i);
	}


	//{0x0008,0x0070,"Manufacturer","LO"},

	VL[15]="Nucare Medical Systems,Inc";

	Pos1=Pos1+8+VL[14].GetLength();

	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x70;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x4C;//L
	InForDic[Pos1+5]=0x4F;//O

	InForDic[Pos1+6]=VL[15].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[15].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[15],i);
	}



	//{0x0008,0x0080,"Institution Name","LO"},
	VL[16]="CHONBUK NATIONAL UNIV. HOSPITAL";

	Pos1=Pos1+8+VL[15].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x80;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x4C;//L
	InForDic[Pos1+5]=0x4F;//O

	InForDic[Pos1+6]=VL[16].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[16].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[16],i);
	}


	//{0x0008,0x0081,"Institution Address","ST"},

	VL[17]="Department of Nuclear Medicine";

	Pos1=Pos1+8+VL[16].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x00;		eTag1=0x81;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x53;//S
	InForDic[Pos1+5]=0x54;//T

	InForDic[Pos1+6]=VL[17].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[17].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[17],i);
	}

	//{0x0008,0x1030,"Study Description","LO"},

	if (StrCmp(m_Infor[2],"Thyroid Study")==0)
	{
		VL[18]="ThyroidStudy";
	}

	else if (StrCmp(m_Infor[2],"Breast Study")==0)
	{
		VL[18]="BreastStudy";
	}
	else if (StrCmp(m_Infor[2],"Joint Study")==0)
	{
		VL[18]="JointStudy";
	}
	//VL[18]="ThyroidStudy";

	Pos1=Pos1+8+VL[17].GetLength();
	gTag0=0x00;		gTag1=0x08;		eTag0=0x10;		eTag1=0x30;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x4C;//L
	InForDic[Pos1+5]=0x4F;//O

	InForDic[Pos1+6]=VL[18].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[18].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[18],i);
	}


	//

	//0001: group about Patient Name, Patient ID, DOB...
	//{0x0010,0x0010,"Patient's Name","PN"},
	//{0x0010,0x0020,"Patient ID ","LO"},
	//{0x0010,0x0030,"Patient's Birth Date","DA"},

	//{0x0020,0x000D,"Study Instance UID ","UI"},



	//{0x0010,0x0010,"Patient's Name","PN"},

	VL[19]=m_Infor[1];
	//VL[19]="Hung_2";
	Pos1=Pos1+8+VL[18].GetLength();

	InForDic[Pos1]=0x10;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x010;
	InForDic[Pos1+3]=0x00;

	InForDic[Pos1+4]=0x50;//U
	InForDic[Pos1+5]=0x4e;//I

	InForDic[Pos1+6]=VL[19].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[19].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[19],i);
	}

	//{0x0010,0x0020,"Patient ID ","LO"},
	VL[20]=m_Infor[0];
	//VL[20]="123444_1";
	Pos1=Pos1+8+VL[19].GetLength();

	InForDic[Pos1]=0x10;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x20;
	InForDic[Pos1+3]=0x00;

	InForDic[Pos1+4]=0x4c;//C
	InForDic[Pos1+5]=0x4f;//S

	InForDic[Pos1+6]=VL[20].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[20].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[20],i);
	}

	//{0x0010,0x0030,"Patient's Birth Date","DA"},

	VL[21]=m_Infor[5];
	//VL[21]= datesys;

	Pos1=Pos1+8+VL[20].GetLength();

	InForDic[Pos1]=0x10;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x30;
	InForDic[Pos1+3]=0x00;

	InForDic[Pos1+4]=0x44;//C
	InForDic[Pos1+5]=0x41;//S

	InForDic[Pos1+6]=VL[21].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[21].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[21],i);
	}




	//{0x0018,0x1063,"Frame Time","DS"},
	//{0x0018,0x1164,"Imager Pixel Spacing","DS"},

	f=fopen(_T("TimeFrame.txt"),"r");
	str1=new char[1000];
	fgets(str1,1000,f);
	int TimeFrame=atoi(str1);
	fclose(f);
	delete []str1;

	intStr = new char[10];
	itoa(TimeFrame,intStr,10);
	VL[22]=CString(intStr);
	delete []intStr;


	//VL[22]="2000";
	Pos1=Pos1+8+VL[21].GetLength();

	InForDic[Pos1]=0x18;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x63;
	InForDic[Pos1+3]=0x10;

	InForDic[Pos1+4]=0x44;//D
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=VL[22].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[22].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[22],i);
	}

	//{0x0018,0x1164,"Imager Pixel Spacing","DS"},	
	Pos1=Pos1+8+VL[22].GetLength();
	gTag0=0x00;		gTag1=0x18;		eTag0=0x11;		eTag1=0x64;

	CString str2="1.0";

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x44;//D
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=7;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<3;i++)
	{
		InForDic[Pos1+8+i]=String2Hex(str2,i);
	}


	InForDic[Pos1+11]=92;

	for (int i=0;i<3;i++)
	{
		InForDic[Pos1+12+i]=String2Hex(str2,i);
	}



	//{0x0020,0x000D,"Study Instance UID ","UI"},
	//{0x0020,0x000E,"Series Instance UID ","UI"},

	CString Stuyd_UID=SOP_UID+"."+NucareID+"."+VL[20]+"."+datesys+currenttime;

	Pos1=Pos1+15;
	//Pos1=Pos1+8+VL[22].GetLength();
	gTag0=0x00;		gTag1=0x20;		eTag0=0x00;		eTag1=0x0d;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=Stuyd_UID.GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<Stuyd_UID.GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(Stuyd_UID,i);
	}

	//{0x0020,0x000E,"Series Instance UID ","UI"},
	CString Series_UID=Stuyd_UID+"."+"1";

	Pos1=Pos1+8+Stuyd_UID.GetLength();
	gTag0=0x00;		gTag1=0x20;		eTag0=0x00;		eTag1=0x0e;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x49;//I

	InForDic[Pos1+6]=Series_UID.GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<Series_UID.GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(Series_UID,i);
	}


	//{0x0028,0x0002," Samples per Pixel ","US"},
	//{0x0028,0x0004," Photometric Interpretation ","CS"},
	//{0x0028,0x0010," Rows ","US"},
	//{0x0028,0x0011," Columns ","US"},
	//{0x0028,0x0100," Bits Allocated ","US"},
	//{0x0028,0x0101," Bits Stored ","US"},
	//{0x0028,0x0102," High Bit ","US"},
	//{0x0028,0x0103," Pixel Representation ","US"},
	//{0x0028,0x1101," Red Palette Color Lookup Table Descriptor ","US"},
	//{0x0028,0x1102," Green Palette Color Lookup Table Descriptor ","US"},
	//{0x0028,0x1103," Blue Palette Color Lookup Table Descriptor ","US"},


	//{0x0028,0x0002," Samples per Pixel ","US"},
	Pos1=Pos1+8+Series_UID.GetLength();

	gTag0=0x00;		gTag1=0x28;		eTag0=0x00;		eTag1=0x02;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;


	InForDic[Pos1+8]=1;
	InForDic[Pos1+9]=0;



	//{0x0028,0x0004," Photometric Interpretation ","CS"},
	Pos1=Pos1+8+2;
	VL[23]="MONOCHROME2";

	//VL[23]="PALETTE COLOR";

	gTag0=0x00;		gTag1=0x28;		eTag0=0x00;		eTag1=0x04;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x43;//C
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=VL[23].GetLength()+1;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;


	for (int i=0;i<VL[23].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[23],i);
	}
	InForDic[Pos1+8+VL[23].GetLength()]=0;


	//{0x0028,0x0008," Number of Frames ","IS"},

	VL[24]=nFrame_str;	

	Pos1=Pos1+8+VL[23].GetLength()+1;

	InForDic[Pos1]=0x28;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x08;
	InForDic[Pos1+3]=0x00;

	InForDic[Pos1+4]=0x49;//I
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=VL[24].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[24].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[24],i);
	}	



	//{0x0028,0x0010," Rows ","US"},
	Pos1=Pos1+8+VL[24].GetLength();
	gTag0=0x00;		gTag1=0x28;		eTag0=0x00;		eTag1=0x10;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=160;
	InForDic[Pos1+9]=0;

	//{0x0028,0x0011," Columns ","US"},

	Pos1=Pos1+8+2;
	gTag0=0x00;		gTag1=0x28;		eTag0=0x00;		eTag1=0x11;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=4;
	InForDic[Pos1+9]=1;



	//{0x0028,0x0030," Pixel Spacing ","DS"},	

	CString str111="1.0";

	Pos1=Pos1+8+2;
	gTag0=0x00;		gTag1=0x28;		eTag0=0x00;		eTag1=0x30;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x44;//D
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=7;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<3;i++)
	{
		InForDic[Pos1+8+i]=String2Hex(str111,i);
	}


	InForDic[Pos1+11]=92;

	for (int i=0;i<3;i++)
	{
		InForDic[Pos1+12+i]=String2Hex(str111,i);
	}



	//{0x0028,0x0100," Bits Allocated ","US"},
	//Pos1=Pos1+8+VL[25].GetLength();
	Pos1=Pos1+15;
	//Pos1=Pos1+8+2;
	gTag0=0x00;		gTag1=0x28;		eTag0=0x01;		eTag1=0x00;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=BitAlo;	
	InForDic[Pos1+9]=0x00;


	//	{0x0028,0x0101," Bits Stored ","US"},
	//{0x0028,0x0101," Bits Stored ","US"},
	Pos1=Pos1+10;
	gTag0=0x00;		gTag1=0x28;		eTag0=0x01;		eTag1=0x01;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;


	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=BitStore;
	//InForDic[Pos1+8]=0x20;
	InForDic[Pos1+9]=0x00;


	//	{0x0028,0x0102," High Bit ","US"},
	Pos1=Pos1+8+2;
	gTag0=0x00;		gTag1=0x28;		eTag0=0x01;		eTag1=0x02;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=HighBit;
	//InForDic[Pos1+8]=0x1f;
	InForDic[Pos1+9]=0x00;

	//{0x0028,0x0103," Pixel Representation ","US"},
	Pos1=Pos1+8+2;

	gTag0=0x00;		gTag1=0x28;		eTag0=0x01;		eTag1=0x03;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x55;//U
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=2;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	InForDic[Pos1+8]=PixelRe;	
	InForDic[Pos1+9]=0x00;


	//(7FE0,0010) Pixel Data OW or OB 1

	Pos1=Pos1+10;
	gTag0=0x7F;		gTag1=0xE0;		eTag0=0x00;		eTag1=0x10;

	InForDic[Pos1]=	gTag1;
	InForDic[Pos1+1]= gTag0;
	InForDic[Pos1+2]= eTag1;
	InForDic[Pos1+3]= eTag0;

	InForDic[Pos1+4]=0x4f;//O
	InForDic[Pos1+5]=0x57;//w

	InForDic[Pos1+6]=0x04;//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	//size data

	//nBytes=1;
	unsigned long nLength1=260*160*nFrame*nBytes;//=255*148*2*12=905760=DD 22 0
	unsigned long nLength_haft=260*160*nFrame;//=255*148*2*12=905760=DD 22 0
	char dest[4];

	int2hex1(dest,nLength1);
	
	
	InForDic[Pos1+8]=dest[0];
	InForDic[Pos1+9]=dest[1];
	InForDic[Pos1+10]=dest[2];
	InForDic[Pos1+11]=dest[3];

	Pos1=Pos1+12;


	if (nFrame>0)
	{
		//process data
		char *pData3=new char[nLength1];

		for (int i=0;i<nLength_haft;i++)
		{
			int m1=pData[i];

			if (m1>=65535)
			{
				m1=65535;
			}
			unsigned char c1=m1& 0xff;
			unsigned char c2=(m1 >> 8) & 0xff;

			pData3[i*2]=(char)c1;
			pData3[i*2+1]=(char)c2;	
		}



		CFile SaveFile(fileName, CFile::modeCreate | CFile::modeWrite);

		//SaveFile.Write(Infor1,1144);
		SaveFile.Write(InForDic,Pos1);
		SaveFile.SeekToEnd();
		SaveFile.Write(pData3,nLength1);
		SaveFile.Close();


		
		delete [] pData3;
	}
	
delete [] InForDic;


	return TRUE;

}
void CDicomLib::int2hex1(char dest[4], unsigned long val)
{
	for (int i=0;i<4;i++)
	{
		dest[i]=0;

	}

	int beginByte=0;
	int Byte=0;
	int endByte;
	int endByte0;

	beginByte=val&0XFF;
	Byte=(val>>8)&0XFF;
	endByte=val>>16;
	endByte0=val>>24;

	dest[0]= (char)beginByte;
	dest[1]= (char)Byte;
	dest[2]=(char)endByte;
	dest[3]=(char)endByte0;
}
CString CDicomLib::GetTimeSystem()
{
	CTime t=CTime::GetCurrentTime();
	CString m_strtime=t.Format(_T("%H:%M:%S"));

	CString hh=m_strtime.Left(2);
	CString tmp=m_strtime.Right(m_strtime.GetLength()-3);
	CString minmin=tmp.Left(2);
	CString secs1=tmp.Right(2);

	CString time1=hh+minmin+secs1;

	return time1;

}
CString CDicomLib::GetDateSystem()
{

	COleDateTime m_date=COleDateTime::GetCurrentTime();
	CString m_strdate=m_date.Format(LOCALE_NOUSEROVERRIDE|VAR_DATEVALUEONLY,LOCALE_NEUTRAL);


	m_strdate=m_date.Format(_T("%Y/%m/%d"));

	CString date1=Time_Modify_str(m_strdate);

	return date1;

}
void CDicomLib::AddEleRecord(short gTag, short eTag, char *Value, const char *Desc)
{
	EleRecord DiRecord;
	DiRecord.GroupTag = gTag;
	DiRecord.EleTag = eTag;

	int ValueLen = strlen(Value);
	DiRecord.Value = new char[ValueLen+1];
	strcpy(DiRecord.Value,Value);

	int DescLen = strlen(Desc);
	DiRecord.EleDescript = new char[DescLen+1];
	strcpy(DiRecord.EleDescript,Desc);

	DicomRecord.Add(DiRecord);
}
BOOL CDicomLib::SaveEleTag(FILE * fp, short gTag, short eTag)
{
	return TRUE;
}

char* CDicomLib::String2char(CString str)
{
	int m_size=str.GetLength();
	char *temp=new char;

	temp=str.GetBuffer();


	vector<char> temp1;

	for(int i=0;i<m_size;i++)
	{
		temp1.push_back(temp[i]);
	}

	for (int i=0;i<m_size;i++)
	{
		temp[i]=temp1[i];
	}

	return temp;
	delete []temp;
	
}

int CDicomLib::String2Hex(CString str,int Pos)
{
	int m_hex;

	int m_size=str.GetLength();
	char *temp=new char;

	temp=str.GetBuffer();


	vector<char> temp1;

	for(int i=0;i<m_size;i++)
	{
		temp1.push_back(temp[i]);
	}

	CString m_strtemp;

	m_strtemp=CString(temp1[Pos]);

	//m_hex=strtol(m_strtemp, NULL, 16);
	m_hex=char(temp1[Pos]);

	return m_hex;


}
void CDicomLib::int2hex(char dest[3], unsigned long val)
{

	int beginByte=0;
	int Byte=0;
	int endByte;

	beginByte=val&0XFF;
	Byte=(val>>8)&0XFF;
	endByte=val>>16;


	dest[0]= (char)beginByte;
	dest[1]= (char)Byte;
	dest[2]=(char)endByte;
}


//Read DICOM file
char* CDicomLib::Load(LPCSTR filename,int Cols,int Rows, int nFrame,int nBytes)
{

	long nLength1=Cols*Rows*nBytes*nFrame;
	long nFrameSize1=Cols*Rows*nBytes;
	char *pData=NULL;

	//read file
	FILE *fp;
	short int gTag, eTag;
	
	fp = fopen(filename, "rb");
	if (!fp)
	{
		AfxMessageBox("Failed to open file for read.");
		return 0;
	}

	if (!fseek(fp,128,SEEK_SET)) 
	{
		char DICOM[5];
		fread(DICOM,1,4,fp);
		DICOM[4] = '\0';
		if (strcmp(DICOM,"DICM"))  
			fseek(fp,0,SEEK_SET); 
	}


	long sizeimg;
	fseek(fp,0,SEEK_END);
	sizeimg=ftell(fp);

	char *pData1=new char[sizeimg];
	fseek(fp,-sizeimg,SEEK_CUR); //return back 

	fread(pData1, 1, sizeimg, fp);	

	fclose(fp);


	
	
	//TimeFrm {0x0018,0x1063,"Frame Time","DS"},
	
	//read data
	for (int i=0;i<sizeimg;i++)
	{
// 		if ( pData1[i]==99&&pData1[i+1]==16&&pData1[i+2]==24&&pData1[i+3]==0)
// 		{
// 			TimeFrm=pData1[]
// 		}

		if ( pData1[i]==-32&&pData1[i+1]==127&&pData1[i+2]==16&&pData1[i+3]==0)
		{
			pData = new char[nLength1 + 16];
			int Pos=i+12;
			for (int j=0;j<nLength1;j++ )
			{
				pData[j]=pData1[Pos+j];

			}

		
		}
	}

	
// 
// 	short *data2;
// 	data2 = (short *)pData;
// 
// 
// 	char *data1;
// 	data1=(char *)data2;
// 
// 
// 	short *data3;
// 	data3 = (short *)data1;
// 
// 	char data4[947544];
// 	for (int i=0;i<947544;i++)
// 	{
// 		data4[i]=pData1[i];
// 	}
// 
// 
// 	FILE *f;
// 
// 	f=fopen(_T("dicomdata1.txt"),"w");
// 
// 	for (int i=0;i<473200;i++)
// 	{
// 		
// 	fprintf(f,"%d\n",data3[i]);	
// 		
// 	}	
// 
// 	fclose(f);


	//short data3[473200];

// 
// 	for (int i=0;i<473200;i++)
// 	{
// 		data3[i]=data2[i];
// 	}




	

//we dont need convert since in JanuCam, We defaul use gray scale

	//check 8 bit, if bit allocate >8, need to convert 8 bits


	for (int i=0;i<sizeimg;i++)
	{
		if (pData1[i]==40&&pData1[i+1]==0&&pData1[i+2]==0&&pData1[i+3]==1)
		{
			int bitalco=pData1[i+8];

			if (bitalco>8)
			{
				char *pNewData;
				int bIsSigned=1;
				int nHighBit=15;
				int fRescaleSlope=1;
				int fRescaleIntercept=0;
				int fWindowCenter=0;
				int fWindowWidth=0;

				pNewData = convertTo8Bit(pData, nLength1/2, bIsSigned, nHighBit,fRescaleSlope, fRescaleIntercept, fWindowCenter, fWindowWidth);

				// Use the new 8-bit data.
				if (pNewData)
				{
					delete [] pData;
					pData = pNewData;
					nBytesP = 1;
					nFrameSize=nFrameSize1/2;

					nLength= nLength1/2;
				}

				else 
				{
					nBytesP = nBytes;
					nFrameSize = nFrameSize1;

					nLength= nLength1;
				}


			}
		}

	}

	delete pData1;
	pData1=NULL;
	
	return pData;
}

char* CDicomLib::LoadWOConvert(char *pData, LPCSTR filename,int Cols,int Rows, int nFrame,int nBytes)
{

	long nLength1=Cols*Rows*nBytes*nFrame;
	long nFrameSize1=Cols*Rows*nBytes;
	//char *pData=NULL;

	//read file
	FILE *fp;
	
	fp = fopen(filename, "rb");
	if (!fp)
	{
		AfxMessageBox("Failed to open file for read.");
		return 0;
	}

	if (!fseek(fp,128,SEEK_SET)) 
	{
		char DICOM[5];
		fread(DICOM,1,4,fp);
		DICOM[4] = '\0';
		if (strcmp(DICOM,"DICM"))  
			fseek(fp,0,SEEK_SET); 
	}


	long sizeimg;
	fseek(fp,0,SEEK_END);
	sizeimg=ftell(fp);

	char *pData1=new char[sizeimg];
	fseek(fp,-sizeimg,SEEK_CUR); //return back 

	fread(pData1, 1, sizeimg, fp);	

	fclose(fp);


	//calcuat


	//TimeFrm {0x0018,0x1063,"Frame Time","DS"},

	//read data
// 	FILE *f;
// 	f=fopen("datachck.txt","w");
	for (int i=0;i<sizeimg;i++)
	{
	
		if ( pData1[i]==-32&&pData1[i+1]==127&&pData1[i+2]==16&&pData1[i+3]==0)
		{
			//pData = new char[nLength1];
			int Pos=i+12;
			for (int j=0;j<nLength1;j++ )
			{
				pData[j]=pData1[Pos+j];
				int m1=pData[j];
			//	fprintf(f,"%d\n",m1);
			}
		}
	}

//	fclose(f);
	delete [] pData1;
	pData1=NULL;


	return pData;

}
int CDicomLib::CalNumFrame(LPCSTR filename)
{
	int nFame1;
	//read file
	FILE *fp;

	fp = fopen(filename, "rb");
	if (!fp)
	{
		AfxMessageBox("Failed to open file for read.");
		return 0;
	}

	if (!fseek(fp,128,SEEK_SET)) 
	{
		char DICOM[5];
		fread(DICOM,1,4,fp);
		DICOM[4] = '\0';
		if (strcmp(DICOM,"DICM"))  
			fseek(fp,0,SEEK_SET); 
	}


	long sizeimg;
	fseek(fp,0,SEEK_END);
	sizeimg=ftell(fp);

	char *pData1=new char[sizeimg];
	fseek(fp,-sizeimg,SEEK_CUR); //return back 

	fread(pData1, 1, sizeimg, fp);	

	fclose(fp);

/*

	InForDic[Pos1]=0x28;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x08;
	InForDic[Pos1+3]=0x00;

	InForDic[Pos1+4]=0x49;//I
	InForDic[Pos1+5]=0x53;//S


	InForDic[Pos1+6]=VL[17].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	

	for (int i=0;i<VL[17].GetLength();i++)
	{
		InForDic[Pos1+8+i]=String2Hex(VL[17],i);
	}	

	*/

	BOOL Frist1=TRUE;

	for (int i=0;i<sizeimg;i++)
	{
 		if ( pData1[i]==0x28&&pData1[i+1]==0x00&&pData1[i+2]==0x08&&pData1[i+3]==0x00)
 		{
			int length1=pData1[i+6];
			//char* str1=new char[length1];
			CString str=NULL;
			char tmp;
	
			for(int j=0;j<length1;j++)
			{
				tmp=pData1[i+8+j];
				str=str+tmp;
				
			}

			if(Frist1==TRUE)
			{	
				nFame1=atoi(str);
				Frist1=FALSE;

			}
			
 			
 		}

	}

	delete pData1;
	pData1=NULL;
	return nFame1;


}
int CDicomLib::CalTimeFrame(LPCSTR filename)
{
	int nFame1;
	//read file
	FILE *fp;

	fp = fopen(filename, "rb");
	if (!fp)
	{
		AfxMessageBox("Failed to open file for read.");
		return 0;
	}

	if (!fseek(fp,128,SEEK_SET)) 
	{
		char DICOM[5];
		fread(DICOM,1,4,fp);
		DICOM[4] = '\0';
		if (strcmp(DICOM,"DICM"))  
			fseek(fp,0,SEEK_SET); 
	}


	long sizeimg;
	fseek(fp,0,SEEK_END);
	sizeimg=ftell(fp);

	char *pData1=new char[sizeimg];
	fseek(fp,-sizeimg,SEEK_CUR); //return back 

	fread(pData1, 1, sizeimg, fp);	

	fclose(fp);

/*


	Pos1=Pos1+8+VL[14].GetLength();

	InForDic[Pos1]=0x18;
	InForDic[Pos1+1]=0x00;
	InForDic[Pos1+2]=0x63;
	InForDic[Pos1+3]=0x10;

	InForDic[Pos1+4]=0x44;//D
	InForDic[Pos1+5]=0x53;//S

	InForDic[Pos1+6]=VL[27].GetLength();//Length: total size of Meta Field
	InForDic[Pos1+7]=0x00;

	for (int i=0;i<VL[27].GetLength();i++)
	{
	InForDic[Pos1+8+i]=String2Hex(VL[27],i);
	}
	*/


	BOOL Frist1=TRUE;

	for (int i=0;i<sizeimg;i++)
	{
 		if ( pData1[i]==0x18&&pData1[i+1]==0x00&&pData1[i+2]==0x63&&pData1[i+3]==0x10)
 		{
			int length1=pData1[i+6];
			//char* str1=new char[length1];
			CString str=NULL;
			char tmp;
	
			for(int j=0;j<length1;j++)
			{
				tmp=pData1[i+8+j];
				str=str+tmp;
			}

			if(Frist1==TRUE)
			{	
				nFame1=atoi(str);
				Frist1=FALSE;

			}
 			
 		}

	}

	delete pData1;
	pData1=NULL;
	return nFame1;


}


char * CDicomLib::convertTo8Bit(char *pData, long nNumPixels, BOOL bIsSigned, short nHighBit, float fRescaleSlope, float fRescaleIntercept, float fWindowCenter, float fWindowWidth)
{
	unsigned char *pNewData = 0;
	long int nCount;
	short *pp;

	// 1. Clip the high bits.
	if (nHighBit < 15)
	{
		short nMask;
		short nSignBit;

		pp = (short *)pData;
		nCount = nNumPixels;

		if(bIsSigned == 0 ) // Unsigned integer
		{ 
			nMask = 0xffff << (nHighBit + 1);

			while( nCount-- > 0 )
				*(pp ++) &= ~nMask;
		}
		else
		{		
			// 1's complement representation

			nSignBit = 1 << nHighBit;
			nMask = 0xffff << (nHighBit + 1);
			while( nCount -- > 0 )
			{
				if ((*pp & nSignBit) != 0)
					*(pp ++) |= nMask;
				else
					*(pp ++) &= ~nMask;
			}
		}
	}

	// 2. Rescale if needed (especially for CT)
	if ((fRescaleSlope != 1.0f) || (fRescaleIntercept != 0.0f))
	{
		float fValue;

		pp = (short *)pData;
		nCount = nNumPixels;

		while( nCount-- > 0 ) 
		{
			fValue = (*pp) * fRescaleSlope + fRescaleIntercept;
			*pp ++ = (short)fValue;
		}

	}

	// 3. Window-level or rescale to 8-bit
	if ((fWindowCenter != 0) || (fWindowWidth != 0)) 
	{
		float fSlope;
		float fShift;
		float fValue;
		unsigned char *np = new unsigned char[nNumPixels+4];

		pNewData = np;

		// Since we have window level info, we will only map what are
		// within the Window.

		fShift = fWindowCenter - fWindowWidth / 2.0f;
		fSlope = 255.0f / fWindowWidth;

		nCount = nNumPixels;
		pp = (short *)pData;

		while (nCount-- > 0) 
		{
			fValue = ((*pp ++) - fShift) * fSlope;
			if (fValue < 0)
				fValue = 0;
			else if (fValue > 255)
				fValue = 255;

			*np ++ = (unsigned char) fValue;
		}

	}
	else
	{
		// We will map the whole dynamic range.
		float fSlope;
		float fValue;
		int nMin, nMax;
		unsigned char *np = new unsigned char[nNumPixels+4];

		pNewData = np;

		// First compute the min and max.
		nCount = nNumPixels;
		pp = (short *)pData;
		nMin = nMax = *pp;
		while (nCount-- > 0)
		{
			if (*pp < nMin)
				nMin = *pp;

			if (*pp > nMax)
				nMax = *pp;

			pp ++;
		}

		// Calculate the scaling factor.
		if (nMax != nMin)
			fSlope = 255.0f / (nMax - nMin);
		else
			fSlope = 1.0f;

		nCount = nNumPixels;
		pp = (short *)pData;
		while (nCount-- > 0) 
		{
			fValue = ((*pp ++) - nMin) * fSlope;
			if (fValue < 0)
				fValue = 0;
			else if (fValue > 255)
				fValue = 255;

			*np ++ = (unsigned char) fValue;
		}
	}

	

	
	return (char *)pNewData;

}
CString CDicomLib::InsertCaret(char *str)
{
	CString str1;
	str1=str;
	int mLength=str1.GetLength()-1;
	

	
	
	for (int i=0;i<mLength;i++)
	{
		if (str[i]==' '||str[i]=='  '||str[i]=='   '||str[i]=='   ')//space between name: maybe 1 or 2 or 3 or 4 space
		{
			str[i]='^';

		}
	}

	str1=str;
	CString str2;
	str2=str1.Left(mLength);

	return str2;

}

//format :YYYYMMDD
CString CDicomLib::Time_Modify(char *str)
{
	CString str1;
	str1=str;
	int mLength=str1.GetLength()-1;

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
	return str1;

}