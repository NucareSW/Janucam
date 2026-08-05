
#pragma once
enum DATA_ENDIAN
{
	LITTLE_ENDIAN,
	BIG_ENDIAN
};

typedef struct TagEleRecord {
	unsigned short GroupTag;
	unsigned short EleTag;
	char * EleDescript; 
	char * Value;
}EleRecord;

// CDicomLib command target

class CDicomLib : public CCmdTarget
{
	DECLARE_DYNAMIC(CDicomLib)

public:
	CDicomLib();
	virtual ~CDicomLib();

protected:
	DECLARE_MESSAGE_MAP()

public:
	BOOL Save(LPCSTR fileName, float *pData,int Cols,int Rows,int nBytes);
	char* Load(LPCSTR filename,int Cols,int Rows,int nFrame,int nBytes);
	char* LoadWOConvert(char *pData,LPCSTR filename,int Cols,int Rows, int nFrame,int nBytes);
	
	BOOL SaveDICOMFile(LPCSTR fileName, float *pData,int Cols,int Rows,int nBytes);
	CArray<EleRecord,EleRecord&> DicomRecord;
	BOOL SaveEleTag(FILE * fp, short gTag, short eTag);
	void AddEleRecord(short gTag, short eTag, char *Value, const char *Desc);

	char* String2char(CString str);
	long int  InfoRecordLen; 
	char * m_pInfoRecord;

	int String2Hex(CString str,int Pos);
	void int2hex(char dest[3], unsigned long val);
	static char * convertTo8Bit(char *pData, long int nNumPixels, BOOL bIsSigned, short nHighBit,float fRescaleSlope, float fRescaleIntercept, float fWindowCenter, float fWindowWidth);


	short int nBitsAllocated, nSamplesPerPixel ;
	short int nCols , nRows ;
	short int nHighBit;
	int nFrameSize, nNumFrames;
	int nBytesP;
	long nLength;
	int TimeFrm;

	CString InsertCaret(char *str);
	CString Time_Modify(char *str);

	int CalNumFrame(LPCSTR filename);
	int CalTimeFrame(LPCSTR filename);

	CString GetTimeSystem();
	CString GetDateSystem();
	void int2hex1(char dest[4], unsigned long val);
	
};


