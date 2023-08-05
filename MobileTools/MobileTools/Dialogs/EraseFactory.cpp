// EraseFactory.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "EraseFactory.h"
#include "afxdialogex.h"


// CEraseFactory dialog

IMPLEMENT_DYNAMIC(CEraseFactory, CImgDialogBase)

CEraseFactory::CEraseFactory(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CEraseFactory::IDD, pParent)
	: CImgDialogBase(CEraseFactory::IDD
	, IDB_BACKFACTORYRESET
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_textfont.CreateFontW(
		16,                        // nHeight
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

	m_stringfont.CreateFontW(
		14,                        // nHeight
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

	m_string_bigfont.CreateFontW(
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
}

CEraseFactory::~CEraseFactory()
{
}

void CEraseFactory::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CEraseFactory, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_ERASEPAGE_CANCEL, OnCancel)
END_MESSAGE_MAP()


// CEraseFactory message handlers


void CEraseFactory::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CDialogEx::OnPaint() for painting messages

	m_btnEraseStart.Invalidate();

	DisplayInformation();
}


BOOL CEraseFactory::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKFACTORYRESET, _T("PNG"));

	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	//m_confirmdelete.SetFont(&m_textfont);
	// TODO:  Add extra initialization here
	//m_confirmdelete.MoveWindow(CRect(280,230,412,253));

	SetMainControls();
	m_btnEraseStart.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(451,339,533,369), this, IDC_ERASEPAGE_CANCEL);
	m_btnEraseStart.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));///IDB_NOTICE_DELETE_START
	m_btnEraseStart.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnEraseStart.SetButtonText(CString("OK"));
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


HBRUSH CEraseFactory::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_ERASEPAGE_CANCEL:  
			m_btnEraseStart.SetCtlColor(m_btnEraseStart.GetDC());
			break;
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;

		default:  
			break;  
		}  
	}
	// TODO:  Change any attributes of the DC here

	// TODO:  Return a different brush if the default is not desired
	return NULL;
}


BOOL CEraseFactory::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	m_btnEraseStart.SetBkGnd(pDC);

	return CImgDialogBase::OnEraseBkgnd(pDC);
}

void CEraseFactory::DisplayInformation()
{

	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);		

	dc.SetTextColor(RGB(255,255,255));

		// draw information part-1

	dc.SelectObject(&m_stringfont);			
	CString  str_tem;
	str_tem.LoadStringW(IDS_NOTICE_FACTORY);

	dc.DrawText(
		str_tem,
		&CRect(209,93,520,230),
	DT_LEFT);  //  draw text to current item rect: draw text date
	

	/*
	dc.SelectObject(&m_stringfont);	
	str_tem.LoadStringW(IDS_NOTICE1);
	dc.DrawText(
		str_tem,
		&CRect(29,227,256,252),
		DT_LEFT);  //  draw text to current item rect: draw text date
		*/
	// end draw information part-1

	
	}


void CEraseFactory::SetMainControls()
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