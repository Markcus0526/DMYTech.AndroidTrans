// AboutPage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "AboutPage.h"
#include "afxdialogex.h"

// CAboutPage dialog

IMPLEMENT_DYNAMIC(CAboutPage, CImgDialogBase)

CAboutPage::CAboutPage(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CAboutPage::IDD, pParent)
	: CImgDialogBase(CAboutPage::IDD
	, IDB_BACKABOUT
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	
}

CAboutPage::~CAboutPage()
{
	delete m_backImg;
}

void CAboutPage::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAboutPage, CImgDialogBase)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnOK)
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


// CAboutPage message handlers
void CAboutPage::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CImgDialogBase::OnLButtonDown(nFlags, point);
}


void CAboutPage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CDialogEx::OnPaint() for painting messages
}

BOOL CAboutPage::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKABOUT, _T("PNG"));

	m_imgIcon = new CGdiPlusBitmapResource;
	m_imgIcon->Load(IDB_IMGICON, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CAboutPage::SetMainControls(void)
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
	m_txtTitle.SetWindowText(L"About");

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

	DrawContents();
}


BOOL CAboutPage::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	graphics.DrawImage(*m_imgIcon, 35, 65, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
}


HBRUSH CAboutPage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


void CAboutPage::DrawContents(void)
{
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(115,80,400,105), this);
	m_title.SetFont(30, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(L"Mobile Trans");

	m_version.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(118,110,200,125), this);
	m_version.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_version.SetWindowText(L"Version:5.5.0");

	m_content.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(35,140,520,215), this);
	m_content.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_content.SetWindowText(L"***** Technology Corp. is a hi-tech corporation committing to provide global customers with industry-leading soft ware application.\n Driven by its vision:¡¦****** software, Wonderful Life¡¦, ****** is dedicated to provide global customers with a diversity of superb software products and services for Windows, Mac OS X, iOS, Anfroid and other operating system.");

	m_linkDescription.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(38,260,480,275), this);
	m_linkDescription.SetFont(20, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_linkDescription.SetWindowText(L"For more information about ****** and ****** Products, Please visit:");

	m_link.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(40,288,170,305), this);
	m_link.SetFont(17, L"Arial", RGB(78,243,109), TRUE, 1, RGB(0,0,0));
	m_link.SetWindowText(L"****** Homepage");

	m_copyright.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(140,345,390,360), this);
	m_copyright.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_copyright.SetWindowText(L"Copyright @ 2014 ******. All rights reserved.");
}


void CAboutPage::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	

	CImgDialogBase::OnMouseMove(nFlags, point);
}
