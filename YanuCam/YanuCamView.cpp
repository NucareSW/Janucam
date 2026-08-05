
// YanuCamView.cpp : implementation of the CYanuCamView class
//

#include "stdafx.h"
#include "YanuCam.h"
#include "YanuCamDoc.h"
#include "YanuCamView.h"
#include "PatientManager.h"
#include "abc.h"
#include <comdef.h>
#include <afxpriv.h>
#include <direct.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define SIZE_BTN_TOP 10

// CYanuCamView

IMPLEMENT_DYNCREATE(CYanuCamView, CView)

BEGIN_MESSAGE_MAP(CYanuCamView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CYanuCamView::OnFilePrintPreview)
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_NOTIFY(LVN_ITEMCHANGED, ID_LIST, &CYanuCamView::OnLvnItemchangedList1)
	ON_NOTIFY(NM_CLICK, ID_LIST, &CYanuCamView::OnNMClickList1)
	ON_NOTIFY(NM_RCLICK, ID_LIST, &CYanuCamView::OnNMRClickList1)
	ON_NOTIFY(NM_DBLCLK, ID_LIST, &CYanuCamView::OnNMDblclkList1)
	ON_WM_CREATE()

END_MESSAGE_MAP()

// CYanuCamView construction/destruction

CYanuCamView::CYanuCamView()
{

	

// 	int c=255;
// 	char c1=char(c);
//  	int m1=85534;
//  
//  	 char c1=m1& 0xff;
//  	 char c2=(m1 >> 8) & 0xff;
//  
//  	char c11=(char)c1;
//  	char c12=(char)c2;
//  
//  
//  	unsigned char c13=unsigned char(c11);
//  	unsigned char c14=unsigned char(c12);
//  
//  	int m2=c13+c14*256;
// 
// int m3=c14+c13*256;

	m_img_bg_top = GetPngResource(IDB_BG_TOP);
	m_img_bg_workflow = GetPngResource(IDB_BG_WORKFLOW);
	m_img_study_title = GetPngResource(IDB_TITLE_STUDY);
	m_img_Search_bar = GetPngResource(IDB_BG_SEARCH);
	m_img_study_last = GetPngResource(IDB_BTN_STUDY_LAST);

	m_btn_pati.IsMouse_on= false;
	m_btn_pati.IsMouse_Clicked= false;
	m_btn_pati.Img_bg = GetPngResource(IDB_BTN_PATIENT);
	m_btn_pati.Img_Mouse_On = GetPngResource(IDB_BTN_PATIENT_ON);
	m_btn_pati.Img_now = m_btn_pati.Img_bg;
	m_btn_pati.rect = CRect(20, 10 , Image(m_btn_pati.Img_now).GetWidth()+20, Image(m_btn_pati.Img_now).GetHeight()+10);

	m_btn_Refresh.IsMouse_on= false;
	m_btn_Refresh.IsMouse_Clicked= false;
	m_btn_Refresh.Img_bg = GetPngResource(IDB_BTN_REFRESH);
	m_btn_Refresh.Img_Mouse_On = GetPngResource(IDB_BTN_REFRESH_ON);
	m_btn_Refresh.Img_now = m_btn_Refresh.Img_bg;
	m_btn_Refresh.rect = CRect(65, 10 , Image(m_btn_Refresh.Img_now).GetWidth()+65, Image(m_btn_Refresh.Img_now).GetHeight()+10);

	m_btn_Add.IsMouse_on= false;
	m_btn_Add.IsMouse_Clicked= false;
	m_btn_Add.Img_bg = GetPngResource(IDB_BTN_ADD);
	m_btn_Add.Img_Mouse_On = GetPngResource(IDB_BTN_ADD_ON);
	m_btn_Add.Img_now = m_btn_Add.Img_bg;
	m_btn_Add.rect = CRect(110, 10 , Image(m_btn_Add.Img_now).GetWidth()+110, Image(m_btn_Add.Img_now).GetHeight()+10);

	m_btn_Delete.IsMouse_on= false;
	m_btn_Delete.IsMouse_Clicked= false;
	m_btn_Delete.Img_bg = GetPngResource(IDB_BTN_DEL);
	m_btn_Delete.Img_Mouse_On = GetPngResource(IDB_BTN_DEL_ON);
	m_btn_Delete.Img_now = m_btn_Delete.Img_bg;
	m_btn_Delete.rect = CRect(155, 10 , Image(m_btn_Delete.Img_now).GetWidth()+155, Image(m_btn_Delete.Img_now).GetHeight()+10);

	m_btn_Edit.IsMouse_on= false;
	m_btn_Edit.IsMouse_Clicked= false;
	m_btn_Edit.Img_bg = GetPngResource(IDB_BTN_EDIT);
	m_btn_Edit.Img_Mouse_On = GetPngResource(IDB_BTN_EDIT_ON);
	m_btn_Edit.Img_now = m_btn_Edit.Img_bg;
	m_btn_Edit.rect = CRect(200, 10 , Image(m_btn_Edit.Img_now).GetWidth()+200, Image(m_btn_Edit.Img_now).GetHeight()+10);

	m_btn_Search.IsMouse_on= false;
	m_btn_Search.IsMouse_Clicked= false;
	m_btn_Search.Img_bg = GetPngResource(IDB_BTN_SEARCH);
	m_btn_Search.Img_Mouse_On = GetPngResource(IDB_BTN_SEARCH_ON);
	m_btn_Search.Img_now = m_btn_Search.Img_bg;
	//m_btn_Search.rect = CRect(Image(m_img_bg_workflow).GetWidth(), 10 , Image(m_btn_Edit.Img_now).GetWidth()+200, Image(m_btn_Edit.Img_now).GetHeight()+10);

	m_btn_Thyro.IsMouse_on= false;
	m_btn_Thyro.IsMouse_Clicked= false;
	m_btn_Thyro.Img_bg = GetPngResource(IDB_BTN_THYROID);
	m_btn_Thyro.Img_Mouse_On = GetPngResource(IDB_BTN_THYROID_ON);
	m_btn_Thyro.Img_now = m_btn_Thyro.Img_bg;
	

	m_btn_breast.IsMouse_on= false;
	m_btn_breast.IsMouse_Clicked= false;
	m_btn_breast.Img_bg = GetPngResource(IDB_BTN_BEAST);
	m_btn_breast.Img_Mouse_On = GetPngResource(IDB_BTN_BREAST_ON);
	m_btn_breast.Img_now = m_btn_breast.Img_bg;
	

	m_btn_joint.IsMouse_on= false;
	m_btn_joint.IsMouse_Clicked= false;
	m_btn_joint.Img_bg = GetPngResource(IDB_BTN_JOINT);
	m_btn_joint.Img_Mouse_On = GetPngResource(IDB_BTN_JOINT_ON);
	m_btn_joint.Img_now = m_btn_joint.Img_bg;

	m_btn_qc.IsMouse_on= false;
	m_btn_qc.IsMouse_Clicked= false;
	m_btn_qc.Img_bg = GetPngResource(IDB_BTN_QC);
	m_btn_qc.Img_Mouse_On = GetPngResource(IDB_BTN_QC_ON);
	m_btn_qc.Img_now = m_btn_qc.Img_bg;

	m_btn_qc_daily.IsMouse_on= false;
	m_btn_qc_daily.IsMouse_Clicked= false;
	m_btn_qc_daily.Img_bg = GetPngResource(IDB_BTN_DC);
	m_btn_qc_daily.Img_Mouse_On = GetPngResource(IDB_BTN_DC_ON);
	m_btn_qc_daily.Img_now = m_btn_qc_daily.Img_bg;


	//add some variables
	First=TRUE;

	Thyro_Flg=FALSE;
	Breast_Flg=FALSE;
	Joint_Flg=FALSE;



}

CYanuCamView::~CYanuCamView()
{
}

BOOL CYanuCamView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CYanuCamView drawing

void CYanuCamView::OnDraw(CDC* pDC)
{
	CYanuCamDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
// 	
// 	m_pClientSocket = new CClientSocket();
// 	
//  	if(! m_pClientSocket->Create())
//  	{
//  		//MessageBox(_T("Create success"));
//  		//	exit(0);
//  	}
// 
//  	if(! m_pClientSocket->Connect(IP, PORT))	//Connect
//  	{
//  		//AfxMessageBox("연결 실패", MB_OK, 0);
//  		//MessageBox(_T("connect success"));
//  	}
//  	else
//  	{
//  		//	AfxMessageBox("연결 성공", MB_OK, 0);
//  		
//  		MessageBox(_T("connect fail"));
//  	}

// 	m_pClientSocket->Send("U2AA",2,0);




// 	CWnd* pWnd = AfxGetMainWnd();
// 	m_pClientSocket = new CClientSocket(pWnd->m_hWnd);
// 
// 	if(! m_pClientSocket->Create())
// 	{
// 		//	AfxMessageBox("소켓 생성 에러", MB_OK, 0);
// 		//	exit(0);
// 	}
// 
// 	if(! m_pClientSocket->Connect(IP, PORT))	//Connect
// 	{
// 		//AfxMessageBox("연결 실패", MB_OK, 0);
// 		MessageBox(_T("connect success"));
// 	}
// 	else
// 	{
// 		//	AfxMessageBox("연결 성공", MB_OK, 0);
// 		
// 		MessageBox(_T("connect fail"));
// 	}
	

	Bitmap bmp(m_MainRect.right,m_MainRect.bottom);
	Graphics* _G  = Graphics::FromImage(&bmp); //더블버퍼링을 위한 
	_G->SetInterpolationMode(InterpolationModeHighQuality);//그래픽 퀄리티 증가
	//_G->SetTextRenderingHint((TextRenderingHint)4); //안티알리아싱
	//SH_Apply_Transparent_BackGround(m_SuperWnd,&dc,IDB_BITMAP2,m_MainRect,m_MainRect);

	//-------------------------------------------------------------------------------------
	//_G->DrawImage(&Image(m_browser_Btn.Img_Now),20,10,m_browser_Btn.rect.Width(),m_browser_Btn.rect.Height());
	_G->FillRectangle(&SolidBrush(Color(255,255,255)),0,0,m_MainRect.Width(),m_MainRect.Height());

	Image bg(m_img_bg_top);
	_G->DrawImage(&bg,0,0,m_MainRect.right,55);

	Image workflow(m_img_bg_workflow);
	_G->DrawImage(&Image(m_img_bg_workflow),(REAL)m_MainRect.right-workflow.GetWidth(), 
											(REAL)bg.GetHeight(), (REAL)workflow.GetWidth(), (REAL)m_MainRect.bottom-bg.GetHeight());

    Image searchBar(m_img_Search_bar);
  	_G->DrawImage(&searchBar, (REAL) m_MainRect.right- workflow.GetWidth() - searchBar.GetWidth() - m_btn_Search.rect.Width(),
  							  (REAL) bg.GetHeight() - searchBar.GetHeight(),
  							  (REAL) searchBar.GetWidth(),
  							  (REAL) searchBar.GetHeight());


	Image study(m_img_study_title);
	_G->DrawImage(&study,(REAL)(m_MainRect.right - workflow.GetWidth())+12,
						 (REAL)bg.GetHeight() - study.GetHeight(),
						 (REAL)study.GetWidth(),
						 (REAL)study.GetHeight());

	Image sudy_last(m_img_study_last);
	_G->DrawImage(&sudy_last,(REAL)(m_MainRect.right - workflow.GetWidth())+2,
		(REAL)m_btn_joint.rect.bottom,
		(REAL)sudy_last.GetWidth(),
		(REAL)sudy_last.GetHeight());
	

	_G->DrawImage(&Image(m_btn_pati.Img_now),m_btn_pati.rect.left,m_btn_pati.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Refresh.Img_now),m_btn_Refresh.rect.left,m_btn_Refresh.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Add.Img_now),m_btn_Add.rect.left,m_btn_Add.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Delete.Img_now),m_btn_Delete.rect.left,m_btn_Delete.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Edit.Img_now),m_btn_Edit.rect.left,m_btn_Edit.rect.top,35,35);
	_G->DrawImage(&Image(m_btn_Search.Img_now),m_btn_Search.rect.left,m_btn_Search.rect.top,m_btn_Search.rect.Width(),m_btn_Search.rect.Height());

	_G->DrawImage(&Image(m_btn_Thyro.Img_now),m_btn_Thyro.rect.left,m_btn_Thyro.rect.top,m_btn_Thyro.rect.Width(),m_btn_Thyro.rect.Height());
	_G->DrawImage(&Image(m_btn_breast.Img_now),m_btn_breast.rect.left,m_btn_breast.rect.top,m_btn_breast.rect.Width(),m_btn_breast.rect.Height());
	_G->DrawImage(&Image(m_btn_joint.Img_now),m_btn_joint.rect.left,m_btn_joint.rect.top,m_btn_joint.rect.Width(),m_btn_joint.rect.Height());
	
	_G->DrawImage(&Image(m_btn_qc.Img_now),m_btn_qc.rect.left,m_btn_qc.rect.top,m_btn_qc.rect.Width(),m_btn_qc.rect.Height());

	_G->DrawImage(&Image(m_btn_qc_daily.Img_now),m_btn_qc_daily.rect.left,m_btn_qc_daily.rect.top,m_btn_qc_daily.rect.Width(),m_btn_qc_daily.rect.Height());


	//Bitmap bmp2(m_MainRect.right,m_MainRect.bottom);
	//bmp2.FromResource(IDB_BITMAP_TASKBAR_NEW);

	//_G->DrawImage(&bmp2,20,10,m_browser_Btn.rect.Width(),m_browser_Btn.rect.Height());


	//-------------------------------------------------------------------------------------
	Graphics G(pDC->GetSafeHdc()); //진짜 Draw
	G.DrawImage(&bmp,0,0,m_MainRect.Width(),m_MainRect.Height());

	delete _G;

	// TODO: add draw code for native data here
	//add list patient from database
	
}


// CYanuCamView printing


void CYanuCamView::OnFilePrintPreview()
{
	AFXPrintPreview(this);
}

BOOL CYanuCamView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CYanuCamView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CYanuCamView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CYanuCamView::OnRButtonUp(UINT nFlags, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CYanuCamView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
}


// CYanuCamView diagnostics

#ifdef _DEBUG
void CYanuCamView::AssertValid() const
{
	CView::AssertValid();
}

void CYanuCamView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CYanuCamDoc* CYanuCamView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CYanuCamDoc)));
	return (CYanuCamDoc*)m_pDocument;
// 
// 	CYanuCamDoc* pDoc =
// 		(CYanuCamDoc*)((CMainFrame*)AfxGetMainWnd())->GetActiveDocument(); 
// 	return  pDoc;
}
#endif //_DEBUG


// CYanuCamView message handlers

void CYanuCamView::OnSize(UINT nType, int cx, int cy)
{
	GetClientRect(&m_MainRect);

	m_btn_Search.rect = CRect(cx - Image(m_img_bg_workflow).GetWidth() - Image(m_btn_Search.Img_now).GetWidth(),
							  Image(m_img_bg_top).GetHeight() - Image(m_btn_Search.Img_now).GetHeight(),
							  cx - Image(m_img_bg_workflow).GetWidth(),
							   Image(m_img_bg_top).GetHeight()	
							  );

	m_btn_Thyro.rect = CRect(cx -Image(m_img_bg_workflow).GetWidth()+12,
							 Image(m_img_bg_top).GetHeight(),
							 cx -Image(m_img_bg_workflow).GetWidth() + Image(m_btn_Thyro.Img_now).GetWidth()+12,
							 Image(m_img_bg_top).GetHeight() + Image(m_btn_Thyro.Img_now).GetHeight());

	m_btn_breast.rect = CRect(cx -Image(m_img_bg_workflow).GetWidth()+12,
							Image(m_img_bg_top).GetHeight() + Image(m_btn_breast.Img_now).GetHeight(),
							cx -Image(m_img_bg_workflow).GetWidth() + Image(m_btn_breast.Img_now).GetWidth()+12,
							Image(m_img_bg_top).GetHeight() + Image(m_btn_breast.Img_now).GetHeight() + Image(m_btn_breast.Img_now).GetHeight());

	m_btn_joint.rect = CRect(cx -Image(m_img_bg_workflow).GetWidth()+12,
								Image(m_img_bg_top).GetHeight()+ Image(m_btn_joint.Img_now).GetHeight()+ Image(m_btn_joint.Img_now).GetHeight(),
								cx -Image(m_img_bg_workflow).GetWidth() + Image(m_btn_joint.Img_now).GetWidth()+12,
								Image(m_img_bg_top).GetHeight() + Image(m_btn_joint.Img_now).GetHeight()+ Image(m_btn_joint.Img_now).GetHeight()+ Image(m_btn_joint.Img_now).GetHeight());

	//quality control

	
	m_btn_qc_daily.rect.left =m_MainRect.right-Image(m_img_bg_workflow).GetWidth()+ (Image(m_img_bg_workflow).GetWidth()-120)/3;	
	
	m_btn_qc_daily.rect.top = m_MainRect.bottom-60-12;

	m_btn_qc_daily.rect.right =m_btn_qc_daily.rect.left+60; 

	m_btn_qc_daily.rect.bottom =m_btn_qc_daily.rect.top+60;


	m_btn_qc.rect.left =m_btn_qc_daily.rect.right+ (Image(m_img_bg_workflow).GetWidth()-120)/3;		

	m_btn_qc.rect.top = m_MainRect.bottom-60-12;

	m_btn_qc.rect.right =m_btn_qc.rect.left+60; 

	m_btn_qc.rect.bottom =m_btn_qc.rect.top+60;		

	
	
	CView::OnSize(nType, cx, cy);


	CRect rect;
	GetClientRect(&rect);
	if(m_SkinList)
	{
		if(rect.Width() > 200 && rect.Height() > 200)
		{

			CRect rect1=CRect(rect.left,rect.left+55, rect.right-214, rect.bottom);
			m_SkinList.SetWindowPos(NULL, rect.left,rect.left+55, rect.right-214, rect.bottom, SWP_NOMOVE);//8 is distance
			m_SkinList.PositionScrollBars();

			//RESIZE
			//7=m_SkinList.GetHeaderCtrl()->GetItemCount()
			int disList=(rect.right-215-rect.left)/7; 
			for(int i = 0;i<7;i++)
			{ 
				m_SkinList.SetColumnWidth(i,disList );
			}
			m_SkinList.MoveWindow(rect1);

		}


	}

	if (Combo_StudyName)
	{
		Combo_StudyName.MoveWindow(m_MainRect.Width()-200-84-104-84-106,25,104,165);
	}

	if (id_edit_ctrl)
	{
		id_edit_ctrl.MoveWindow(m_MainRect.Width()-200-84-104-84-106+104+84,25,104,165);
	}

}

BOOL CYanuCamView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return true;
}

void CYanuCamView::OnMouseMove(UINT nFlags, CPoint point)
{

	// TODO: Add your message handler code here and/or call default
	if(m_btn_pati.rect.PtInRect(point)) 
	{
		if(m_btn_pati.IsMouse_on == false)
		{
			m_btn_pati.Img_now = m_btn_pati.Img_Mouse_On;
			m_btn_pati.IsMouse_on = true;
			RedrawWindow(m_btn_pati.rect);
		}
	}
	else if(m_btn_pati.IsMouse_on == true)
	{
		m_btn_pati.Img_now = m_btn_pati.Img_bg;
		m_btn_pati.IsMouse_on = false;
		RedrawWindow(m_btn_pati.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Refresh.rect.PtInRect(point)) 
	{
		if(m_btn_Refresh.IsMouse_on == false)
		{
			m_btn_Refresh.Img_now = m_btn_Refresh.Img_Mouse_On;
			m_btn_Refresh.IsMouse_on = true;
			RedrawWindow(m_btn_Refresh.rect);
		}
	}
	else if(m_btn_Refresh.IsMouse_on == true)
	{
		m_btn_Refresh.Img_now = m_btn_Refresh.Img_bg;
		m_btn_Refresh.IsMouse_on = false;
		RedrawWindow(m_btn_Refresh.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Add.rect.PtInRect(point)) 
	{
		if(m_btn_Add.IsMouse_on == false)
		{
			m_btn_Add.Img_now = m_btn_Add.Img_Mouse_On;
			m_btn_Add.IsMouse_on = true;
			RedrawWindow(m_btn_Add.rect);
		}
	}
	else if(m_btn_Add.IsMouse_on == true)
	{
		m_btn_Add.Img_now = m_btn_Add.Img_bg;
		m_btn_Add.IsMouse_on = false;
		RedrawWindow(m_btn_Add.rect);
	}
	//////////////////////////////////////////



	if(m_btn_Delete.rect.PtInRect(point)) 
	{
		if(m_btn_Delete.IsMouse_on == false)
		{
			m_btn_Delete.Img_now = m_btn_Delete.Img_Mouse_On;
			m_btn_Delete.IsMouse_on = true;
			RedrawWindow(m_btn_Delete.rect);
		}
	}
	else if(m_btn_Delete.IsMouse_on == true)
	{
		m_btn_Delete.Img_now = m_btn_Delete.Img_bg;
		m_btn_Delete.IsMouse_on = false;
		RedrawWindow(m_btn_Delete.rect);
	}
	//////////////////////////////////////////


	if(m_btn_Edit.rect.PtInRect(point)) 
	{
		if(m_btn_Edit.IsMouse_on == false)
		{
			m_btn_Edit.Img_now = m_btn_Edit.Img_Mouse_On;
			m_btn_Edit.IsMouse_on = true;
			RedrawWindow(m_btn_Edit.rect);
		}
	}
	else if(m_btn_Edit.IsMouse_on == true)
	{
		m_btn_Edit.Img_now = m_btn_Edit.Img_bg;
		m_btn_Edit.IsMouse_on = false;
		RedrawWindow(m_btn_Edit.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Search.rect.PtInRect(point)) 
	{
		if(m_btn_Search.IsMouse_on == false)
		{
			m_btn_Search.Img_now = m_btn_Search.Img_Mouse_On;
			m_btn_Search.IsMouse_on = true;
			RedrawWindow(m_btn_Search.rect);
		}
	}
	else if(m_btn_Search.IsMouse_on == true)
	{
		m_btn_Search.Img_now = m_btn_Search.Img_bg;
		m_btn_Search.IsMouse_on = false;
		RedrawWindow(m_btn_Search.rect);
	}
	//////////////////////////////////////////

	if(m_btn_Thyro.rect.PtInRect(point)) 
	{
		if(m_btn_Thyro.IsMouse_on == false)
		{
			m_btn_Thyro.Img_now = m_btn_Thyro.Img_Mouse_On;
			m_btn_Thyro.IsMouse_on = true;
			RedrawWindow(m_btn_Thyro.rect);
		}
	}
	else if(m_btn_Thyro.IsMouse_on == true)
	{
		m_btn_Thyro.Img_now = m_btn_Thyro.Img_bg;
		m_btn_Thyro.IsMouse_on = false;
		RedrawWindow(m_btn_Thyro.rect);
	}
	//////////////////////////////////////////

	if(m_btn_breast.rect.PtInRect(point)) 
	{
		if(m_btn_breast.IsMouse_on == false)
		{
			m_btn_breast.Img_now = m_btn_breast.Img_Mouse_On;
			m_btn_breast.IsMouse_on = true;
			RedrawWindow(m_btn_breast.rect);
		}
	}
	else if(m_btn_breast.IsMouse_on == true)
	{
		m_btn_breast.Img_now = m_btn_breast.Img_bg;
		m_btn_breast.IsMouse_on = false;
		RedrawWindow(m_btn_breast.rect);
	}
	//////////////////////////////////////////

	if(m_btn_joint.rect.PtInRect(point)) 
	{
		if(m_btn_joint.IsMouse_on == false)
		{
			m_btn_joint.Img_now = m_btn_joint.Img_Mouse_On;
			m_btn_joint.IsMouse_on = true;
			RedrawWindow(m_btn_joint.rect);
		}
	}
	else if(m_btn_joint.IsMouse_on == true)
	{
		m_btn_joint.Img_now = m_btn_joint.Img_bg;
		m_btn_joint.IsMouse_on = false;
		RedrawWindow(m_btn_joint.rect);
	}


	//quality control
	if(m_btn_qc.rect.PtInRect(point)) 
	{
		if(m_btn_qc.IsMouse_on == false)
		{
			m_btn_qc.Img_now = m_btn_qc.Img_Mouse_On;
			m_btn_qc.IsMouse_on = true;
			RedrawWindow(m_btn_qc.rect);
		}
		else if(m_btn_qc.IsMouse_on == true)
		{
			m_btn_qc.Img_now = m_btn_qc.Img_bg;
			m_btn_qc.IsMouse_on = false;
			RedrawWindow(m_btn_qc.rect);
		}
	}

	//quality control
	if(m_btn_qc_daily.rect.PtInRect(point)) 
	{
		if(m_btn_qc_daily.IsMouse_on == false)
		{
			m_btn_qc_daily.Img_now = m_btn_qc_daily.Img_Mouse_On;
			m_btn_qc_daily.IsMouse_on = true;
			RedrawWindow(m_btn_qc_daily.rect);
		}
		else if(m_btn_qc_daily.IsMouse_on == true)
		{
			m_btn_qc_daily.Img_now = m_btn_qc_daily.Img_bg;
			m_btn_qc_daily.IsMouse_on = false;
			RedrawWindow(m_btn_qc_daily.rect);
		}
	}


	//////////////////////////////////////////

	CView::OnMouseMove(nFlags, point);
}

void CYanuCamView::OnLButtonUp(UINT nFlags, CPoint point)
{
	BOOL mfalg=m_btn_breast.IsMouse_on;
	mfalg=m_btn_Thyro.IsMouse_on;
	mfalg=m_btn_joint.IsMouse_on;
	// TODO: Add your message handler code here and/or call default
	if(m_btn_pati.rect.PtInRect(point)) 
	{
		CPatientManager dlg;
		CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
		pFrame->ShowWindow(SW_HIDE);

		dlg.DoModal();

	}
	//////////////////////////////////////////
	if(m_btn_Refresh.rect.PtInRect(point)) 
	{
			RedrawDB();
	}
	//////////////////////////////////////////

	if(m_btn_Add.rect.PtInRect(point)) 
	{
		CNewPatient dlg;
 		if (dlg.DoModal()==IDOK)
 		{
			RedrawDB();
 		}


	}
	//////////////////////////////////////////

	//qc button
	if(m_btn_qc.rect.PtInRect(point)) 
	{
		CQC dlg;

		CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
		pFrame->ShowWindow(SW_HIDE);
		dlg.DoModal();
	}
	//daily check
	if(m_btn_qc_daily.rect.PtInRect(point)) 
	{
		CQCDaily dlg;

		CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
		pFrame->ShowWindow(SW_HIDE);
		dlg.DoModal();
	}



	if(m_btn_Delete.rect.PtInRect(point)) 
	{
		

		if (m_id!="")
		{
			int m_ck=MessageBox("Do you really want to delete information and all images of patient?", "Confirmation", 
				MB_ICONWARNING|MB_OKCANCEL);
			
			if (m_ck==1)
			{
			


				CString timesystem1=ReturnTimesys(m_id,m_study);



	
			/*************Delete Dirtory-START************************
			**************************************/
			CString m_id1=m_id;
			CString m_studyname1=m_study;	

			//remove file from hard disk
			


			if (m_studyname1=="Thyroid Study")
			{
				m_studyname1="Thyroid_std";
			}

			if (m_studyname1=="Breast Study")
			{
				m_studyname1="Breast_std";
			}
			if (m_studyname1=="Joint Study")
			{
				m_studyname1="Joint_std";
			}


			CString dir2;

			FILE *f;
			f=fopen("DBDir.txt","r");
			char buf;
			while(!feof(f))
			{

				fscanf(f,"%c",&buf);
				if(feof(f))break;
				dir2=dir2+buf;

			}

			fclose(f);


			dir2=dir2+'\\' +m_id1+'\\' +m_studyname1;

			//RemoveDir(dir2);

		/*************Delete Dirtory-END************************
		**************************************/




				//open database
				/**start*********************************************************************/	
				OpenDB();
				/**end*********************************************************************/





				CDatabase db;
				CRecordset rs(&db);

				CString query;
				db.OpenEx(_T("DSN=TESTDB"));
				query.Format("DELETE FROM PatientList WHERE timesystem1='%s'",timesystem1);

				db.ExecuteSQL(query);

				rs.Close();
				db.Close();

				RedrawDB();
				UpdateData(FALSE);	


			}
		}

		
	}


	//////////////////////////////////////////


	if(m_btn_Edit.rect.PtInRect(point)) 
	{
		if (m_id!="")
		{
			CString m_sex=ReturnSex(m_id);
			


			FILE *f;
			f=fopen(_T("CorrectInfor.txt"),"w");
			fprintf(f,"%s\n",m_id);
			fprintf(f,"%s\n",m_name);
			fprintf(f,"%s\n",m_study);			
			fprintf(f,"%s\n",m_dob);
			fprintf(f,"%s\n",m_studydate);
			//fprintf(f,"%s\n",strdate);
			fprintf(f,"%s\n",m_sex);
			fprintf(f,"%s\n",m_series);
			fclose(f);

			CCorrectPatientInfor dlg;

			if (dlg.DoModal()==IDOK)
			{
				RedrawDB();

			}


		}
		
	}
	//////////////////////////////////////////

	if(m_btn_Search.rect.PtInRect(point)) 
	{
		//search function in here
		UpdateData(TRUE);
		int index=Combo_StudyName.GetCurSel();
		CString id_str;
		id_edit_ctrl.GetWindowText(id_str);
		
		//search :4 cases
		SearchPatientbtn(index,id_str);
	}		


	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////study

	if(m_btn_Thyro.rect.PtInRect(point)) 
	{
		if (m_id!="")
		{
			if (Thyro_Flg)
			{
			

				FILE *f;

				CThyroidStd dlg;

				f=fopen(_T("PatientInfor.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);
				fprintf(f,"%s\n",m_studydate);
				fprintf(f,"%s\n",m_series);		
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_dblocal);

				fclose(f);

				CString m_sex=ReturnSex(m_id);
				f=fopen(_T("PatientInfor1.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);			
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_studydate);
				//fprintf(f,"%s\n",strdate);
				fprintf(f,"%s\n",m_sex);
				fprintf(f,"%s\n",m_series);
				fclose(f);



				CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
				pFrame->ShowWindow(SW_HIDE);

				//reset some file
				//ResetFile("SeriesInforTabStt.txt");
				//ResetFile("Radiopharm.txt");
				//ResetFile("CamParaStt.txt");
				//ResetFile("UniformFlg.txt");
				//ResetFile("StopDet1.txt");
				//ResetFile("StopDet2.txt");
				//ResetFile("StopAllInfor.txt");	
// 				ResetFile("ViewDet1.txt");
// 				ResetFile("ViewDet2.txt");
				//ResetFile("AnalyzerInf.txt");
				//ResetFile("EnergyWnd.txt");
				//ResetFile("SelectedRow.txt");
				//ResetFile("ReceivedMethod.txt");
				ResetFile("ImgSign.txt");
				
				//check and create new folder to store image
				CString dir2;

				f=fopen("DBDir.txt","r");
				char buf;
				while(!feof(f))
				{

					fscanf(f,"%c",&buf);
					if(feof(f))break;
					dir2=dir2+buf;

				}

				fclose(f);

				dir2=dir2+'\\' +m_id;

				if (GetFileAttributes(dir2) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dir2,NULL);
				}
			
				//create folder to store image depends study
				CString dirimg1;

				dirimg1=dir2+'\\'+"Thyroid_std";

				if (GetFileAttributes(dirimg1) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dirimg1,NULL);
				}
				

				//folder to store image			

				f=fopen("ImageDir.txt","wb");
				fprintf(f,"%s\n",dirimg1);	
				fclose(f);


				

				dlg.DoModal();

				Thyro_Flg=TRUE;
			}
			else MessageBox(_T("You must choose same Workflow study!"),"Notification",	MB_ICONINFORMATION | MB_OK);
			
		}

		else MessageBox(_T("You must first select patient!"),"Information",	MB_ICONINFORMATION | MB_OK);


	}
	//////////////////////////////////////////


	if(m_btn_breast.rect.PtInRect(point)) 
	{

// 		short m=500;
// 
// 		unsigned char c1=m& 0xff;
// 		unsigned char c2=(m >> 8) & 0xff;	
// 
// 		short m2=c1+c2*256;


		if (m_id!="")
		{
			if (Breast_Flg)
			{
				FILE *f;

				CBreastStd dlg;

				f=fopen(_T("PatientInfor.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);
				fprintf(f,"%s\n",m_studydate);
				fprintf(f,"%s\n",m_series);		
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_dblocal);

				fclose(f);

				CString m_sex=ReturnSex(m_id);
				f=fopen(_T("PatientInfor1.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);			
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_studydate);
				//fprintf(f,"%s\n",strdate);
				fprintf(f,"%s\n",m_sex);
				fprintf(f,"%s\n",m_series);
				fclose(f);



				CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
				pFrame->ShowWindow(SW_HIDE);

				//dlg.SetWindowText("aaaa");
				//reset some file
				//ResetFile("SeriesInforTabStt.txt");
				//ResetFile("Radiopharm.txt");
				//ResetFile("CamParaStt.txt");
				//ResetFile("UniformFlg.txt");
				//ResetFile("StopDet1.txt");
				//ResetFile("StopDet2.txt");
				//ResetFile("StopAllInfor.txt");	
// 				ResetFile("ViewDet1.txt");
// 				ResetFile("ViewDet2.txt");
				//ResetFile("AnalyzerInf.txt");
				//ResetFile("EnergyWnd.txt");
				//ResetFile("SelectedRow.txt");
				//ResetFile("ReceivedMethod.txt");
				ResetFile("ImgSign.txt");


				//check and create new folder to store image
				CString dir2;
				
				f=fopen("DBDir.txt","r");
				char buf;
				while(!feof(f))
				{

					fscanf(f,"%c",&buf);
					if(feof(f))break;
					dir2=dir2+buf;

				}

				fclose(f);

				dir2=dir2+'\\' +m_id;

				if (GetFileAttributes(dir2) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dir2,NULL);
				}

				//folder to store image	

				//create folder to store image depends study
				CString dirimg1;

				dirimg1=dir2+'\\'+"Breast_std";

				if (GetFileAttributes(dirimg1) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dirimg1,NULL);
				}


				//folder to store image			

				f=fopen("ImageDir.txt","wb");
				fprintf(f,"%s\n",dirimg1);	
				fclose(f);

			

				dlg.DoModal();
				
				Breast_Flg=TRUE;
			}
			else MessageBox(_T("You must choose same Workflow study!"),"Notification",	MB_ICONINFORMATION | MB_OK);

			
		}

		else MessageBox(_T("You must first select patient!"),"Information",	MB_ICONINFORMATION | MB_OK);

		
	}
	//////////////////////////////////////////

	if(m_btn_joint .rect.PtInRect(point)) 
	{
		if (m_id!="")
		{
			if (Joint_Flg)
			{
				FILE *f;

				CJointStd dlg;

				f=fopen(_T("PatientInfor.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);
				fprintf(f,"%s\n",m_studydate);
				fprintf(f,"%s\n",m_series);		
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_dblocal);

				fclose(f);

				CString m_sex=ReturnSex(m_id);
				f=fopen(_T("PatientInfor1.txt"),"w");
				fprintf(f,"%s\n",m_id);
				fprintf(f,"%s\n",m_name);
				fprintf(f,"%s\n",m_study);			
				fprintf(f,"%s\n",m_dob);
				fprintf(f,"%s\n",m_studydate);
				//fprintf(f,"%s\n",strdate);
				fprintf(f,"%s\n",m_sex);
				fprintf(f,"%s\n",m_series);
				fclose(f);



				CMainFrame *pFrame = (CMainFrame*)AfxGetMainWnd();
				pFrame->ShowWindow(SW_HIDE);

				//dlg.SetWindowText("aaaa");
				//reset some file
				//ResetFile("SeriesInforTabStt.txt");
				//ResetFile("Radiopharm.txt");
				//ResetFile("CamParaStt.txt");
				//ResetFile("UniformFlg.txt");
				//ResetFile("StopDet1.txt");
				//ResetFile("StopDet2.txt");
			//	ResetFile("StopAllInfor.txt");	
// 				ResetFile("ViewDet1.txt");
// 				ResetFile("ViewDet2.txt");
				//ResetFile("AnalyzerInf.txt");
				//ResetFile("EnergyWnd.txt");
				//ResetFile("SelectedRow.txt");
				//ResetFile("ReceivedMethod.txt");
				ResetFile("ImgSign.txt");

				//check and create new folder to store image
				CString dir2;

				f=fopen("DBDir.txt","r");
				char buf;
				while(!feof(f))
				{

					fscanf(f,"%c",&buf);
					if(feof(f))break;
					dir2=dir2+buf;

				}

				fclose(f);

				dir2=dir2+'\\' +m_id;

				if (GetFileAttributes(dir2) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dir2,NULL);
				}

				CString dirimg1;

				dirimg1=dir2+'\\'+"Joint_std";

				if (GetFileAttributes(dirimg1) == INVALID_FILE_ATTRIBUTES)
				{
					CreateDirectory(dirimg1,NULL);
				}


				//folder to store image			

				f=fopen("ImageDir.txt","wb");
				fprintf(f,"%s\n",dirimg1);	
				fclose(f);




				dlg.DoModal();

				Joint_Flg=TRUE;
			}
			else MessageBox(_T("You must choose same Workflow study!"),"Notification",	MB_ICONINFORMATION | MB_OK);
		
		}

		else MessageBox(_T("You must first select patient!"),"Information",	MB_ICONINFORMATION | MB_OK);

	}		
	CView::OnLButtonUp(nFlags, point);
}




BOOL CYanuCamView::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)
{
	// TODO: Add your specialized code here and/or call the base class
	CRect Listbox=CRect(0,55,1139-214, 643);
	int disList=(Listbox.right-Listbox.left)/7;


	m_SkinList.Create( WS_CHILD|WS_VISIBLE|WS_BORDER|LVS_REPORT,Listbox,pParentWnd,ID_LIST);
	m_SkinList.m_SkinHeaderCtrl.SubclassWindow(m_SkinList.GetHeaderCtrl()->m_hWnd);


	m_SkinList.Init();


	m_SkinList.SetBkColor(RGB(255,255,255));
	m_SkinList.SetTextColor(RGB(42,42,42));


	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfHeight = 15;
	//lf.lfWeight = FW_BOLD;
	strcpy(lf.lfFaceName, _T("Arial"));
	font.CreateFontIndirect(&lf);
	//m_SkinList.SetFont(&font, TRUE);
	//m_SkinList.InsertColumn(0, "BLANK", LVCFMT_LEFT, 0);
	m_SkinList.InsertColumn(0, "PATIENT ID", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(1, "PATIENT NAME", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(2, "STUDY NAME", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(3, "STUDY DATE", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(4, "SERIES", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(5, "DATABASE LOCAL", LVCFMT_LEFT, disList);
	m_SkinList.InsertColumn(6,"DATE OF BIRTH",LVCFMT_LEFT,disList);

	m_SkinList.SetRedraw(FALSE);


	RedrawDB();

	m_SkinList.SetRedraw(TRUE);

	ListView_SetExtendedListViewStyle(m_SkinList.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);

	Thyro_Flg=FALSE;
	Breast_Flg=FALSE;
	Joint_Flg=FALSE;


	return CView::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}

//show patient
void CYanuCamView::RedrawDB()
{

	/*UpdateData(TRUE);*/
	int nodb=ReNoDB();
	CString *name1,*id1,*date1,*series1,*study1,*id3,*study3,*dob1;
	name1=new CString[nodb];
	id1=new CString[nodb];
	id3=new CString[nodb];
	series1=new CString[nodb];
	study1=new CString[nodb];
	study3=new CString[nodb];
	date1=new CString[nodb];
	dob1=new CString[nodb];

	//open database

	//read database directory

	/***********start opening *************************************************************/

	OpenDB();
	/*************ending openning***********************************************************/

	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));

	try
	{
		rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
	}

	m_SkinList.DeleteAllItems();
	int count1=0;
	while(rs.IsEOF()==FALSE)
	{
		CString PatientName,PatientID,StudyName,StudyDate,Series,DBlocal,dob;
		rs.GetFieldValue("PatientName1",PatientName);
		rs.GetFieldValue("PatientID1",PatientID);
		rs.GetFieldValue("Study1",StudyName);
		rs.GetFieldValue("Date1",StudyDate);	
		rs.GetFieldValue("Series1",Series);
		rs.GetFieldValue("Database1",DBlocal);
		rs.GetFieldValue("dob1",dob);


		name1[count1]=PatientName;
		id1[count1]=PatientID;
		id3[count1]=PatientID;
		series1[count1]=Series;
		study1[count1]=StudyName;
		study3[count1]=StudyName;
		date1[count1]=StudyDate;
		dob1[count1]=dob;
		count1++;

		rs.MoveNext();  
	}

	rs.Close();
	db.Close();

	CString *id2,*study2;
	id2=new CString[nodb];//variable for saving id, when reduce
	study2=new CString[nodb];


	CString strid,strstudy;
	for (int i=0;i<count1-1;i++)
	{
		strid=id1[i];
		strstudy=study1[i];
		for(int j=i+1;j<count1;j++)
		{
			if ((strid==id1[j])&&(strstudy==study1[j])) 
			{
				id1[j]="";
				study1[j]="";
			}		
		}

	}


	//saving id to  new array
	int count2=0;

	for (int i=0;i<count1;i++)
	{
		if (StrCmp(id1[i],"")!=0)
		{
			id2[count2]=id1[i];
			study2[count2]=study1[i];
			count2++;
		}
	}

	int *countid;  //variable for counting how many times
	countid=new int[count2];
	for(int i=0;i<count2;i++) countid[i]=0;

	for (int i=0;i<count2;i++)
	{
		for (int j=0;j<count1;j++)
		{
			if (StrCmp(id2[i],id3[j])==0)	
				countid[i]++;

		}
	}

	//draw id
	for(int i=0;i<count2;i++)
	{

		CString m_name1,m_id1,m_seres1,m_db1,m_date1,m_studyname1,m_dob1;
		m_id1=id2[i];
		m_name1=ReNameFromID(m_id1);
		m_studyname1=study2[i];
		m_seres1=ReSeriesMax(m_id1,m_studyname1,id3,series1,study3,count1,count1);
		m_date1=ReDate(m_id1,m_seres1,m_studyname1,id3,date1,series1,study3,count1);
		m_dob1=ReDate(m_id1,m_seres1,m_studyname1,id3,dob1,series1,study3,count1);
		m_db1="Database Local";
		WCHAR wsBufffer[50];

		char Name2[50];
		int temp_length=MultiByteToWideChar(CP_UTF8,0,m_name1,-1,wsBufffer,50);
	//	WideCharToMultiByte(CP_ACP,0,wsBufffer,-1,Name2,50,NULL,NULL);
		//sprintf_s(Name2,"%s",&wsBufffer);
		//wsBufffer=Name2;
		m_name=wsBufffer;
//		USES_CONVERSION;
//		printf()
		//Name2=W2A(wsBufffer);
		m_SkinList.InsertItem(0,m_id1);
		m_SkinList.SetItemText(0,1,_T(m_name1));
		m_SkinList.SetItemText(0,2,m_studyname1);
		m_SkinList.SetItemText(0,3,m_date1);
		m_SkinList.SetItemText(0,4,m_seres1);
		m_SkinList.SetItemText(0,5,m_db1);
		m_SkinList.SetItemText(0,6,m_dob1);


	}

	//UpdateData(FALSE);
	delete []name1;
	delete []id1;
	delete []series1;
	delete []study1;
	delete []study3;
	delete []id2;
	delete []study2;
	delete []countid;
	delete []dob1;


}

int CYanuCamView::ReNoDB()
{
	int nodb=0;

	//open database
	/**start*********************************************************************/	
	OpenDB();	

	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while(rs.IsEOF()==FALSE)
	{
		nodb++;
		rs.MoveNext();  
	}


	rs.Close();
	db.Close();
	return nodb;
}
CString CYanuCamView::ReNameFromID(CString id1)
{
	CString name;

	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString id2;
		rs.GetFieldValue("PatientID1",id2);
		if (StrCmp(id1,id2)==0)
		{
			rs.GetFieldValue("PatientName1",name);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	return  name;
}

CString CYanuCamView::ReSeriesMax(CString idinp,CString studyinp,CString *id1,CString *se1, CString *study,int countid, int count)
{
	CString series;
	CString *se;
	se=new CString[countid];	


	int count1=0;
	for (int i=0;i<count;i++)
	{
		if ((StrCmp(idinp,id1[i])==0)&&(StrCmp(studyinp,study[i])==0))
		{
			se[count1]=se1[i];
			count1++;
		}

	}


	int *se2;
	se2=new int[count1];
	for (int i=0;i<count1;i++) se2[i]=0;

	for (int i=0;i<count1;i++)  se2[i]=atoi(se[i]);
	int max=0;

	for (int i=0;i<count1;i++)
	{
		if (se2[i]>max) max=se2[i];
	}


	/*itoa(max,series,10);*/
	series.Format(_T("%d"),max);

	return series;
	delete []se2;
	delete []se;
}

CString CYanuCamView::ReDate(CString idinp,CString seinp,CString studyinp,CString *id1,CString *date1,CString *series,CString *study,int count)
{
	CString date2;

	for (int i=0;i<count;i++)
	{
		if((StrCmp(idinp,id1[i])==0)&&(StrCmp(seinp,series[i])==0)&&(StrCmp(studyinp,study[i])==0)) date2=date1[i];
	}

	return date2;
}

void CYanuCamView::OnLvnItemchangedList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}

void CYanuCamView::OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItem = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	NM_LISTVIEW *pNMList = (NM_LISTVIEW*)pNMHDR;
	int itemindex= pNMList->iItem;

	if (itemindex!=-1)
	{
		m_id=m_SkinList.GetItemText(itemindex,0);
		m_name=m_SkinList.GetItemText(itemindex,1);
		m_study=m_SkinList.GetItemText(itemindex,2);
		m_studydate=m_SkinList.GetItemText(itemindex,3);
		m_series=m_SkinList.GetItemText(itemindex,4);
		m_dblocal=m_SkinList.GetItemText(itemindex,5);
		m_dob=m_SkinList.GetItemText(itemindex,6);

		//compare to visible and invisible button when choosing patienr for scan
		if (StrCmp(m_study,"Thyroid Study")==0)
		{
			Thyro_Flg=TRUE;
			Breast_Flg=FALSE;
			Joint_Flg=FALSE;
		}
		if (StrCmp(m_study,"Breast Study")==0)
		{
			Thyro_Flg=FALSE;
			Breast_Flg=TRUE;
			Joint_Flg=FALSE;
		}
		if (StrCmp(m_study,"Joint Study")==0)
		{
			Thyro_Flg=FALSE;
			Breast_Flg=FALSE;
			Joint_Flg=TRUE;
		}
	}

	*pResult = 0;
}

void CYanuCamView::OnNMRClickList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItem = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	NM_LISTVIEW *pNMList = (NM_LISTVIEW*)pNMHDR;
	int itemindex= pNMList->iItem;

	if (itemindex!=-1)
	{
		m_id=m_SkinList.GetItemText(itemindex,0);
		m_name=m_SkinList.GetItemText(itemindex,1);
		m_study=m_SkinList.GetItemText(itemindex,2);
		m_studydate=m_SkinList.GetItemText(itemindex,3);
		m_series=m_SkinList.GetItemText(itemindex,4);
		m_dblocal=m_SkinList.GetItemText(itemindex,5);
		m_dob=m_SkinList.GetItemText(itemindex,6);
	}



	*pResult = 0;
}

void CYanuCamView::OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	/*LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE>(pNMHDR);*/
/*
LPNMITEMACTIVATE pNMItem = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here

	NM_LISTVIEW *pNMList = (NM_LISTVIEW*)pNMHDR;
	int itemindex= pNMList->iItem;
	// TODO: Add your control notification handler code here

	if (itemindex!=-1)
	{
		m_id=m_SkinList.GetItemText(itemindex,0);
		m_name=m_SkinList.GetItemText(itemindex,1);
		m_study=m_SkinList.GetItemText(itemindex,2);
		m_studydate=m_SkinList.GetItemText(itemindex,3);
		m_series=m_SkinList.GetItemText(itemindex,4);
		m_dblocal=m_SkinList.GetItemText(itemindex,5);
		m_dob=m_SkinList.GetItemText(itemindex,6);

	}	

	if (m_id!="")
	{
		CFlexDis dlg;
		ShowWindow(SW_MINIMIZE);
		dlg.DoModal();
	}

	else MessageBox(_T("You must first select patient!"),"Information",	MB_ICONINFORMATION | MB_OK);
*/
	*pResult = 0;
}

int CYanuCamView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	//create combo box of study name
	m_Font.CreatePointFont(110, _T("Arial"));
	Combo_StudyName.Create(CBS_DROPDOWNLIST|  WS_VSCROLL | WS_TABSTOP|WS_VISIBLE|WS_CHILD,CRect(0,0,0,0),this,3000);
	Combo_StudyName.SetFont(&m_Font);

	Combo_StudyName.SetDroppedWidth(5);
	Combo_StudyName.AddString(_T("None"));
 	Combo_StudyName.AddString(_T("Thyroid Study"));
 	Combo_StudyName.AddString(_T("Breast Study"));
 	Combo_StudyName.AddString(_T("Joint Study"));
 	Combo_StudyName.SetCurSel(0);

	//timectrl_stddate.Create(WS_VISIBLE|WS_CHILD,CRect(0,0,0,0),this,3001);

	//timectrl_stddate.SetFont(&m_Font);
	id_edit_ctrl.Create( WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER,CRect(0,0,0,0),this,3001);
	id_edit_ctrl.SetFont(&m_Font);
	
	
	return 0;
}

void CYanuCamView::SearchPatientbtn(int index,CString str)
{
	//4 cases
	CString CStrStdyName;

	if (index==0&&str=="")
	{
		//dont change anything
		RedrawDB();
	}

	//search by Study Name
	if (index>0&&str=="")
	{
		CStrStdyName=ReturnStudyName(index);

		/**start*********************************************************************/	
		OpenDB();

		/**end*********************************************************************/


		CDatabase db;
		CRecordset rs(&db);

		db.OpenEx(_T("DSN=TESTDB"));

		try
		{
			rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
		}
		catch (CMemoryException* e)
		{
			e->ReportError();
		}


		m_SkinList.DeleteAllItems();

		
		while(rs.IsEOF()==FALSE)
		{
			CString PatientName,PatientID,StudyName,StudyDate,Series,DBlocal,dob;
			
			rs.GetFieldValue("PatientName1",PatientName);
			rs.GetFieldValue("PatientID1",PatientID);
			rs.GetFieldValue("Study1",StudyName);
			rs.GetFieldValue("Date1",StudyDate);	
			rs.GetFieldValue("Series1",Series);
			rs.GetFieldValue("Database1",DBlocal);
			rs.GetFieldValue("dob1",dob);

			if (StrCmp(CStrStdyName,StudyName)==0)
			{
				m_SkinList.InsertItem(0,PatientID);
				m_SkinList.SetItemText(0,1,PatientName);
				m_SkinList.SetItemText(0,2,StudyName);
				m_SkinList.SetItemText(0,3,StudyDate);
				m_SkinList.SetItemText(0,4,Series);
				m_SkinList.SetItemText(0,5,DBlocal);
				m_SkinList.SetItemText(0,6,dob);

			}

			rs.MoveNext();

		}
		
		rs.Close();
		db.Close();


	}


	//searching by only ID

	if (index==0&&str>"")
	{
		/**start*********************************************************************/	
		OpenDB();
		/**end*********************************************************************/


		CDatabase db;
		CRecordset rs(&db);

		db.OpenEx(_T("DSN=TESTDB"));

		try
		{
			rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
		}
		catch (CMemoryException* e)
		{
			e->ReportError();
		}

		m_SkinList.DeleteAllItems();

		while(rs.IsEOF()==FALSE)
		{
			CString PatientName,PatientID,StudyName,StudyDate,Series,DBlocal,dob;

			rs.GetFieldValue("PatientName1",PatientName);
			rs.GetFieldValue("PatientID1",PatientID);
			rs.GetFieldValue("Study1",StudyName);
			rs.GetFieldValue("Date1",StudyDate);	
			rs.GetFieldValue("Series1",Series);
			rs.GetFieldValue("Database1",DBlocal);
			rs.GetFieldValue("dob1",dob);

			if (StrCmp(str,StudyDate)==0)
			{
				m_SkinList.InsertItem(0,PatientID);
				m_SkinList.SetItemText(0,1,PatientName);
				m_SkinList.SetItemText(0,2,StudyName);
				m_SkinList.SetItemText(0,3,StudyDate);
				m_SkinList.SetItemText(0,4,Series);
				m_SkinList.SetItemText(0,5,DBlocal);
				m_SkinList.SetItemText(0,6,dob);

			}

			rs.MoveNext();

		}

		rs.Close();
		db.Close();
	}

	//searching by Study name and ID
	if (index>0&&str>"")
	{
		CStrStdyName=ReturnStudyName(index);

		/**start*********************************************************************/	
		OpenDB();

		/**end*********************************************************************/

		CDatabase db;
		CRecordset rs(&db);

		db.OpenEx(_T("DSN=TESTDB"));

		try
		{
			rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");
		}
		catch (CMemoryException* e)
		{
			e->ReportError();
		}

		m_SkinList.DeleteAllItems();



		while(rs.IsEOF()==FALSE)
		{
			CString PatientName,PatientID,StudyName,StudyDate,Series,DBlocal,dob;

			rs.GetFieldValue("PatientName1",PatientName);
			rs.GetFieldValue("PatientID1",PatientID);
			rs.GetFieldValue("Study1",StudyName);
			rs.GetFieldValue("Date1",StudyDate);	
			rs.GetFieldValue("Series1",Series);
			rs.GetFieldValue("Database1",DBlocal);
			rs.GetFieldValue("dob1",dob);

			if ((StrCmp(str,StudyDate)==0)&&(StrCmp(CStrStdyName,StudyName)==0))
			{
				m_SkinList.InsertItem(0,PatientID);
				m_SkinList.SetItemText(0,1,PatientName);
				m_SkinList.SetItemText(0,2,StudyName);
				m_SkinList.SetItemText(0,3,StudyDate);
				m_SkinList.SetItemText(0,4,Series);
				m_SkinList.SetItemText(0,5,DBlocal);
				m_SkinList.SetItemText(0,6,dob);

			}

			rs.MoveNext();

		}

		rs.Close();
		db.Close();


	}
}

CString CYanuCamView::ReturnStudyName(int m_number)
{
	CString namestdy;

	switch(m_number)
	{
	case 1:
		namestdy="Thyroid Study";
		break;
	case 2:
		namestdy="Breast Study";
		break;
	case 3:
		namestdy="Joint Study";
		break;

	}

	return namestdy;
}


CString CYanuCamView::ReturnSex(CString id1)
{
	CString name;

	//open database
	/**start*********************************************************************/	
	OpenDB();

	/**end*********************************************************************/


	CDatabase db;
	CRecordset rs(&db);
	db.OpenEx(_T("DSN=TESTDB"));
	rs.Open(CRecordset::dynaset,"SELECT * FROM PatientList");

	while (rs.IsEOF()==FALSE)
	{
		CString id2;
		rs.GetFieldValue("PatientID1",id2);
		if (StrCmp(id1,id2)==0)
		{
			rs.GetFieldValue("sex1",name);

		}

		rs.MoveNext();
	}

	rs.Close();
	db.Close();

	return  name;
}
void CYanuCamView::ResetFile(CString FileName)
{
	FILE *f;
	f=fopen(FileName,"w");
	fclose(f);
}

void CYanuCamView::RemoveDir(CString strPath)
{
	CFileFind searchFile;
	CString strFile;
	BOOL bRet;

	//if(_taccess(strPath,00) != 0)
	//return;
	strFile = strPath + "\\*.*";
	bRet = searchFile.FindFile(strFile);
	while(bRet)
	{
		bRet = searchFile.FindNextFile();
		if(searchFile.IsDots())
			continue;
		if(searchFile.IsDirectory())
			RemoveDir(searchFile.GetFilePath());
		else
			DeleteFile(searchFile.GetFilePath());
	}

	//delete folder
	rmdir(strPath);


}
