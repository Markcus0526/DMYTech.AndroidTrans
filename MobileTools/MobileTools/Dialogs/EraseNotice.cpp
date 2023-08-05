// EraseNotice.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "EraseNotice.h"
#include "afxdialogex.h"
// CEraseNotice dialog

IMPLEMENT_DYNAMIC(CEraseNotice, CImgDialogBase)

CEraseNotice::CEraseNotice(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CEraseNotice::IDD, pParent)
	: CImgDialogBase(CEraseNotice::IDD
	, IDB_BACKERASENOTICE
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

	m_strDel = _T("");
}

CEraseNotice::~CEraseNotice()
{
}

void CEraseNotice::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CONFIRM_DELETE, m_confirmdelete);
	DDX_Text(pDX, IDC_CONFIRM_DELETE, m_strDel);
}


BEGIN_MESSAGE_MAP(CEraseNotice, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()

	ON_COMMAND(IDC_ERASEPAGE_START, OnClickBtnStart)
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_BN_CLICKED(IDOK, &CEraseNotice::OnBnClickedOk)
END_MESSAGE_MAP()


// CEraseNotice message handlers


void CEraseNotice::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CDialogEx::OnPaint() for painting messages
	m_btnEraseStart.Invalidate();

	DisplayInformation();
}


BOOL CEraseNotice::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	m_btnEraseStart.SetBkGnd(pDC);
	m_btnClose.SetBkGnd(pDC);

	return CImgDialogBase::OnEraseBkgnd(pDC);
}


HBRUSH CEraseNotice::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{
		case IDC_ERASEPAGE_START:  
			m_btnEraseStart.SetCtlColor(m_btnEraseStart.GetDC());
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


BOOL CEraseNotice::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here

	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKERASENOTICE, _T("PNG"));

	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	m_confirmdelete.SetFont(&m_textfont);
	// TODO:  Add extra initialization here
	m_confirmdelete.MoveWindow(CRect(240,225,412,248));


	m_btnEraseStart.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(396,268,504,301), this, IDC_ERASEPAGE_START);
	m_btnEraseStart.LoadStdImage(IDB_BTNCONTINUE, _T("PNG"));///IDB_NOTICE_DELETE_START
	m_btnEraseStart.SetFont(16,L"Arial", RGB(255,255,255));
	m_btnEraseStart.SetButtonText(CString("Start to erase"));

	SetMainControls();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CEraseNotice::DisplayInformation()
{

	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		

	dc.SetTextColor(RGB(255,255,255));

	// draw information part-1

	dc.SelectObject(&m_stringfont);			
	CString  str_tem;
	str_tem.LoadStringW(IDS_NOTICE);

	dc.DrawText(
		str_tem,
		&CRect(29,52,535,217),
		DT_LEFT);  //  draw text to current item rect: draw text date

	dc.SelectObject(&m_stringfont);	
	str_tem.LoadStringW(IDS_NOTICE1);
	dc.DrawText(
		str_tem,
		&CRect(29,227,256,252),
		DT_LEFT);  //  draw text to current item rect: draw text date
}

void CEraseNotice::SetMainControls()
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
	m_txtTitle.SetWindowText(L"Notice");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

}

void CEraseNotice::OnClickBtnStart()
{
	UpdateData(TRUE);

	if (m_strDel == "delete")
	{
		OnOK();
	}
	else
	{
		return;
	}

	UpdateData(FALSE);
}


void CEraseNotice::OnBnClickedOk()
{
	OnClickBtnStart();
	// TODO: Add your control notification handler code here
}
