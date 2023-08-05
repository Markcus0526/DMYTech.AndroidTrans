// ProgressDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "ProgressDlg.h"
#include "Global.h"
#include "afxdialogex.h"


// CProgressDlg dialog
UINT ProgressProcessThread(LPVOID lParam);
IMPLEMENT_DYNAMIC(CProgressDlg, CImgDialogBase)

CProgressDlg::CProgressDlg(LPTSTR title, LPTSTR smallTitle,CWnd* pParent /*=NULL*/)
	//: CDialogEx(CProgressDlg::IDD, pParent)
	: CImgDialogBase(CProgressDlg::IDD
	, IDB_BACKPROGRESS
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_nMaxProgressValue = 100;
	m_FirstTitle = title;
	m_smallTitle = smallTitle;
	m_pProcessThread = NULL;
	m_bHalfPercent = FALSE;
}

CProgressDlg::~CProgressDlg()
{
}

void CProgressDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CProgressDlg, CImgDialogBase)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
//	ON_WM_TIMER()
	ON_COMMAND(IDC_COPYPAGE_CANCELBUTTON, OnCancel)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CProgressDlg message handlers


BOOL CProgressDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	CRect rt_back;
	if (m_backBitmap.GetSafeHandle()== NULL)
	{
		graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
		GetWindowRect(&rt_back);
		CDC memdc;
		memdc.CreateCompatibleDC(pDC);
		m_backBitmap.CreateCompatibleBitmap(pDC, rt_back.Width(), rt_back.Height());
		memdc.SelectObject(&m_backBitmap);
		memdc.BitBlt(0,0, rt_back.Width(), rt_back.Height(),pDC,0,0,SRCCOPY);
	}
	else
	{
		GetWindowRect(&rt_back);
		CDC drawDC;
		drawDC.CreateCompatibleDC(pDC);
		drawDC.SelectObject(m_backBitmap);
		pDC->BitBlt(0,0,rt_back.Width(), rt_back.Height(), &drawDC, 0,0, SRCCOPY);
	}

	graphics.DrawImage(*m_imgIcon, 40, 50, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_btnCancel.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
	return CImgDialogBase::OnEraseBkgnd(pDC);
}


HBRUSH CProgressDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	// TODO:  Change any attributes of the DC here
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_COPYPAGE_CANCELBUTTON:
			m_btnCancel.SetCtlColor(m_btnCancel.GetDC());
		default:  
			break;  
		}  
	}
	// TODO:  Return a different brush if the default is not desired
	return NULL;
}

BOOL CProgressDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKPROGRESS, _T("PNG"));

	m_imgIcon = new CGdiPlusBitmapResource;
	m_imgIcon->Load(IDB_ICONTRANSFER, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;

	//SetProgressStart();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CProgressDlg::SetProgressStart()
{
	m_pProcessThread = AfxBeginThread(ProgressProcessThread, this);
	bstopthread = FALSE;
}

void CProgressDlg::SetMainControls(void)
{
	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	rcCtrl.left = CLIENT_MARGIN + TITLE_MARGIN*3;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH*15;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN*2;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;

	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_txtTitle.SetFont(16, L"Arial", RGB(220,220,220), TRUE, 1, RGB(0,0,0));
	m_txtTitle.SetWindowText(m_FirstTitle);

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

	rcCtrl.left = (rect.Width()-82)/2;
	rcCtrl.right = rcCtrl.left + 82;
	rcCtrl.top = rect.Height() -50;
	rcCtrl.bottom = rcCtrl.top + 30;
	m_btnCancel.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_CANCELBUTTON);
	m_btnCancel.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnCancel.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnCancel.SetButtonText(CString("Cancel"));

	m_progressCtrl.Create(WS_CHILD |WS_VISIBLE,CRect(30,120,430,130),this,IDC_PROGRESSBAR);//1
	m_progressCtrl.Open(IDR_PROGRESSBAR);

	DrawContents();

	//m_progress = new CProgressBar();
	//rcCtrl.top = 100;
	//rcCtrl.bottom = 120;
	//m_progress->Create(this,rcCtrl, IDC_PROGRESSBAR, WS_CHILD);
	//m_progress->ShowWindow(SW_SHOW);
}
void CProgressDlg::DrawContents(void)
{
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(140,50,275,68), this);
	m_title.SetFont(18, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(m_smallTitle);

	m_description.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(140,72,380,85), this);
	m_description.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_description.SetWindowText(L"Please do not disconnect either phone!");
	m_nPercent = 0;
	SetProgressMaxValue(100);
	SetProgressValue(0);

	DrawPercent(m_nPercent);
}

void CProgressDlg::SetProgressMaxValue(int value)
{
	m_nMaxProgressValue = value;
}

void CProgressDlg::SetProgressValue(int value)
{
	m_nCurrentValue = value;
}
//void CProgressDlg::OnTimer(UINT_PTR nIDEvent)
//{
//	// TODO: Add your message handler code here and/or call default
//	
//	CImgDialogBase::OnTimer(nIDEvent);
//}

void CProgressDlg::DrawPercent(int i_nValue)
{
	m_nCurrentValue = i_nValue;//m_bHalfPercent ? i_nValue/2 : i_nValue;
	if ( m_nCurrentValue<0 || m_nCurrentValue>m_nMaxProgressValue ) {
		return;
	}
	
	m_nPercent = m_nCurrentValue * 100 / m_nMaxProgressValue;
	m_progressCtrl.Seek(m_nPercent/2);

	CString strPercent;
	strPercent.Format(_T("%d %%"),m_nPercent);

	CRect rcCtrl;
	rcCtrl.left = 495;
	rcCtrl.right = rcCtrl.left + 31;
	rcCtrl.top = 120;
	rcCtrl.bottom = rcCtrl.top + 15;

	CClientDC dc(this);

	CDC memdc;
	memdc.CreateCompatibleDC(&dc);
	memdc.SelectObject(m_backBitmap);

	dc.BitBlt(rcCtrl.left,rcCtrl.top, rcCtrl.Width(), rcCtrl.Height(),&memdc, rcCtrl.left, rcCtrl.top, SRCCOPY);

	dc.SetTextColor(RGB(255,255,255));
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(strPercent, rcCtrl, DT_LEFT);
	// end 
}

void CProgressDlg::OnExitDlg()
{
	OnCancel();
}
UINT ProgressProcessThread(LPVOID lParam)
{
	CProgressDlg* pDlg; //= new CATFCommServerDlg();
	pDlg = (CProgressDlg*)lParam;
	while(1)
	{
		Sleep(100);
		//int percent = CGlobal::g_ProgressPercent;
		//if ( percent<0 || percent>=100 ) {
		//	break;
		//}

		//pDlg->DrawPercent(percent);
		/*
		//Please Set Variable when using Api functions
		//m_nPercent, m_nMaxProgressValue
		if(pDlg->m_nMaxProgressValue != 0)
		{
			pDlg->m_nCurrentValue +=2;
			//pDlg->m_nPercent = pDlg->m_nCurrentValue * 100 / pDlg->m_nMaxProgressValue;
			pDlg->m_nPercent = CGlobal::g_ProgressPercent * 100 / pDlg->m_nMaxProgressValue;
			pDlg->m_progressCtrl.Seek(50/(100/2)*(pDlg->m_nPercent/2));
			int percent = pDlg->m_nPercent*100/100;
			pDlg->DrawPercent((int)percent);
			if(pDlg->m_nPercent >= 100)
			{
				pDlg->OnExitDlg();
				pDlg->bstopthread = TRUE;
			}
		}
		if(pDlg->bstopthread)
		{
			//	AfxEndThread(pDlg->m_pVideoThread->m_nThreadID);
			break;
		}*/
	}

	return 0;
}

void CProgressDlg::OnDestroy()
{
	CImgDialogBase::OnDestroy();

	bstopthread = TRUE;
	if (m_pProcessThread)
	{
		m_pProcessThread->SuspendThread();
		Sleep(100);
	}
	// TODO: Add your message handler code here
}
