// ConfirmDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "ConfirmDlg.h"
#include "afxdialogex.h"


// CConfirmDlg dialog

IMPLEMENT_DYNAMIC(CConfirmDlg, CImgDialogBase)

CConfirmDlg::CConfirmDlg(CWnd* pParent , CString title, CString content)
	//: CDialogEx(CConfirmDlg::IDD, pParent)
	: CImgDialogBase(CConfirmDlg::IDD
	, IDB_BACKCONFIRM
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_strTitle = title;
	m_strContent = content;
}

CConfirmDlg::~CConfirmDlg()
{
}

void CConfirmDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CConfirmDlg, CImgDialogBase)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_COPYPAGE_CONFIRMBUTTON, OnOK)
	ON_COMMAND(IDC_COPYPAGE_CANCELBUTTON, OnCancel)
END_MESSAGE_MAP()


// CConfirmDlg message handlers


BOOL CConfirmDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKCONFIRM, _T("PNG"));

	m_imgIcon = new CGdiPlusBitmapResource;
	m_imgIcon->Load(IDB_IMGCONFIRM, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


HBRUSH CConfirmDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_COPYPAGE_CANCELBUTTON:  
			m_btnCancel.SetCtlColor(m_btnCancel.GetDC());
			break;
		case IDC_COPYPAGE_CONFIRMBUTTON:  
			m_btnConfirm.SetCtlColor(m_btnConfirm.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


BOOL CConfirmDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	graphics.DrawImage(*m_imgIcon, 35, 55, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
	return CImgDialogBase::OnEraseBkgnd(pDC);
}

void CConfirmDlg::SetMainControls(void)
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
	m_txtTitle.SetWindowText(m_strTitle.GetBuffer());

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(98,70, 512,170), this);
	m_title.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(m_strContent.GetBuffer());
	

	rcCtrl.left = rect.Width()/2-100;
	rcCtrl.right = rcCtrl.left + 82;
	rcCtrl.top = rect.Height()-50;
	rcCtrl.bottom = rcCtrl.top + 29;

	m_btnConfirm.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_CONFIRMBUTTON);
	m_btnConfirm.LoadStdImage(IDB_BTNCONFIRM, _T("PNG"));
	m_btnConfirm.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnConfirm.SetButtonText(CString("Confirm"));

	rcCtrl.left = rect.Width()/2+18;
	rcCtrl.right = rcCtrl.left + 82;
	m_btnCancel.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_CANCELBUTTON);
	m_btnCancel.LoadStdImage(IDB_BTNCANCEL, _T("PNG"));
	m_btnCancel.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnCancel.SetButtonText(CString("Cancel"));
}
