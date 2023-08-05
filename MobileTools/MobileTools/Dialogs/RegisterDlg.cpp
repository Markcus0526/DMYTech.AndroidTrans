// RegisterDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "RegisterDlg.h"
#include "afxdialogex.h"


// CRegisterDlg dialog

IMPLEMENT_DYNAMIC(CRegisterDlg, CImgDialogBase)

CRegisterDlg::CRegisterDlg(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CRegisterDlg::IDD, pParent)
	: CImgDialogBase(CRegisterDlg::IDD
	, IDB_BACKABOUT
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_Textfont.CreateFontW(
		24,                        // nHeight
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
}

CRegisterDlg::~CRegisterDlg()
{
}

void CRegisterDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CRegisterDlg, CImgDialogBase)
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnOK)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_REGISTER_CONTINUEBUTTON, OnClickBtnContinue)
	ON_COMMAND(IDC_REGISTER_REGISTERBUTTON, OnClickBtnRegister)
	ON_COMMAND(IDC_REGISTER_BUYBUTTON, OnClickBtnBuyNow)
END_MESSAGE_MAP()


// CRegisterDlg message handlers


BOOL CRegisterDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	graphics.DrawImage(*m_imgIcon, 230, 60, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
	return CImgDialogBase::OnEraseBkgnd(pDC);
}


BOOL CRegisterDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKABOUT, _T("PNG"));

	m_imgIcon = new CGdiPlusBitmapResource;
	m_imgIcon->Load(IDB_ICONREGISTER, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


HBRUSH CRegisterDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	// TODO:  Change any attributes of the DC here
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_REGISTER_REGISTERBUTTON:  
			m_btnRegister.SetCtlColor(m_btnRegister.GetDC());
			break;
		case IDC_REGISTER_CONTINUEBUTTON:  
			m_btnContinue.SetCtlColor(m_btnContinue.GetDC());
			break;
		case IDC_REGISTER_BUYBUTTON:  
			m_btnBuy.SetCtlColor(m_btnBuy.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}

void CRegisterDlg::SetMainControls(void)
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
	m_txtTitle.SetWindowText(L"Register");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

	rcCtrl.left = rect.Width() / 2 - 54;
	rcCtrl.right = rcCtrl.left + 108;
	rcCtrl.top = 335;
	rcCtrl.bottom = rcCtrl.top + 33;
	m_btnContinue.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_REGISTER_CONTINUEBUTTON);
	m_btnContinue.LoadStdImage(IDB_BTNCONTINUE, _T("PNG"));
	m_btnContinue.SetFont(16,L"Arial", RGB(255,255,255));
	m_btnContinue.SetButtonText(CString("Continue Trial"));

	rcCtrl.left = rect.Width() / 2 - 180;
	rcCtrl.right = rcCtrl.left + 90;

	m_btnRegister.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_REGISTER_REGISTERBUTTON);
	m_btnRegister.LoadStdImage(IDB_BTNREGISTER, _T("PNG"));
	m_btnRegister.SetFont(16,L"Arial", RGB(255,255,255));
	m_btnRegister.SetButtonText(CString("Register"));

	rcCtrl.left = rect.Width() / 2 + 90;
	rcCtrl.right = rcCtrl.left + 98;
	m_btnBuy.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_REGISTER_BUYBUTTON);
	m_btnBuy.LoadStdImage(IDB_BTNBUY, _T("PNG"));
	m_btnBuy.SetFont(16,L"Arial", RGB(255,255,255));
	m_btnBuy.SetButtonText(CString("Buy Now"));

	DrawContents();
}

void CRegisterDlg::DrawContents(void)
{
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(25,157,430,175), this);
	m_title.SetFont(18, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(L"Fill in the following information an register to full version.");

	m_eMail.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(28,194,128,210), this);
	m_eMail.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_eMail.SetWindowText(L"Licensed E-mail:");

	m_code.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(28,250,132,265), this);
	m_code.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_code.SetWindowText(L"Registration Code:");

	m_txtEmail.Create(WS_CHILD|WS_VISIBLE, CRect(137,189, 486,214), this, IDC_REGISTERPAGE_EMAIL);
	m_txtEmail.ShowWindow(SW_SHOW);
	m_txtEmail.SetFont(&m_Textfont);
	
	m_txtCode.Create(WS_CHILD|WS_VISIBLE, CRect(137, 248, 486,273), this, IDC_REGISTERPAGE_CODE);
	m_txtCode.SetFont(&m_Textfont);
	m_txtCode.ShowWindow(SW_SHOW);
}


void CRegisterDlg::OnClickBtnContinue(void)
{
	MessageBox(_T("Click Continue Trial"), _T("Continue"));
}


void CRegisterDlg::OnClickBtnRegister(void)
{
	MessageBox(_T("Click Register"), _T("Register"));
}


void CRegisterDlg::OnClickBtnBuyNow(void)
{
	MessageBox(_T("Click Buy Now"), _T("Buy Now"));
}
