// EraseProcess.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "EraseProcess.h"
#include "afxdialogex.h"
#include "EraseFactory.h"
#include "ErasePage.h"

// CEraseProcess dialog

IMPLEMENT_DYNAMIC(CEraseProcess, CImgDialogBase)

CEraseProcess::CEraseProcess(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CEraseProcess::IDD, pParent)
	: CImgDialogBase(CEraseProcess::IDD
	, IDB_BACKERASEPROCESS
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_pParent = (CErasePage *) pParent;

	m_textfont.CreateFont(
		18,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_BOLD,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_fnItem.CreateFont(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL, // FW_BOLD               // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_fnDesc.CreateFont(
		15,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL, // FW_BOLD               // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename



	m_string_bigfont.CreateFont(
		18,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_BOLD,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_percentfont.CreateFont(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		NULL);                 // lpszFacename

//	m_pProcessThread = NULL;
}

CEraseProcess::~CEraseProcess()
{
}

void CEraseProcess::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CEraseProcess, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, cancel)
	ON_COMMAND(IDC_ERASEPAGE_CANCEL, cancel)
END_MESSAGE_MAP()


// CEraseProcess message handlers


BOOL CEraseProcess::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKERASEPROCESS, _T("PNG"));


	m_checkImg = new CGdiPlusBitmapResource;
	m_checkImg->Load(IDB_CHKCHECK, _T("PNG"));


	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	//m_confirmdelete.SetFont(&m_textfont);
	// TODO:  Add extra initialization here
	//m_confirmdelete.MoveWindow(CRect(280,230,412,253));


	m_btnEraseCancel.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(443,390,525,420), this, IDC_ERASEPAGE_CANCEL);
	m_btnEraseCancel.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnEraseCancel.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnEraseCancel.SetButtonText(CString("Cancel"));

	rt_percent = CRect(493,341,550,360);

	rt_status[UI_ERASE_ITEM_APPS] = CRect(493,65,527,95);
	rt_status[UI_ERASE_ITEM_MUSICVIDEOS] = CRect(493,119,527,149);
	rt_status[UI_ERASE_ITEM_PHOTOS] = CRect(493,173,527,203);
	rt_status[UI_ERASE_ITEM_SYSTEM_DATA] = CRect(493,227,527,257);
	rt_status[UI_ERASE_ITEM_OTHERS] = CRect(493,281,527,311);

	for (int i=0; i<UI_ERASE_ITEMS_COUNT; i++)
	{
		//m_txtEraseStatus[i].Create(NULL, WS_CHILD|WS_VISIBLE, rt_status[i], this);
		//m_txtEraseStatus[i].SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
		//m_txtEraseStatus[i].SetWindowText(L"");
		bcheck_bitmap[i] = FALSE;
	}


	m_progressCtrl.Create(WS_CHILD |WS_VISIBLE,CRect(25,340,490,366),this,0);//1
	m_progressCtrl.Open(IDR_PROGRESSBAR);
	m_progressCtrl.Stop();

	m_validBackImg = FALSE;

	SetMainControls();

	m_txtPercent.Create(NULL, WS_CHILD|WS_VISIBLE, rt_percent, this);
	m_txtPercent.SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_txtPercent.SetWindowText(L"");

	//EraserStart();  // winthread start 
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CEraseProcess::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CImgDialogBase::OnPaint() for painting messages
	m_btnEraseCancel.Invalidate();

	DisplayInformation();

	for ( int i=0; i<UI_ERASE_ITEMS_COUNT; i++ )
	{
		if (bcheck_bitmap[i])
		{
			DrawCheckBitmap(i);
		}
	}
}


BOOL CEraseProcess::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	/*Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	m_btnEraseCancel.SetBkGnd(pDC);
	return CImgDialogBase::OnEraseBkgnd(pDC);*/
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

	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
}


HBRUSH CEraseProcess::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_ERASEPAGE_CANCEL:  
			m_btnEraseCancel.SetCtlColor(m_btnEraseCancel.GetDC());
			break;
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}

void CEraseProcess::DisplayInformation()
{
	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		

	// draw information part-1
	dc.SetTextColor(RGB(255,255,255));
	dc.SelectObject(&m_fnItem);

	CString szTmp;

	szTmp.LoadString(IDS_EPROCESS_ITEM_1);
	dc.DrawText(szTmp, &CRect(80, 55, 450, 105), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_ITEM_2);
	dc.DrawText(szTmp, &CRect(80, 110, 450, 160), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_ITEM_3);
	dc.DrawText(szTmp, &CRect(80, 165, 450, 210), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_ITEM_4);
	dc.DrawText(szTmp, &CRect(80, 218, 450, 270), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_ITEM_5);
	dc.DrawText(szTmp, &CRect(80, 266, 450, 320), DT_LEFT);


	dc.SelectObject(&m_fnDesc);

	szTmp.LoadString(IDS_EPROCESS_DESC_1);
	dc.DrawText(szTmp, &CRect(80, 72, 450, 122), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_DESC_2);
	dc.DrawText(szTmp, &CRect(80, 127, 450, 177), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_DESC_3);
	dc.DrawText(szTmp, &CRect(80, 182, 450, 232), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_DESC_4);
	dc.DrawText(szTmp, &CRect(80, 235, 450, 285), DT_LEFT);

	szTmp.LoadString(IDS_EPROCESS_DESC_5);
	dc.DrawText(szTmp, &CRect(80, 283, 480, 355), DT_LEFT);
	szTmp.LoadString(IDS_EPROCESS_DESC_5_1);
	dc.DrawText(szTmp, &CRect(80, 295, 360, 347), DT_LEFT);

	// end draw information part-1
}

void CEraseProcess::displayText(CString &i_szText, CRect &i_rect)
{
	CClientDC dc(this);

	CDC memdc;
	memdc.CreateCompatibleDC(&dc);
	memdc.SelectObject(m_backBitmap);

	dc.BitBlt(i_rect.left, i_rect.top, i_rect.Width(), i_rect.Height(), 
		&memdc, i_rect.left, i_rect.top, SRCCOPY);

	dc.SetTextColor(RGB(255,255,255));
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(i_szText, i_rect, DT_LEFT);
}

/*UINT EraserProcessThread(LPVOID lParam)
{
	CEraseProcess* pDlg; //= new CATFCommServerDlg();
	pDlg = (CEraseProcess*)lParam;
	while(1)
	{
		Sleep(30);
		if(pDlg->bstopthread)
		{
			//	AfxEndThread(pDlg->m_pVideoThread->m_nThreadID);
			break;
		}
		pDlg->ProgressStatus();
		//pDlg->OnBnClickedButton1();
	}

	return 0;
}*/

void CEraseProcess::OnDestroy()
{
	CImgDialogBase::OnDestroy();

	/*bstopthread = TRUE;
	if (m_pProcessThread)
	{
		m_pProcessThread->SuspendThread();
		Sleep(200);
	}*/
	// TODO: Add your message handler code here
}

/*void CEraseProcess::ProgressStatus()
{
	for (int i=0; i<5; i++)
	{
		int nIndex = (i+1)*20;

		drawStatus(i,nIndex);  // display percent string and Draw check bitmap

		Sleep(1000);
		drawStatus(i,100);
		bcheck_bitmap[i] = TRUE;
		DrawProgressBar(nIndex);

		CString str_percent;
		str_percent.Format(_T("%d"),nIndex);
		str_percent+= "%";
		m_txtPercent.SetWindowText(str_percent.GetBuffer());

		Sleep(600);

	}
	
	bstopthread = TRUE;
	OnCancel();
}*/


/*void CEraseProcess::EraserStart()
{
	m_pProcessThread = AfxBeginThread(EraserProcessThread, this);
	bstopthread = FALSE;
}*/


/*void CEraseProcess::Drawpercent(CString str_percent)
{
	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		
	dc.SelectObject(&m_percentfont);			
	dc.SetTextColor(RGB(255,255,255));
	
	CString str_tem;
	str_tem  = str_percent + _T("%");

	dc.DrawText(
		str_tem,
		&rt_percent,
		DT_LEFT);  //  draw text to current item rect: draw text date

}*/


void CEraseProcess::drawStatus (int i_nItem, int i_nProgress)
{
	int nTotalProgress = (i_nItem*100 + i_nProgress) / UI_ERASE_ITEMS_COUNT;
	DrawProgressBar(nTotalProgress);

	if ( i_nProgress == 100 ) {
		displayText(CString(""), rt_status[i_nItem]);
		DrawCheckBitmap(i_nItem);
	} else {
		CString szTmp;

		szTmp.Format(_T("%d%%"), i_nProgress);
		displayText(szTmp, rt_status[i_nItem]);
	}

	/*CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		
	dc.SelectObject(&m_textfont);			
	dc.SetTextColor(RGB(255,255,255));

	if (i_nProgress==100)
	{
		m_txtEraseStatus[i_nItem].ShowWindow(SW_HIDE);
		DrawCheckBitmap(i_nItem);
	}
	else
	{
		CString szTmp;

		szTmp.Format(_T("%d%%"), i_nProgress);
		m_txtEraseStatus[i_nItem].SetWindowText(szTmp.GetBuffer());
	}*/

	if ( i_nProgress==100 && i_nItem==UI_ERASE_ITEMS_COUNT-1 ) {
		ok();
	}
}

void CEraseProcess::ok()
{
	OnOK();

	m_pParent->onEraseProcessDlgReturned(IDOK);
}

void CEraseProcess::cancel()
{
	OnCancel();

	m_pParent->onEraseProcessDlgReturned(IDCANCEL);
}


void CEraseProcess::SetMainControls()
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
	m_txtTitle.SetWindowText(L"Permanently erase all data in phone's memory");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));
}

void CEraseProcess::DrawCheckBitmap(int nIndex)
{
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
	graphics.DrawImage(*m_checkImg, rt_status[nIndex].left, rt_status[nIndex].top, m_checkImg->GetWidth(), m_checkImg->GetHeight());
}

void CEraseProcess::DrawProgressBar(int npercent)
{
	int nseek_value = (int)(npercent*0.5);
	m_progressCtrl.Seek(nseek_value);// 50:max
	m_progressCtrl.RedrawWindow();
	m_progressCtrl.Stop();
}