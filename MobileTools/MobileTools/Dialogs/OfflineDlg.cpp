// ConfirmDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "OfflineDlg.h"
#include "afxdialogex.h"


// COfflineDlg dialog

IMPLEMENT_DYNAMIC(COfflineDlg, CImgDialogBase)

COfflineDlg::COfflineDlg(CWnd* pParent /*=NULL*/)
	//: CDialogEx(CConfirmDlg::IDD, pParent)
	: CImgDialogBase(COfflineDlg::IDD
	, IDB_BACKOFFLINE
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
}

COfflineDlg::~COfflineDlg()
{
}

void COfflineDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(COfflineDlg, CImgDialogBase)
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnCancel)
	ON_COMMAND(IDC_COPYPAGE_CONFIRMBUTTON, OnOK)
	ON_COMMAND(IDC_COPYPAGE_CANCELBUTTON, OnCancel)
END_MESSAGE_MAP()


// CConfirmDlg message handlers


BOOL COfflineDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// TODO:  Add extra initialization here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKOFFLINE, _T("PNG"));

	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


HBRUSH COfflineDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


BOOL COfflineDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
	if (m_validBackImg == FALSE)
	{
		m_btnClose.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}
	return TRUE;
	return CImgDialogBase::OnEraseBkgnd(pDC);
}

void COfflineDlg::SetMainControls(void)
{
	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	rcCtrl.left = CLIENT_MARGIN + TITLE_MARGIN*3;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH*15;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN*2;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));
}
