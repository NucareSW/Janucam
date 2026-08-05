// ImgAnaDetail.cpp : implementation file
//

#include "stdafx.h"
#include "YanuCam.h"
#include "ImgAnaDetail.h"


// CImgAnaDetail dialog

IMPLEMENT_DYNAMIC(CImgAnaDetail, CDialog)

CImgAnaDetail::CImgAnaDetail(CWnd* pParent /*=NULL*/)
	: CDialog(CImgAnaDetail::IDD, pParent)
{

}

CImgAnaDetail::~CImgAnaDetail()
{
}

void CImgAnaDetail::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CImgAnaDetail, CDialog)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CImgAnaDetail message handlers

// CIntenGraphDetail message handlers
int CImgAnaDetail::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	GetClientRect(&m_MainRect);
	CRect rect1;
	rect1.top=m_MainRect.top;
	rect1.right=m_MainRect.right;
	rect1.bottom=m_MainRect.bottom;
	rect1.left=m_MainRect.left;
	// TODO:  Add your specialized creation code here
	m_ImgAnaDetailBG.Create(NULL,NULL,WS_CHILD |WS_VISIBLE,rect1,this,1001); //size max of image is 256*256
	m_ImgAnaDetailBG.RedrawWindow();

	CRect rect2;	
	return 0;
}

void CImgAnaDetail::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	GetClientRect(&m_MainRect);
	CRect rect1;
	rect1.top=m_MainRect.top;
	rect1.right=m_MainRect.right;
	rect1.bottom=m_MainRect.bottom;
	rect1.left=m_MainRect.left;


	if(m_ImgAnaDetailBG) m_ImgAnaDetailBG.MoveWindow(rect1);
	//m_ImgAnaDetailBG.RedrawWindow(); 

	//RedrawWindow();

	// TODO: Add your message handler code here
}

BOOL CImgAnaDetail::OnInitDialog()
{

	CDialog::ModifyStyleEx(0,WS_EX_APPWINDOW); //show icon on task bar
	CDialog::OnInitDialog();

	HICON hIcon=LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME));
	//Specifies a 32 pixel by 32 pixel icon if TRUE; specifies a 16 pixel by 16 pixel icon if FALSE.
	CDialog::SetIcon(hIcon,TRUE);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CImgAnaDetail::OnClose()
{
	
		
	
	m_ImgAnaDetailBG.m_Frame_graph1.Clear();
	m_ImgAnaDetailBG.m_Frame_graph2.Clear();

	m_ImgAnaDetailBG.m_btn_det1.SetCheck(1);
	m_ImgAnaDetailBG.m_dual_play=TRUE;
	
	m_ImgAnaDetailBG.ClearAll1();
	m_ImgAnaDetailBG.ClearAll2();
	m_ImgAnaDetailBG.ClearAll();
//	m_ImgAnaDetailBG.DestroyWindow();



	CDialog::OnClose();
}

BOOL CImgAnaDetail::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class

	if(pMsg->message==WM_KEYDOWN)
	{
		//using Delete from keyboard to delete 
		if(pMsg->wParam==VK_DELETE)
		{


			//if (m_tabAnalysis)
			{
				if (m_ImgAnaDetailBG.Mode_Frm==1)
				{
					if (m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt>-1)
					{
						//delete old rectangle			

						if (m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Rect_Pre>-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph1.VertexCirCle_Rect(m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Rect_Pre][0],m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Rect_Pre][1]);

							m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Rect_Pre=-1;
						}

						m_ImgAnaDetailBG.m_Frame_graph1.DrawROIRect(m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][1],m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt);

						//m_ImgAnaDetailBG.m_Frame_graph1.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][1],1);

						//delete data
						if (m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt<m_ImgAnaDetailBG.m_Frame_graph1.NoRoiRect)
						{
							for (int i=m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt;i<m_ImgAnaDetailBG.m_Frame_graph1.NoRoiRect;i++)
							{
								m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[i][0]=m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[i+1][0];
								m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[i][1]=m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[i+1][1];


							m_ImgAnaDetailBG.ClearAll1();



								//update 20140620
								for (int j=0;j<4096;j++)
								{
									//	m_ImgAnaDetailBG.RectROI_Cnt[i]=m_ImgAnaDetailBG.RectROI_Cnt[i+1];
//  									m_ImgAnaDetailBG.RectROI_Pixel[i]=m_ImgAnaDetailBG.RectROI_Pixel[i+1];
//  									m_ImgAnaDetailBG.RectROI_Cnt[i+1]=0;
//  									m_ImgAnaDetailBG.RectROI_Pixel[i+1]=0;
								}
//  								m_ImgAnaDetailBG.RectROI_chck[i]=m_ImgAnaDetailBG.RectROI_chck[i+1];
//  								m_ImgAnaDetailBG.RectROI_Select=0;
//  								m_ImgAnaDetailBG.RectROI_chck[i+1]=0;
//  
//  								m_ImgAnaDetailBG.Rect_Color[i]=m_ImgAnaDetailBG.Rect_Color[i+1];
//  								m_ImgAnaDetailBG.Rect_Color[i+1]=0;

							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
							//m_ImgAnaDetailBG.m_Frame_graph1.Rect_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.ROIGrph.Rect_Color[i];

						}

						m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt=-1;
						m_ImgAnaDetailBG.m_Frame_graph1.NoRoiRect=m_ImgAnaDetailBG.m_Frame_graph1.NoRoiRect-1;



					}



					//delete circle
					if (m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt>-1)
					{

						if (m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Cir_Pre>-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph1.VertexCirCle_Rect(m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][1]);

							m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Cir_Pre=-1;
						}


						//delete old rectangle			
						m_ImgAnaDetailBG.m_Frame_graph1.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][1],2,m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt);
						//m_ImgAnaDetailBG.m_Frame_graph1.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][1],1);

						//delete data
						if (m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt<m_ImgAnaDetailBG.m_Frame_graph1.NoRoiCir)
						{
							for (int i=m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt;i<m_ImgAnaDetailBG.m_Frame_graph1.NoRoiCir;i++)
							{
								m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[i][0]=m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[i+1][0];
								m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[i][1]=m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[i+1][1];


								m_ImgAnaDetailBG.ClearAll1();


							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
						//	m_ImgAnaDetailBG.m_Frame_graph1.Cir_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.Cir_Color[i];

						}


						m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt=-1;
						m_ImgAnaDetailBG.m_Frame_graph1.NoRoiCir=m_ImgAnaDetailBG.m_Frame_graph1.NoRoiCir-1;

					}
				}


				//delete polygon
				if (m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt>-1)
				{
					if (m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Poly_Pre>-1)
					{
						for (int i=0;i<m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Poly_Pre];i++)
						{
							m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Point(m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Poly_Pre][i]);
						}
						m_ImgAnaDetailBG.m_Frame_graph1.Vertex_Poly_Pre=-1;

					}

					//delete polygon
					for (int i=0;i<m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt];i++)
					{
						if (i==m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt]-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph1.DrawLine(m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt][i],m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt);

						}
						else m_ImgAnaDetailBG.m_Frame_graph1.DrawLine(m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt][i],m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt][i+1],m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt);

					}



					//delete data
					if (m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt<m_ImgAnaDetailBG.m_Frame_graph1.NoPoly)
					{
						for (int i=m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt;i<m_ImgAnaDetailBG.m_Frame_graph1.NoPoly;i++)
						{
							for (int j=0;j<m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[i+1];j++)
							{
								m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[i][j]=m_ImgAnaDetailBG.m_Frame_graph1.PolyPtArr[i+1][j];	

							}

							m_ImgAnaDetailBG.TotalCnt_roi1=0;
							m_ImgAnaDetailBG.Totalpixel_roi1=0;
							m_ImgAnaDetailBG.Max_roi1=0;
							m_ImgAnaDetailBG.Min_roi1=0;
							m_ImgAnaDetailBG.Avg_roi1=0;
							m_ImgAnaDetailBG.Var_roi1=0;
							m_ImgAnaDetailBG.Std_roi1=0;
							m_ImgAnaDetailBG.Median_roi1=0;
							m_ImgAnaDetailBG.Size_roi1=0;


							m_ImgAnaDetailBG.ClearAll1();

							m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[i]=m_ImgAnaDetailBG.m_Frame_graph1.SaveNoPoly[i+1];
						}

					}


					//update color
					for (int i=0;i<16;i++)
					{
						//m_ImgAnaDetailBG.m_Frame_graph1.Poly_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.Poly_Color[i];

					}

					//detele Number polygon

					m_ImgAnaDetailBG.m_Frame_graph1.PolyCurrt=-1;
					m_ImgAnaDetailBG.m_Frame_graph1.NoPoly=m_ImgAnaDetailBG.m_Frame_graph1.NoPoly-1;


				}				

			}



			//delete graph2
			//if (m_tabAnalysis)
			{
				if (m_ImgAnaDetailBG.Mode_Frm==2)
				{
					if (m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt>-1)
					{
						//delete old rectangle			

						if (m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Rect_Pre>-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph2.VertexCirCle_Rect(m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Rect_Pre][0],m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Rect_Pre][1]);

							m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Rect_Pre=-1;
						}

						m_ImgAnaDetailBG.m_Frame_graph2.DrawROIRect(m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt][0],m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt][1],m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt);

						//m_ImgAnaDetailBG.m_Frame_graph1.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.RectPtArr[m_ImgAnaDetailBG.m_Frame_graph1.RectCurrt][1],1);

						//delete data
						if (m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt<m_ImgAnaDetailBG.m_Frame_graph2.NoRoiRect)
						{
							for (int i=m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt;i<m_ImgAnaDetailBG.m_Frame_graph2.NoRoiRect;i++)
							{
								m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[i][0]=m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[i+1][0];
								m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[i][1]=m_ImgAnaDetailBG.m_Frame_graph2.RectPtArr[i+1][1];


								m_ImgAnaDetailBG.ClearAll2();

							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
							//m_ImgAnaDetailBG.m_Frame_graph2.Rect_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.Rect_Color2[i];

						}

						m_ImgAnaDetailBG.m_Frame_graph2.RectCurrt=-1;
						m_ImgAnaDetailBG.m_Frame_graph2.NoRoiRect=m_ImgAnaDetailBG.m_Frame_graph2.NoRoiRect-1;



					}



					//delete circle
					if (m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt>-1)
					{

						if (m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Cir_Pre>-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph2.VertexCirCle_Rect(m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt][1]);

							m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Cir_Pre=-1;
						}


						//delete old rectangle			
						m_ImgAnaDetailBG.m_Frame_graph2.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt][1],2,m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt);
						//m_ImgAnaDetailBG.m_Frame_graph1.DrawCircle(m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][0],m_ImgAnaDetailBG.m_Frame_graph1.CirPtArr[m_ImgAnaDetailBG.m_Frame_graph1.CirCurrt][1],1);

						//delete data
						if (m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt<m_ImgAnaDetailBG.m_Frame_graph2.NoRoiCir)
						{
							for (int i=m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt;i<m_ImgAnaDetailBG.m_Frame_graph2.NoRoiCir;i++)
							{
								m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[i][0]=m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[i+1][0];
								m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[i][1]=m_ImgAnaDetailBG.m_Frame_graph2.CirPtArr[i+1][1];

								m_ImgAnaDetailBG.ClearAll2();

							}

						}

						//update color
						for (int i=0;i<16;i++)
						{
							//m_ImgAnaDetailBG.m_Frame_graph2.Cir_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.Cir_Color2[i];

						}


						m_ImgAnaDetailBG.m_Frame_graph2.CirCurrt=-1;
						m_ImgAnaDetailBG.m_Frame_graph2.NoRoiCir=m_ImgAnaDetailBG.m_Frame_graph2.NoRoiCir-1;

					}
				}


				//delete polygon
				if (m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt>-1)
				{
					if (m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Poly_Pre>-1)
					{
						for (int i=0;i<m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Poly_Pre];i++)
						{
							m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Point(m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Poly_Pre][i]);
						}
						m_ImgAnaDetailBG.m_Frame_graph2.Vertex_Poly_Pre=-1;

					}

					//delete polygon
					for (int i=0;i<m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt];i++)
					{
						if (i==m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt]-1)
						{
							m_ImgAnaDetailBG.m_Frame_graph2.DrawLine(m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt][i],m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt][0],m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt);

						}
						else m_ImgAnaDetailBG.m_Frame_graph2.DrawLine(m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt][i],m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt][i+1],m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt);

					}



					//delete data
					if (m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt<m_ImgAnaDetailBG.m_Frame_graph2.NoPoly)
					{
						for (int i=m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt;i<m_ImgAnaDetailBG.m_Frame_graph2.NoPoly;i++)
						{
							for (int j=0;j<m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[i+1];j++)
							{
								m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[i][j]=m_ImgAnaDetailBG.m_Frame_graph2.PolyPtArr[i+1][j];	

							}

							m_ImgAnaDetailBG.ClearAll2();


							m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[i]=m_ImgAnaDetailBG.m_Frame_graph2.SaveNoPoly[i+1];
						}

					}


					//update color
 					for (int i=0;i<16;i++)
 					{
 						//m_ImgAnaDetailBG.m_Frame_graph2.Poly_Color[i]=0xFFFFFF -m_ImgAnaDetailBG.Poly_Color2[i];
 
 					}

					//detele Number polygon

					m_ImgAnaDetailBG.m_Frame_graph2.PolyCurrt=-1;
					m_ImgAnaDetailBG.m_Frame_graph2.NoPoly=m_ImgAnaDetailBG.m_Frame_graph2.NoPoly-1;


				}				

			}


			//m_ImgAnaDetailBG.ROIGrph.m_IntenData.Clear();
			//m_ImgAnaDetailBG.ROIGrph.Count_ROI=0;
			if (m_ImgAnaDetailBG.m_dual_play==TRUE)
			{
				m_ImgAnaDetailBG.RedrawWindow(CRect(m_MainRect.left,m_ImgAnaDetailBG.m_RectFrame1.bottom+50/*m_MainRect.Height()*0.5*/,m_MainRect.right,m_MainRect.bottom));

			}

			else
			{
				m_ImgAnaDetailBG.RedrawWindow(CRect(m_ImgAnaDetailBG.m_RectFrame1.right+50,m_ImgAnaDetailBG.m_RectFrame1.top,m_ImgAnaDetailBG.m_MainRect.right,m_ImgAnaDetailBG.m_MainRect.bottom));

			}
		





		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}
