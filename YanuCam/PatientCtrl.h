#pragma once


// PatientCtrl

class CPatientCtrl : public CWnd
{
	DECLARE_DYNAMIC(CPatientCtrl)

public:
	CPatientCtrl();
	virtual ~CPatientCtrl();

protected:
	DECLARE_MESSAGE_MAP()


public:
	
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);

	CRect m_MainRect;
	CRect tempRect;

	void OnMove(int x, int y);

	LPSTREAM m_img_top_line;
	LPSTREAM m_img_bg_top;

	CTreeCtrl m_tree;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);


	SH_Btn m_btn_Refresh;
	SH_Btn m_btn_Add;
	SH_Btn m_btn_Delete;
	SH_Btn m_btn_Edit;
	CImageList m_ImageList;
	CBitmap m_Bitmap1,m_Bitmap2,m_Bitmap3,m_Bitmap4,m_Bitmap5;


	void RedrawDB();
	void RedrawSchedule(CString date1);
	CString *ReturnIDPatient();
	CString *ReturnNamePatient(CString *id);
	CString **ReturnWFL(CString *id);
	CString ***ReturnTimeDate(CString *id,CString **wfl);
	int ReturnNoDB(); // return number patients in database
	BOOL FlagGetSche;

	CString PatientSelected;
	HTREEITEM hItem1;
	CString m_savestr;//save for last but one click
	CString ReIDFromPName(CString patientname);
	CString ReNameFromID(CString id1);
	void ReDrawStdNameFrmName(CString id);
	CString ReDateMax(CString id, CString wfl);
	CString ReSeries(CString id, CString wfl);
	CString *ReWFL(CString id);
	CString ReDoBFrmID(CString id1);
	CString *ReadDBFrmDate(CString date1);


	afx_msg void OnNMDblclkTree1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickTree1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnTvnSelchangedTree1(NMHDR *pNMHDR, LRESULT *pResult);


	CString m_name;
	CString m_id;
	CString m_dob;

	CString ReturnID1(CString datetime);
	CString ReturnStudyName(CString date1);
	CString ReturnName(CString id1);//return name if we know id patient
	CString ReturnSex(CString id1);
	CString ReturnDOB(CString id1);
	CString ReturnDate(CString id1);
	

	void DeleteMemberDB(CString timedate);
	CSkinListCtrl m_SkinList;
	CFont font;
	CMenu m_menu;

	void OnEditDelete();
	void OnEditCut();
	void OnEditCopy();
	void OnEditPaste();
	void OnEditCorrect();
	void OnPatientRegister();
	void OnViewViewscheduler();
	void OnFilterSetfillter();
	void OnFilterApplyingfilter();
	CString* ReListPaFilter(CString name1, CString date1, CString date2,CString study11,CString m_series11);
	void ReDrawFilter(CString *TimeListPa);


	CString* RePaListSche(CString date1);
	CString* ReIDNameFrmDateSChe(int index,CString *listdate1,int countlist);	
	CString*** ReTimeDateSche(CString *idlist,int countid,CString **wfllist);
	int ReNoDBSChe();
	CString** ReWFLSche(CString *idlist,CString *datelist,int countid,int countlist);
	CString strcopy;

	afx_msg void OnClose();


	typedef struct PatientInfor
	{ 
		CString m_id1;
		CString m_name1;
		CString m_study1;
		CString m_date1;
		CString m_series1;
		CString m_database1;
		CString m_timesystem1;
		CString m_sex1;
		CString m_dob1;		

	}Paient_Struct;


	Paient_Struct *m_patientinfor;
	int m_total;

	void ReadAllFromDatabase();
	CString ReturnDateFrmTimesys(CString datetime);

	CString chosen_date;

	void ClearSchedule();

	BOOL FLag_ClearSche;


	CString* ReIDNameFrmTimesys(int index,CString *listdate1,int countlist);

	CString** ReWFLScheFrmDateandTimesys(CString *idlist,CString *datelist,int countid,int countlist);

	void RemoveDir(CString strPath);

	BOOL DeleteDirectory( CString strPath );




};


