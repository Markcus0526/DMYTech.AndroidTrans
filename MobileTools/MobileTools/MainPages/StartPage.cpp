// StartPage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "StartPage.h"
#include "MobileToolsDlg.h"

enum {
	PAGE_COPY, 
	PAGE_BACKUP,
	PAGE_RESTORE,
	PAGE_ERASE
};

// CStartPage

IMPLEMENT_DYNAMIC(CStartPage, CPageBase)

CStartPage::CStartPage(CMobileToolsDlg* pParent)
: CPageBase(pParent, STARTPAGE_WINDOWCLASS)
{
	m_selMethod = 0;
}

CStartPage::~CStartPage()
{
}


BEGIN_MESSAGE_MAP(CStartPage, CPageBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_STARTPAGE_COPYBUTTON, OnClickBtnCopy)
	ON_COMMAND(IDC_STARTPAGE_BACKUPUTTON, OnClickBtnBackup)
	ON_COMMAND(IDC_STARTPAGE_RESTOREBUTTON, OnClickBtnRestore)
	ON_COMMAND(IDC_STARTPAGE_ERASEBUTTON, OnClickBtnErase)
	ON_COMMAND(IDC_STARTPAGE_STARTBUTTON, OnClickBtnStart)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()



// CStartPage message handlers






void CStartPage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	m_btnStart.Invalidate();
	m_btnBackup.Invalidate();
	m_btnCopy.Invalidate();
	m_btnErase.Invalidate();
	m_btnRestore.Invalidate();
	// Do not call CWnd::OnPaint() for painting messages
}

void CStartPage::PreSubclassWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	// In our case this is not needed - yet - so just drop through to
	// the base class
	//CWnd::PreSubclassWindow();
}

BOOL CStartPage::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	//return CWnd::OnEraseBkgnd(pDC);
	//if (m_backParentBmp.GetSafeHandle() == NULL)
	{
		CRect rect;
		CWnd *pParent = GetParent();
		ASSERT(pParent);

		GetWindowRect(&rect);
		pParent->ScreenToClient(&rect);  //convert our corrdinates to our parents

		//copy what's on the parents at this point
		if (m_backParentBmp.GetSafeHandle() == NULL)
		{
			CDC *parentDC = pParent->GetDC();
			m_backParentBmp.CreateCompatibleBitmap(parentDC,rect.Width(),rect.Height());

		}

		if (m_backParentBmp.GetSafeHandle())
		{
			Graphics graphics(pDC->m_hDC);

			if ( m_bmpBack.GetSafeHandle() == NULL ) {
				graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());
			}

			prepareBackBitmap(pDC);

			showCurrentMethodText();

			m_btnCopy.SetBkGnd(pDC);
			m_btnBackup.SetBkGnd(pDC);
			m_btnRestore.SetBkGnd(pDC);
			m_btnErase.SetBkGnd(pDC);
			m_btnStart.SetBkGnd(pDC);
		}
	}

	return TRUE;
}



int CStartPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_selMethod = 0;
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKMAINMASK1, _T("PNG"));	

	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	rcCtrl.left = CLIENT_MARGIN + TITLE_MARGIN*3;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH*15;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN*2;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	CRect rcTitle = new CRect(50,60, 250, 80);
	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcTitle, this);
	m_txtTitle.SetFont(24, L"Arial", RGB(250,250,255), TRUE, 2, RGB(0,0,0));
 	m_txtTitle.SetWindowText(L"Please select a mode");
	//m_txtTitle.SetFont(&m_titleFont, TRUE);

	//DrawLabels();

	rcCtrl.left = rect.left + 50;
	rcCtrl.right = rcCtrl.left + 191;
	rcCtrl.top = rcCtrl.top + 116;
	rcCtrl.bottom = rcCtrl.top + 261;
	m_btnCopy.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_STARTPAGE_COPYBUTTON);
	m_btnCopy.LoadStdImage(IDB_BTNPHONETOPHONE, _T("PNG"));
	m_btnCopy.LoadAltImage(IDB_BTNPHONETOPHONE2, _T("PNG"));
	m_btnCopy.EnableToggle();

	rcCtrl.left = rcCtrl.right + 5;
	rcCtrl.right = rcCtrl.left + 191;
	m_btnBackup.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_STARTPAGE_BACKUPUTTON);
	m_btnBackup.LoadStdImage(IDB_BTNBACKUPPHONE, _T("PNG"));
	m_btnBackup.LoadAltImage(IDB_BTNBACKUPPHONE2, _T("PNG"));
	m_btnBackup.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnBackup.EnableToggle();

	rcCtrl.left = rcCtrl.right + 5;
	rcCtrl.right = rcCtrl.left + 191;
	m_btnRestore.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_STARTPAGE_RESTOREBUTTON);
	m_btnRestore.LoadStdImage(IDB_BTNRESTOREPHONE, _T("PNG"));
	m_btnRestore.LoadAltImage(IDB_BTNRESTOREPHONE2, _T("PNG"));
	m_btnRestore.EnableToggle();

	rcCtrl.left = rcCtrl.right + 5;
	rcCtrl.right = rcCtrl.left + 191;
	m_btnErase.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_STARTPAGE_ERASEBUTTON);
	m_btnErase.LoadStdImage(IDB_BTNERASEPHONE, _T("PNG"));
	m_btnErase.LoadAltImage(IDB_BTNERASEPHONE2, _T("PNG"));
	m_btnErase.EnableToggle();

	rcCtrl.left = (rect.Width() - 273) / 2;
	rcCtrl.right = rcCtrl.left + 273;
	rcCtrl.top = rect.Height() - 70;
	rcCtrl.bottom = rcCtrl.top + 33;
	m_btnStart.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_STARTPAGE_STARTBUTTON);
	m_btnStart.LoadStdImage(IDB_BTNSTART, _T("PNG"));

	OnClickBtnCopy();

	return 0;
}


HBRUSH CStartPage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_STARTPAGE_COPYBUTTON:  
			m_btnCopy.SetCtlColor(m_btnCopy.GetDC());
			break;  
		case IDC_STARTPAGE_BACKUPUTTON:  
			m_btnBackup.SetCtlColor(m_btnBackup.GetDC());
			break; 
		case IDC_STARTPAGE_RESTOREBUTTON:  
			m_btnRestore.SetCtlColor(m_btnRestore.GetDC());
			break; 
		case IDC_STARTPAGE_ERASEBUTTON:  
			m_btnErase.SetCtlColor(m_btnErase.GetDC());
			break; 
		case IDC_STARTPAGE_STARTBUTTON:  
			m_btnStart.SetCtlColor(m_btnStart.GetDC());
			break;  
		default:  
			break;  
		}  
	}
	return NULL;
}

void CStartPage::OnClickBtnCopy(void)
{
	m_selMethod = PAGE_COPY;

	showCurrentMethodText();

	m_btnCopy.SetImage(1);
	m_btnBackup.SetImage(0);
	m_btnRestore.SetImage(0);
	m_btnErase.SetImage(0);
}

void CStartPage::OnClickBtnBackup(void)
{	
	m_selMethod = PAGE_BACKUP;

	showCurrentMethodText();

	m_btnBackup.SetImage(1);
	m_btnCopy.SetImage(0);
	m_btnRestore.SetImage(0);
	m_btnErase.SetImage(0);
}

void CStartPage::OnClickBtnRestore(void)
{
	m_selMethod = PAGE_RESTORE;

	showCurrentMethodText();

	m_btnRestore.SetImage(1);
	m_btnCopy.SetImage(0);
	m_btnBackup.SetImage(0);
	m_btnErase.SetImage(0);

	// set the current page.
	m_pParent->m_pCurPage = m_pParent->m_pRestorePage;
}

void CStartPage::OnClickBtnErase(void)
{
	m_selMethod = PAGE_ERASE;

	showCurrentMethodText();

	m_btnErase.SetImage(1);
	m_btnCopy.SetImage(0);
	m_btnBackup.SetImage(0);
	m_btnRestore.SetImage(0);

	// set the current page.
	m_pParent->m_pCurPage = m_pParent->m_pErasePage;
}

void CStartPage::showCurrentMethodText()
{
	switch ( m_selMethod ) {
	case PAGE_COPY:
		drawBackBitmap(CRect(130,400,780,480));
		drawText(_T("Phone to Phone Transfer"), CRect(360,420,540,440), RGB(30,187,166), RGB(0,0,0));
		drawText(_T("Transfer directly from one phone to another by one click"), CRect(250,445,660,465), RGB(255,255,255));
		break;

	case PAGE_BACKUP:
		drawBackBitmap(CRect(130,400,780,480));
		drawText(_T("Back Up Your Phone"), CRect(360,420,540,440), RGB(255,203,28), RGB(0,0,0));
		drawText(_T("Backup your phone data and files to computer"), CRect(250,445,660,465), RGB(255,255,255));
		break;

	case PAGE_RESTORE:
		drawBackBitmap(CRect(130,400,780,480));
		drawText(_T("Restore From Backups"), CRect(360,420,540,440), RGB(178,218,134), RGB(0,0,0));
		drawText(_T("Transfer saved backups to your new phone. Supported backups created by other mobile managers, like iTunes."), 
			CRect(140,445,780,480), RGB(255,255,255));
		break;

	case PAGE_ERASE:
		drawBackBitmap(CRect(130,400,780,480));
		drawText(_T("Erase Your Old Phone"), CRect(360,420,540,440), RGB(79,196,245), RGB(0,0,0));
		drawText(_T("Protect your personal data with our professional data destroyer"), 
			CRect(220,445,680,480), RGB(255,255,255));
		break;
	}
}

void CStartPage::OnClickBtnStart(void)
{
	this->ShowWindow(SW_HIDE);

	switch ( m_selMethod ) {
	case PAGE_COPY:
		m_pParent->m_pCopyPage->ShowWindow(SW_SHOW);
		m_pParent->m_pCurPage = m_pParent->m_pCopyPage;
		break;

	case PAGE_BACKUP:
		m_pParent->m_pBackupPage->ShowWindow(SW_SHOW);
		m_pParent->m_pCurPage = m_pParent->m_pBackupPage;
		break;

	case PAGE_RESTORE:
		m_pParent->m_pRestorePage->ShowWindow(SW_SHOW);
		m_pParent->m_pCurPage = m_pParent->m_pRestorePage;
		break;

	case PAGE_ERASE:
		m_pParent->m_pErasePage->ShowWindow(SW_SHOW);
		m_pParent->m_pCurPage = m_pParent->m_pErasePage;
		break;
	}
}

void CStartPage::ReDrawBackGround(CRect rt_start)
{
	CClientDC dc(this);
	CBitmap bmpBuffer;
	Graphics graphics(dc.m_hDC);

	//CMobileToolsDlg* pParent = (CMobileToolsDlg*)GetParent();
//	graphics.DrawImage(*pParent->m_backImg,rt_start.left, rt_start.top,rt_start.left, rt_start.top,rt_start.Width(),rt_start.Height(),UnitPixel);
	graphics.DrawImage(*m_backImg,rt_start.left, rt_start.top,rt_start.left, rt_start.top,rt_start.Width(),rt_start.Height(),UnitPixel);

}

void CStartPage::onDeviceAdded(LPCTSTR i_szNewDevID)
{

}

void CStartPage::onDeviceRemoved(LPCTSTR i_szDevID)
{

}

void CStartPage::onContactsCountChanged(int i_nContactsCount)
{

}

void CStartPage::onSmsCountChanged(int i_nSmsCount)
{

}

void CStartPage::onCallLogsCountChanged(int i_nCallLogsCount)
{

}

void CStartPage::onPhotosCountChanged(int i_nPhotosCount)
{

}

void CStartPage::onMusicCountChanged(int i_nMusicCount)
{

}

void CStartPage::onVideosCountChanged(int i_nVideosCount)
{

}

void CStartPage::onAppsCountChanged(int i_nAppsCount)
{

}

void CStartPage::exitCurrentJob()
{

}


void CStartPage::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: Add your message handler code here and/or call default

	CPageBase::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
