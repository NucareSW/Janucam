#pragma once


// CResult_QC

class CResult_QC : public CWnd
{
	DECLARE_DYNAMIC(CResult_QC)

public:
	CResult_QC();
	virtual ~CResult_QC();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();

	void DrawSpc(HDC hDC);
	CDC * pDC ;
	CRect rcWindow,rcData;
	HDC hDC;

	HBITMAP m_hMemBitmap;
	HDC m_hMemDC;

	void DrawBG(HDC hDC);

	void CreateMemResouce(void);

	afx_msg void OnSize(UINT nType, int cx, int cy);

	BOOL PRINTMODE;

	void DrawResult(HDC hDC);
	void DataRect(void);

	//double spa_h_ufov, abs_spa_h_ufov,diff_spa_mean_h_ufov,diff_spa_stand_h_ufov;
	//double spa_h_cfov, abs_spa_h_cfov,diff_spa_mean_h_cfov,diff_spa_stand_h_cfov;

	//double spa_v_ufov, abs_spa_v_ufov,diff_spa_mean_v_ufov,diff_spa_stand_v_ufov;
	//double spa_v_cfov, abs_spa_v_cfov,diff_spa_mean_v_cfov,diff_spa_stand_v_cfov;

	double energy_res_ufov,energy_res_cfov;

	double IU_UFOV,DU_UFOV;

	double IU_CFOV,DU_CFOV;

	HFONT hFont, hOldFont;

	CString CheckInput(double m_val);

	void ClearAll();

	int ratio;

};



