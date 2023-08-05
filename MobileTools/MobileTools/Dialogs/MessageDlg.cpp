// MessageDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "MessageDlg.h"
#include "afxdialogex.h"


// CMessageDlg dialog

IMPLEMENT_DYNAMIC(CMessageDlg, CImgDialogBase)

	CMessageDlg::CMessageDlg(CWnd* pParent , CString title, CString content, int type)
	//: CDialogEx(CMessageDlg::IDD, pParent)
	: CImgDialogBase(CMessageDlg::IDD
	, IDB_BACKMSG
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_strTitle = title;
	m_strContent = content;
	m_nType = type;
}

CMessageDlg::~CMessageDlg()
{
}

void CMessageDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMessageDlg, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnOK)
	ON_COMMAND(IDC_MAINPAGE_OKBUTTON, OnOK)
	ON_COMMAND(IDC_MAINPAGE_YESBUTTON, OnOK)
	ON_COMMAND(IDC_MAINPAGE_NOBUTTON, OnCancel)
END_MESSAGE_MAP()


// CMessageDlg message handlers


void CMessageDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CImgDialogBase::OnPaint() for painting messages
	m_btnClose.Invalidate();
	m_btnNo.Invalidate();
	m_btnYes.Invalidate();
	m_btnOK.Invalidate();
}


BOOL CMessageDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	if(m_nType == 0)
		graphics.DrawImage(*m_imgInformation, 35, 65, m_imgInformation->GetWidth(), m_imgInformation->GetHeight());
	else if(m_nType == 1)
		graphics.DrawImage(*m_imgAlert, 35, 65, m_imgInformation->GetWidth(), m_imgInformation->GetHeight());
	if(m_nType == 2)
		graphics.DrawImage(*m_imgQuestion, 35, 65, m_imgInformation->GetWidth(), m_imgInformation->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_btnOK.SetBkGnd(pDC);
		m_btnYes.SetBkGnd(pDC);
		m_btnNo.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
}


HBRUSH CMessageDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_MAINPAGE_OKBUTTON:  
			m_btnOK.SetCtlColor(m_btnOK.GetDC());
			break;
		case IDC_MAINPAGE_YESBUTTON:  
			m_btnYes.SetCtlColor(m_btnYes.GetDC());
			break;
		case IDC_MAINPAGE_NOBUTTON:  
			m_btnNo.SetCtlColor(m_btnNo.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


BOOL CMessageDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKABOUT, _T("PNG"));

	m_imgInformation = new CGdiPlusBitmapResource;
	m_imgInformation->Load(IDB_IMGINFORMATION, _T("PNG"));

	m_imgAlert = new CGdiPlusBitmapResource;
	m_imgAlert->Load(IDB_IMGALERT, _T("PNG"));

	m_imgQuestion = new CGdiPlusBitmapResource;
	m_imgQuestion->Load(IDB_IMGQUESTION, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMessageDlg::SetMainControls(void)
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

	rcCtrl.left = (rect.Width() - 82)/2;
	rcCtrl.right = rcCtrl.left + 82;
	rcCtrl.top = rect.Height() - 40;
	rcCtrl.bottom = rcCtrl.top + 30;
	m_btnOK.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_OKBUTTON);
	m_btnOK.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnOK.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnOK.SetButtonText(CString("OK"));
	if(m_nType ==2)
		m_btnOK.ShowWindow(SW_HIDE);

	rcCtrl.left = rect.Width()/2 + 50;
	rcCtrl.right = rcCtrl.left + 82;
	rcCtrl.top = rect.Height() - 40;
	rcCtrl.bottom = rcCtrl.top + 30;
	m_btnYes.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_YESBUTTON);
	m_btnYes.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnYes.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnYes.SetButtonText(CString("Yes"));
	if(m_nType == 0 || m_nType == 1)
		m_btnYes.ShowWindow(SW_HIDE);

	rcCtrl.left = rcCtrl.right + 20;
	rcCtrl.right = rcCtrl.left + 82;
	rcCtrl.top = rect.Height() - 40;
	rcCtrl.bottom = rcCtrl.top + 30;
	m_btnNo.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_NOBUTTON);
	m_btnNo.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnNo.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnNo.SetButtonText(CString("No"));
	if(m_nType == 0 || m_nType == 1)
		m_btnNo.ShowWindow(SW_HIDE);

	DrawContents();
}
void CMessageDlg::DrawContents(void)
{
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(100,80,540,100), this);
	m_title.SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(m_strContent.GetBuffer());
}
