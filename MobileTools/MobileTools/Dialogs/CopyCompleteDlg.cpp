// CopyCompleteDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "CopyCompleteDlg.h"
#include "afxdialogex.h"


// CCopyCompleteDlg dialog

IMPLEMENT_DYNAMIC(CCopyCompleteDlg, CImgDialogBase)

CCopyCompleteDlg::CCopyCompleteDlg(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CCopyCompleteDlg::IDD, pParent)
	: CImgDialogBase(CCopyCompleteDlg::IDD
	, IDB_BACKCOMPLETE
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{

}

CCopyCompleteDlg::~CCopyCompleteDlg()
{
}

void CCopyCompleteDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCopyCompleteDlg, CImgDialogBase)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_WM_PAINT()
	ON_COMMAND(IDC_COMPLETEDLG_LEARNMORE, OnClickBtnLearnMore)
	ON_COMMAND(IDC_COMPLETEDLG_NOTNOW, OnClickBtnNotNow)
END_MESSAGE_MAP()


// CCopyCompleteDlg message handlers


HBRUSH CCopyCompleteDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_COMPLETEDLG_LEARNMORE:  
			m_btnLearn.SetCtlColor(m_btnLearn.GetDC());
			break;
		case IDC_COMPLETEDLG_NOTNOW:  
			m_btnNotNow.SetCtlColor(m_btnNotNow.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}


BOOL CCopyCompleteDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	graphics.DrawImage(*m_imgIcon, 35, 55, m_imgIcon->GetWidth(), m_imgIcon->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_btnLearn.SetBkGnd(pDC);
		m_btnNotNow.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
}


BOOL CCopyCompleteDlg::OnInitDialog()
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

void CCopyCompleteDlg::SetMainControls(void)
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
	m_txtTitle.SetWindowText(L"Helpful Hints");

	rcCtrl.left = 97;
	rcCtrl.right = 505;
	rcCtrl.top = 55;
	rcCtrl.bottom = 150;
	m_title.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_title.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_title.SetWindowText(L"Copy Completed!\nNext Step: Permanently erase all of your data on your old device\n* Personal information may stay in your phone's memory even after you delete it\n* use our professional data destroyer when selling, recycling or donation your old phone");


	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));


	rcCtrl.left = (rect.Width() -200)/2;
	rcCtrl.right = rcCtrl.left + 99;
	rcCtrl.top = rect.Height() - 60;
	rcCtrl.bottom = rcCtrl.top + 29;
	m_btnLearn.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COMPLETEDLG_LEARNMORE);
	m_btnLearn.LoadStdImage(IDB_BTNLEARNMORE, _T("PNG"));
	m_btnLearn.SetFont(16,L"Arial",RGB(255,255,255));
	m_btnLearn.SetButtonText(CString("Learn More"));

	rcCtrl.left = rect.Width()/2 + 50;
	rcCtrl.right = rcCtrl.left + 80;
	rcCtrl.top = rect.Height() - 60;
	rcCtrl.bottom = rcCtrl.top + 29;
	m_btnNotNow.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COMPLETEDLG_NOTNOW);
	m_btnNotNow.LoadStdImage(IDB_BTNNOTNOW, _T("PNG"));
	m_btnNotNow.SetFont(16,L"Arial",RGB(255,255,255));
	m_btnNotNow.SetButtonText(CString("Not Now"));
}



void CCopyCompleteDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CImgDialogBase::OnPaint() for painting messages
	m_btnNotNow.Invalidate();
	m_btnLearn.Invalidate();
}


void CCopyCompleteDlg::OnClickBtnLearnMore(void)
{
	MessageBox(_T("Click Learn More"), _T("Learn More"));
}


void CCopyCompleteDlg::OnClickBtnNotNow(void)
{
	MessageBox(_T("Click Not Now"), _T("Not Now"));
}
