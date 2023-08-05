// Alert.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "Alert.h"
#include "afxdialogex.h"


// CAlert dialog

IMPLEMENT_DYNAMIC(CAlert, CImgDialogBase)

CAlert::CAlert(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CAlert::IDD, pParent)
	: CImgDialogBase(CAlert::IDD
	, IDB_BACKCOMPLETE
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{

}

CAlert::~CAlert()
{
}

void CAlert::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAlert, CImgDialogBase)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_COPYPAGE_OKBUTTON, OnOK)
END_MESSAGE_MAP()


// CAlert message handlers


BOOL CAlert::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	graphics.DrawImage(*m_imgIcon, 35, 55, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_btnOK.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
}


HBRUSH CAlert::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_COPYPAGE_OKBUTTON:  
			m_btnOK.SetCtlColor(m_btnOK.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


BOOL CAlert::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKCOMPLETE, _T("PNG"));

	m_imgIcon = new CGdiPlusBitmapResource;
	m_imgIcon->Load(IDB_IMGCONFIRM, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CAlert::SetMainControls()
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
	m_txtTitle.SetWindowText(L"Trouble Shooting");

	rcCtrl.left = 97;
	rcCtrl.right = 505;
	rcCtrl.top = 55;
	rcCtrl.bottom = 230;
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_title.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(L"Oops! Something goes wrong when connection.\nPlease try the following steps:\n\n1. Reconnect this Android phone;\n2. Download and re-install the proper driver for this phone;\n3. Try another USB Cable or USB port;\n4. If it still fails, contact us for help.");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));


	rcCtrl.left = rect.Width() - 130;
	rcCtrl.right = rcCtrl.left + 99;
	rcCtrl.top = rect.Height() - 40;
	rcCtrl.bottom = rcCtrl.top + 29;
	m_btnOK.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_OKBUTTON);
	m_btnOK.LoadStdImage(IDB_BTNLEARNMORE, _T("PNG"));
	m_btnOK.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnOK.SetButtonText(CString("OK"));

	rcCtrl.left = 20;
	rcCtrl.right = rcCtrl.left + 300;
	rcCtrl.top = rect.Height() - 30;
	rcCtrl.bottom = rcCtrl.top + 20;
	m_link.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_link.SetFont(15, L"Arial", RGB(49,205,54), TRUE, 1, RGB(0,0,0));
	m_link.SetWindowText(L"Click here to download driver");
}