// OpenUSBDebug.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "USBDebugDlg.h"
#include "afxdialogex.h"


// COpenUSBDebug dialog

IMPLEMENT_DYNAMIC(CUSBDebugDlg, CImgDialogBase)

CUSBDebugDlg::CUSBDebugDlg(CWnd* pParent /*=NULL*/)
	//: CDialogEx(COpenUSBDebug::IDD, pParent)
	: CImgDialogBase(CUSBDebugDlg::IDD
	, IDB_BACKUSBDEBUG
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{

}

CUSBDebugDlg::~CUSBDebugDlg()
{
}

void CUSBDebugDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CUSBDebugDlg, CImgDialogBase)
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_COPYPAGE_OKBUTTON, OnOK)
	ON_COMMAND(IDC_OPENUSBDEBUG_ANDROID1, OnClickBtnAndroid1)
	ON_COMMAND(IDC_OPENUSBDEBUG_ANDROID2, OnClickBtnAndroid2)
	ON_COMMAND(IDC_OPENUSBDEBUG_ANDROID3, OnClickBtnAndroid3)
END_MESSAGE_MAP()


// COpenUSBDebug message handlers


BOOL CUSBDebugDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	//graphics.DrawImage(*m_imgDebug1, 34, 175, m_imgDebug1->GetWidth(), m_imgDebug1->GetHeight());
	//graphics.DrawImage(*m_imgDebug2, 218, 175, m_imgDebug2->GetWidth(), m_imgDebug2->GetHeight());
	//graphics.DrawImage(*m_imgDebug3, 400, 175, m_imgDebug3->GetWidth(), m_imgDebug3->GetHeight());
	//graphics.DrawImage(*m_imgDebug4, 580, 175, m_imgDebug4->GetWidth(), m_imgDebug4->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_btnOK.SetBkGnd(pDC);
		m_btnForAndroid1.SetBkGnd(pDC);
		m_btnForAndroid2.SetBkGnd(pDC);
		m_btnForAndroid3.SetBkGnd(pDC);
		m_validBackImg = TRUE;

		prepareBackBitmap(pDC);
		
	}

	CRect rc = new CRect(CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105, CLIENT_MARGIN + TITLE_MARGIN*3+m_imgDebug1->GetWidth(), CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105+m_imgDebug1->GetHeight());
	if (m_selectIndex == 1)
		graphics.DrawImage(*m_imgDebug1, rc.left, rc.top, rc.Width(), rc.Height());
	else if (m_selectIndex == 2)
		graphics.DrawImage(*m_imgDebug2, rc.left, rc.top, rc.Width(), rc.Height());
	else
		graphics.DrawImage(*m_imgDebug3, rc.left, rc.top, rc.Width(), rc.Height());

	return TRUE;
}


HBRUSH CUSBDebugDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
		case IDC_OPENUSBDEBUG_ANDROID1:
			m_btnForAndroid1.SetCtlColor(m_btnForAndroid1.GetDC());
			break;
		case IDC_OPENUSBDEBUG_ANDROID2:
			m_btnForAndroid2.SetCtlColor(m_btnForAndroid2.GetDC());
			break;
		case IDC_OPENUSBDEBUG_ANDROID3:
			m_btnForAndroid3.SetCtlColor(m_btnForAndroid3.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


BOOL CUSBDebugDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKUSBDEBUG, _T("PNG"));

	m_imgDebug1 = new CGdiPlusBitmapResource;
	m_imgDebug1->Load(IDB_IMGANDROID1, _T("PNG"));

	m_imgDebug2 = new CGdiPlusBitmapResource;
	m_imgDebug2->Load(IDB_IMGANDROID2, _T("PNG"));

	m_imgDebug3 = new CGdiPlusBitmapResource;
	m_imgDebug3->Load(IDB_IMGANDROID3, _T("PNG"));

	m_imgDebug4 = new CGdiPlusBitmapResource;
	m_imgDebug4->Load(IDB_IMGANDROID4, _T("PNG"));
	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	//m_btnForAndroid1.SetImage(1);
	m_selectIndex = 1;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CUSBDebugDlg::SetMainControls()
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
	m_txtTitle.SetWindowText(L"Open USB Debug");

	rcCtrl.left = CLIENT_MARGIN + TITLE_MARGIN*3;
	rcCtrl.right = rect.Width()-10;
	rcCtrl.top = rcCtrl.top+35;
	rcCtrl.bottom = rcCtrl.top + 20;
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_title.SetFont(20, L"Arial", RGB(245,245,245), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(L"Please allow USB debugging on the device to continue.");
	rcCtrl.top = rcCtrl.top + 25;
	rcCtrl.bottom = rcCtrl.top + 25;
	m_description.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_description.SetFont(15, L"Arial", RGB(245,245,245), TRUE, 1, RGB(0,0,0));
	m_description.SetWindowText(L"Take the following steps to enable USB debugging.");

	rcCtrl.right = rcCtrl.left + 162;
	rcCtrl.top = rcCtrl.top + 31;
	rcCtrl.bottom = rcCtrl.top + 35;	
	m_btnForAndroid1.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_OPENUSBDEBUG_ANDROID1);
	m_btnForAndroid1.LoadStdImage(IDB_BTNANDROID, _T("PNG"));
	m_btnForAndroid1.LoadAltImage(IDB_BTNANDROID1, _T("PNG"));
	m_btnForAndroid1.SetFont(15, L"Arial", RGB(255,255,255));
	m_btnForAndroid1.SetButtonText(CString("For Android 2.0-2.3"));

	rcCtrl.left = rcCtrl.right + 2;
	rcCtrl.right = rcCtrl.left + 162;
	m_btnForAndroid2.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_OPENUSBDEBUG_ANDROID2);
	m_btnForAndroid2.LoadStdImage(IDB_BTNANDROID, _T("PNG"));
	m_btnForAndroid2.LoadAltImage(IDB_BTNANDROID1, _T("PNG"));
	m_btnForAndroid2.SetFont(15, L"Arial", RGB(255,255,255));
	m_btnForAndroid2.SetButtonText(CString("For Android 3.0-4.1"));

	rcCtrl.left = rcCtrl.right + 2;
	rcCtrl.right = rcCtrl.left + 162;
	m_btnForAndroid3.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_OPENUSBDEBUG_ANDROID3);
	m_btnForAndroid3.LoadStdImage(IDB_BTNANDROID, _T("PNG"));
	m_btnForAndroid3.LoadAltImage(IDB_BTNANDROID1, _T("PNG"));
	m_btnForAndroid3.SetFont(15, L"Arial", RGB(255,255,255));
	m_btnForAndroid3.SetButtonText(CString("For Android 4.2 or newer"));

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
}

void CUSBDebugDlg::OnClickBtnAndroid1()
{
	if (m_selectIndex == 1)
		return;

	m_selectIndex = 1;

	m_btnForAndroid1.SetImage(1);
	m_btnForAndroid2.SetImage(0);
	m_btnForAndroid3.SetImage(0);

	CRect rc = new CRect(CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105, CLIENT_MARGIN + TITLE_MARGIN*3+m_imgDebug1->GetWidth(), CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105+m_imgDebug1->GetHeight());
	drawBackBitmap(rc);
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
	graphics.DrawImage(*m_imgDebug1, rc.left, rc.top, rc.Width(), rc.Height());
}

void CUSBDebugDlg::OnClickBtnAndroid2()
{
	if (m_selectIndex == 2)
		return;

	m_selectIndex = 2;

	m_btnForAndroid1.SetImage(0);
	m_btnForAndroid2.SetImage(1);
	m_btnForAndroid3.SetImage(0);

	CRect rc = new CRect(CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105, CLIENT_MARGIN + TITLE_MARGIN*3+m_imgDebug1->GetWidth(), CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105+m_imgDebug1->GetHeight());
	drawBackBitmap(rc);
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
	graphics.DrawImage(*m_imgDebug2, rc.left, rc.top, rc.Width(), rc.Height());
}

void CUSBDebugDlg::OnClickBtnAndroid3()
{
	if (m_selectIndex == 3)
		return;

	m_selectIndex = 3;

	m_btnForAndroid1.SetImage(0);
	m_btnForAndroid2.SetImage(0);
	m_btnForAndroid3.SetImage(1);

	CRect rc = new CRect(CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105, CLIENT_MARGIN + TITLE_MARGIN*3+m_imgDebug1->GetWidth(), CLIENT_MARGIN + TITLE_MARGIN*2+CLOSE_BUTTON_WIDTH+105+m_imgDebug1->GetHeight());
	drawBackBitmap(rc);
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
	graphics.DrawImage(*m_imgDebug3, rc.left, rc.top, rc.Width(), rc.Height());
}

void CUSBDebugDlg::prepareBackBitmap(CDC *i_pParentDC)
{
	if ( i_pParentDC == NULL ) {
		return;
	}

	CRect rtBack = new CRect(0, 0, m_imgDebug1->GetWidth(), m_imgDebug1->GetHeight());
	GetWindowRect(&rtBack);

	CDC memdc;
	memdc.CreateCompatibleDC(i_pParentDC);

	if ( m_bmpBack.GetSafeHandle() == NULL ) {

		m_bmpBack.CreateCompatibleBitmap(i_pParentDC, rtBack.Width(), rtBack.Height());
		memdc.SelectObject(&m_bmpBack);
		memdc.BitBlt(0, 0, rtBack.Width(), rtBack.Height(), i_pParentDC, CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+105, SRCCOPY);
	} else {
		memdc.SelectObject(&m_bmpBack);
		i_pParentDC->BitBlt(CLIENT_MARGIN + TITLE_MARGIN*3, CLIENT_MARGIN + TITLE_MARGIN*2+105, rtBack.Width(), rtBack.Height(), &memdc, 0, 0, SRCCOPY);
	}
}

void CUSBDebugDlg::drawBackBitmap(CRect &i_rtDrawingArea)
{
	if ( m_bmpBack.GetSafeHandle() != NULL ) {
		CClientDC dc(this);
		CDC memdc;
		memdc.CreateCompatibleDC(&dc);
		memdc.SelectObject(&m_bmpBack);
		dc.BitBlt(i_rtDrawingArea.left, i_rtDrawingArea.top, 
			i_rtDrawingArea.Width(), i_rtDrawingArea.Height(), &memdc, 
			0, 0, SRCCOPY);
	}
}