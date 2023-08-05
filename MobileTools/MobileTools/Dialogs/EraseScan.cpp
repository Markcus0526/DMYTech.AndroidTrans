// EraseScan.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "EraseScan.h"
#include "afxdialogex.h"
#include "MessageDlg.h"

// CEraseScan dialog
UINT ProcessScanThread(LPVOID lParam);
IMPLEMENT_DYNAMIC(CEraseScan, CImgDialogBase)

CEraseScan::CEraseScan(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CEraseScan::IDD, pParent)
	: CImgDialogBase(CEraseScan::IDD
	, IDB_BACKERASESCAN
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_textfont.CreateFontW(
		18,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_stringfont.CreateFontW(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_string_bigfont.CreateFontW(
		18,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_percentfont.CreateFontW(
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

	m_pProcessThread = NULL;
}

CEraseScan::~CEraseScan()
{
}

void CEraseScan::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CEraseScan, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_ERASEPAGE_CANCEL, OnCancel)
END_MESSAGE_MAP()


// CEraseScan message handlers


BOOL CEraseScan::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKERASESCAN, _T("PNG"));


	m_checkImg = new CGdiPlusBitmapResource;
	m_checkImg->Load(IDB_CHKCHECK, _T("PNG"));


	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	//m_confirmdelete.SetFont(&m_textfont);
	// TODO:  Add extra initialization here
	//m_confirmdelete.MoveWindow(CRect(280,230,412,253));


	m_btnEraseCancel.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(443,390,525,420), this, IDC_ERASEPAGE_CANCEL);
	m_btnEraseCancel.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnEraseCancel.SetFont(16,L"Arial",RGB(255,255,255));
	m_btnEraseCancel.SetButtonText(CString("Cancel"));

	//m_btnEraseCancel.EnableButton(FALSE);

	rt_percent = CRect(493,341,580,360);

	rt_status[0] = CRect(493,65,527,95);
	rt_status[1] = CRect(493,119,527,149);
	rt_status[2] = CRect(493,173,527,203);
	rt_status[3] = CRect(493,227,527,257);
	rt_status[4] = CRect(493,281,527,311);



	SetMainControls();


	m_AnimateCtrl[0].Create(WS_CHILD | WS_VISIBLE,CRect(32,55,52,75),this,0);//1
	m_AnimateCtrl[1].Create(WS_CHILD | WS_VISIBLE,CRect(32,89,52,109),this,0);//2
	m_AnimateCtrl[2].Create(WS_CHILD | WS_VISIBLE,CRect(32,120,52,140),this,0);//3
	m_AnimateCtrl[3].Create(WS_CHILD | WS_VISIBLE,CRect(32,153,52,173),this,0);//4
	m_AnimateCtrl[4].Create(WS_CHILD | WS_VISIBLE,CRect(32,185,52,205),this,0);//5
	m_AnimateCtrl[5].Create(WS_CHILD | WS_VISIBLE,CRect(32,218,52,238),this,0);//6
	m_AnimateCtrl[6].Create(WS_CHILD | WS_VISIBLE,CRect(32,248,52,268),this,0);//7
	m_AnimateCtrl[7].Create(WS_CHILD | WS_VISIBLE,CRect(32,283,52,303),this,0);//8

	rt_animation[0] = CRect(32,57,52,77);
	rt_animation[1] = CRect(32,92,52,112);
	rt_animation[2] = CRect(32,121,52,141);
	rt_animation[3] = CRect(32,155,52,175);
	rt_animation[4] = CRect(32,187,52,207);
	rt_animation[5] = CRect(32,220,52,240);
	rt_animation[6] = CRect(32,250,52,270);
	rt_animation[7] = CRect(32,285,52,305);


	rt_recordcount[0] = CRect(440,56,520,69);
	rt_recordcount[1] = CRect(440,86,520,103);
	rt_recordcount[2] = CRect(440,120,520,135);
	rt_recordcount[3] = CRect(440,152,520,168);
	rt_recordcount[4] = CRect(440,183,520,198);
	rt_recordcount[5] = CRect(440,213,520,228);
	rt_recordcount[6] = CRect(440,243,520,258);
	rt_recordcount[7] = CRect(440,273,520,288);

	for (int i=0; i<8; i++)
	{
		m_AnimateCtrl[i].Open(IDR_PROGRESS);
		m_AnimateCtrl[i].ShowWindow(SW_HIDE);

		m_txtItem[i].Create(NULL, WS_CHILD|WS_VISIBLE, rt_recordcount[i], this);
		m_txtItem[i].SetFont(16, L"Arial", RGB(220,220,220), TRUE, 1, RGB(0,0,0));
		m_txtItem[i].SetWindowText(L"");

	}


	m_progressCtrl.Create(WS_CHILD |WS_VISIBLE,CRect(22,340,489,365),this,0);//1
	m_progressCtrl.Open(IDR_PROGRESSBAR);
	m_progressCtrl.Play(0,-1,-1);
	m_progressCtrl.Stop();

	m_txtPercent.Create(NULL, WS_CHILD|WS_VISIBLE, rt_percent, this);
	m_txtPercent.SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_txtPercent.SetWindowText(L"");

	EraserStart();  // winthread start
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CEraseScan::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	DisplayInformation();
	m_btnEraseCancel.Invalidate();
}


BOOL CEraseScan::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	m_btnEraseCancel.SetBkGnd(pDC);
	return CImgDialogBase::OnEraseBkgnd(pDC);
}


HBRUSH CEraseScan::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CEraseScan::OnDestroy()
{
	CImgDialogBase::OnDestroy();

	// TODO: Add your message handler code here
	bstopthread = TRUE;
	if (m_pProcessThread)
	{
		m_pProcessThread->SuspendThread();
		Sleep(200);
	}
}

void CEraseScan::DisplayInformation()
{

	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		

	dc.SetTextColor(RGB(255,255,255));

		// draw information part-1

	dc.SelectObject(&m_stringfont);			
	CString  str_tem;
	str_tem.LoadStringW(IDS_SCAN_E);

	dc.DrawText(
		str_tem,
		&CRect(84,56,241,301),
	DT_LEFT);  //  draw text to current item rect: draw text date
}

UINT ProcessScanThread(LPVOID lParam)
{
	CEraseScan* pDlg; //= new CATFCommServerDlg();
	pDlg = (CEraseScan*)lParam;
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
}

void CEraseScan::ProgressStatus()
{
	int nIndex = 0;
	CString  str_percent;

	CString  str_rcordnumtem[8]  = {_T("1 records"),_T("3 records"),_T("1 records"),_T("4 records"),_T("3 records"),_T("1 records"),_T("4 records"),_T("4 records")}; // tem_str;


	for (int i=0; i<7; i++)
	{
		int nIndex = (i+1)*12;

		m_AnimateCtrl[i].ShowWindow(SW_SHOW);
		m_AnimateCtrl[i].Play(0,-1,-1);
		Sleep(2000);

		DrawProgressBar(nIndex);

		//insert rcord count 
		// end record count
		m_AnimateCtrl[i].Close();

		InvalidateRect(rt_animation[i],TRUE);
		str_percent.Format(_T("%d"),nIndex);

		str_percent +="%";
		
		m_txtPercent.SetWindowTextW(str_percent.GetBuffer());
		m_txtItem[i].SetWindowTextW(str_rcordnumtem[i].GetBuffer());
	}

	m_AnimateCtrl[7].ShowWindow(SW_SHOW);
	m_AnimateCtrl[7].Play(0,-1,-1);

	Sleep(2000);
	nIndex = 100; // means percent 100%
	DrawProgressBar(nIndex);
	// insert record count ;

	// end
	m_AnimateCtrl[7].Close();
	InvalidateRect(rt_animation[7],TRUE);
	// 
	str_percent.Format(_T("%d"),nIndex);
	str_percent +="%";
	m_txtPercent.SetWindowTextW(str_percent.GetBuffer());
	m_txtItem[7].SetWindowTextW(str_rcordnumtem[7].GetBuffer());
	
	bstopthread = TRUE;

	CMessageDlg *msgDlg = new CMessageDlg(this, CString("Information"), CString("Scan Completed!"), 0);
	msgDlg->DoModal();
	OnCancel();
}


void CEraseScan::EraserStart()
{
	m_pProcessThread = AfxBeginThread(ProcessScanThread, this);
	bstopthread = FALSE;
}


void CEraseScan::Drawpercent(CString str_percent)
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

}



void CEraseScan::DrawStatus(int nIndex,int nStatuspercent)
{

	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		
	dc.SelectObject(&m_textfont);			
	dc.SetTextColor(RGB(255,255,255));

	InvalidateRect(CRect(rt_status[nIndex].left,rt_status[nIndex].top+33,rt_status[nIndex].right,rt_status[nIndex].bottom+33),TRUE);
	
	if (nStatuspercent==100)
	{

		Graphics graphics(dc.m_hDC);
		graphics.DrawImage(*m_checkImg, rt_status[nIndex].left, rt_status[nIndex].top, m_checkImg->GetWidth(), m_checkImg->GetHeight());
	}
	else
	{

		CString str_tem;
		str_tem.Format(_T("%d"),nStatuspercent);
		str_tem  = str_tem + _T("%");

		dc.DrawText(
			str_tem,
			&rt_status[nIndex],
			DT_LEFT);  //  draw text to current item rect: draw text date

	}


}



void CEraseScan::SetMainControls()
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
	m_txtTitle.SetWindowText(L"Scan Deleted Files in Phone Memory");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

}

void CEraseScan::DrawProgressBar(int npercent)
{
	int nseek_value = (int)(npercent*0.5);
	m_progressCtrl.Seek(nseek_value);// 50:max
	m_progressCtrl.RedrawWindow();
	m_progressCtrl.Stop();
}