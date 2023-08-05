// BackupPage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "BackupPage.h"
#include "ProgressDlg.h"
#include "CopyCompleteDlg.h"
#include "USBDebugDlg.h"
#include "Alert.h"
#include "MessageDlg.h"
#include "ProgressDlg.h"

#include "Global.h"
#include "MiscUtils.h"

// CBackupPage

IMPLEMENT_DYNAMIC(CBackupPage, CPageBase)

CBackupPage::CBackupPage(CMobileToolsDlg* pParent)
	: CPageBase(pParent, BACKUPPAGE_WINDOWCLASS)
{
	m_strApps = CString("Apps(0)");
	m_strContact = CString("Contacts(0)");
	m_strMusics = CString("Music(0)");
	m_strVideos = CString("Videos(0)");
	m_strPhotos = CString("Photos(0)");
	m_strMsgs = CString("Text Messages(0)");
	m_strCallLogs = CString("Call logs(0)");
	m_bListFlag = FALSE;

	m_pGetCountsInfoTask = NULL;
	m_pBackupTask = NULL;

	m_devSource = NULL;
	m_szSrcDisplayName = _T("");

	m_pProgDlg = NULL;
}

CBackupPage::~CBackupPage()
{

}

BEGIN_MESSAGE_MAP(CBackupPage, CPageBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_COPYPAGE_BACKBUTTON, OnClickBtnBack)
	ON_COMMAND(IDC_COPYPAGE_SOURCECOMBO, OnClickBtnSourceCombo)
	ON_COMMAND(IDC_COPYPAGE_STARTBUTTON, OnClickBtnStart)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(NM_CLICK, IDC_BACKUP_LIST, OnClickSourceList)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

// CBackupPage message handlers

void CBackupPage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	m_btnStart.Invalidate();
}


void CBackupPage::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);

	if ( bShow == TRUE ) {
		for(int i = 0; i < CHKBOXIDS_COUNT; i ++)
		{
			m_chkBtn[i] = new CGdiPlusBitmapResource;
			m_chkBtn[i]->Load(IDB_CHKDISABLED, _T("PNG"));
		}

		m_nCheckedStates = BACKUP_ITEM_NONE;

		m_lstSource.ShowWindow(SW_HIDE);

		selectSourceDevice();
		refreshSourceDeviceList();
	}
}


BOOL CBackupPage::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	//CUserMemDC pDC(dc);

	{
		CRect rect;
		CWnd *pParent = GetParent();
		ASSERT(pParent);

		GetWindowRect(&rect);
		pParent->ScreenToClient(&rect);  // convert our corrdinates to our parents

		//copy what's on the parents at this point
		if (m_backParentBmp.GetSafeHandle() == NULL)
		{
			CDC *parentDC = pParent->GetDC();
			m_backParentBmp.CreateCompatibleBitmap(parentDC,rect.Width(),rect.Height());
		}
		if (m_backParentBmp.GetSafeHandle())
		{
			Graphics graphics(pDC->m_hDC);

			//Contacts, Photos, apps, msgs, musics, calllogs, videos
			//    0        5      4     1     6        2         3
			if ( m_bmpBack.GetSafeHandle() == NULL ) {
				graphics.DrawImage(*m_backImg, 35, 95, m_backImg->GetWidth(), m_backImg->GetHeight());
			}

			prepareBackBitmap(pDC);

			// Draw item images
			graphics.DrawImage(*m_imgContacts, 
				BACKUP_CHECKBOX_X + 25, BACKUP_CHECKBOX_Y, 
				m_imgContacts->GetWidth(), m_imgContacts->GetHeight());
			graphics.DrawImage(*m_imgMsgs, 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 25, BACKUP_CHECKBOX_Y, 
				m_imgMsgs->GetWidth(), m_imgMsgs->GetHeight());
			graphics.DrawImage(*m_imgCallLogs, 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 25, BACKUP_CHECKBOX_Y, 
				m_imgCallLogs->GetWidth(), m_imgCallLogs->GetHeight());
			graphics.DrawImage(*m_imgPhotos, 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3 + 25, BACKUP_CHECKBOX_Y, 
				m_imgPhotos->GetWidth(), m_imgPhotos->GetHeight());
			graphics.DrawImage(*m_imgMusics, 
				BACKUP_CHECKBOX_X + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				m_imgMusics->GetWidth(), m_imgMusics->GetHeight());			
			graphics.DrawImage(*m_imgVideos, 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				m_imgVideos->GetWidth(), m_imgVideos->GetHeight());
			graphics.DrawImage(*m_imgApps, 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				m_imgApps->GetWidth(), m_imgApps->GetHeight());
			
			// Draw check boxes
			int nChkBoxWidth = m_chkBtn[CHKBOXID_CONTACTS]->GetWidth();
			int nChkBoxHeight = m_chkBtn[CHKBOXID_CONTACTS]->GetHeight();
			graphics.DrawImage(*m_chkBtn[CHKBOXID_CONTACTS], 
				BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_SMS], 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_CALLLOGS], 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2, BACKUP_CHECKBOX_Y, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_PHOTOS], 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3, BACKUP_CHECKBOX_Y, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_MUSIC], 
				BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_VIDEOS], 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				nChkBoxWidth, nChkBoxHeight);
			graphics.DrawImage(*m_chkBtn[CHKBOXID_APPS], 
				BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
				nChkBoxWidth, nChkBoxHeight);
			
			// Draw phone image
			graphics.DrawImage(*m_imgSourcePhone, 145-(int)(m_imgSourcePhone->GetWidth()/2),170, (int)(m_imgSourcePhone->GetWidth()*1.2), (int)(m_imgSourcePhone->GetHeight()*1.2));

			// Draw 'connected' item
			CString strSource;
			GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, strSource);
			if ( m_devSource!=NULL ) {
				graphics.DrawImage(*m_imgConnected, 120,140, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
			}
			m_btnBack.SetBkGnd(pDC);
			m_btnStart.SetBkGnd(pDC);

			// Draw count text
			pDC->SetBkMode(TRANSPARENT);

			if ( (m_nDisableStates&(1<<CHKBOXID_CONTACTS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strContact, &CRect(BACKUP_CHECKBOX_X+18, BACKUP_CHECKBOX_Y+55, BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_SMS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strMsgs, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y+55, BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_CALLLOGS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strCallLogs, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 20, BACKUP_CHECKBOX_Y + 55, BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 130, BACKUP_CHECKBOX_Y+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_PHOTOS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strPhotos, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3+15, BACKUP_CHECKBOX_Y+55, BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3 + 130, BACKUP_CHECKBOX_Y+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_MUSIC)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strMusics, &CRect(BACKUP_CHECKBOX_X+28, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+55, BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_VIDEOS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strVideos, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 23, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H + 55,BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+75), DT_LEFT);

			if ( (m_nDisableStates&(1<<CHKBOXID_APPS)) > 0 ) {
				pDC->SetTextColor(RGB(175,175,175));
			} else {
				pDC->SetTextColor(RGB(255,255,255));
			}
			pDC->DrawText(m_strApps, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 23, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H + 55,BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+75), DT_LEFT);
		}
	}

	return TRUE;
}

int CBackupPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKBACKUP, _T("PNG"));	

	m_imgContacts = new CGdiPlusBitmapResource;
	m_imgContacts->Load(IDB_CHKCONTACT1, _T("PNG"));

	m_imgPhotos = new CGdiPlusBitmapResource;
	m_imgPhotos->Load(IDB_CHKPHOTOS1, _T("PNG"));

	m_imgApps = new CGdiPlusBitmapResource;
	m_imgApps->Load(IDB_CHKAPPS1, _T("PNG"));

	m_imgMsgs = new CGdiPlusBitmapResource;
	m_imgMsgs->Load(IDB_CHKMSGS1, _T("PNG"));

	m_imgMusics = new CGdiPlusBitmapResource;
	m_imgMusics->Load(IDB_CHKMUSIC1, _T("PNG"));

	m_imgCallLogs = new CGdiPlusBitmapResource;
	m_imgCallLogs->Load(IDB_CHKCALLLOGS1, _T("PNG"));

	m_imgVideos = new CGdiPlusBitmapResource;
	m_imgVideos->Load(IDB_CHKVIDEOS1, _T("PNG"));
	
	m_imgSourcePhone = new CGdiPlusBitmapResource;
	m_imgSourcePhone->Load(IDB_MISPHONE, _T("PNG"));

	m_imgConnected = new CGdiPlusBitmapResource;
	m_imgConnected->Load(IDB_IMGCONNECTED, _T("PNG"));

	m_rtCheckBtn[CHKBOXID_CONTACTS] = new CRect(BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X+BACKUP_ITEM_W+14, BACKUP_CHECKBOX_Y+BACKUP_ITEM_H+14);
	m_rtCheckBtn[CHKBOXID_SMS] = new CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y+14+BACKUP_ITEM_H);
	m_rtCheckBtn[CHKBOXID_CALLLOGS] = new CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y+14+BACKUP_ITEM_H);
	m_rtCheckBtn[CHKBOXID_PHOTOS] = new CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y+14+BACKUP_ITEM_H);
	m_rtCheckBtn[CHKBOXID_MUSIC] = new CRect(BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		BACKUP_CHECKBOX_X+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+14+BACKUP_ITEM_H);
	m_rtCheckBtn[CHKBOXID_VIDEOS] = new CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H,
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+14+BACKUP_ITEM_H);
	m_rtCheckBtn[CHKBOXID_APPS] = new CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H,
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2+14+BACKUP_ITEM_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+14+BACKUP_ITEM_H);

	for ( int i=CHKBOXID_CONTACTS; i<CHKBOXIDS_COUNT; i++ ) {
		CAnimateCtrl* ctrl = new CAnimateCtrl();
		ctrl->Create(WS_CHILD, *(m_rtCheckBtn[i]), this, 0);
		ctrl->ShowWindow(SW_HIDE);
		m_anmItems[i] = ctrl;
	}

	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	
	rcCtrl.left = rect.left + 40;
	rcCtrl.right = rcCtrl.left + 38;
	rcCtrl.top = rect.top + 40;
	rcCtrl.bottom = rcCtrl.top + 60;
	m_btnBack.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_BACKBUTTON);
	m_btnBack.LoadStdImage(IDB_BTNBACK, _T("PNG"));

	rcCtrl.left = rcCtrl.right + 10;
	rcCtrl.right = rcCtrl.left + 300;
	rcCtrl.top = rcCtrl.top + 8;
	rcCtrl.bottom = rcCtrl.top + 25;
	m_backBtnRect = rcCtrl;
	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_txtTitle.SetFont(22, L"Arial", RGB(245,245,255), TRUE, 2, RGB(0,0,0));
	m_txtTitle.SetWindowText(L"Back to homepage");
	
	m_FailedRect = CRect(90,140,220,160);
	m_txtFailedSource.Create(NULL, WS_CHILD|WS_VISIBLE, m_FailedRect, this);
	m_txtFailedSource.SetFont(18, L"Arial", RGB(255,0,0), TRUE, 1, RGB(0,0,0));
	m_txtFailedSource.SetWindowTextW(L"Failed to Connect");
	m_txtFailedSource.ShowWindow(SW_HIDE);

	rcCtrl.left = rect.Width() - 223;
	rcCtrl.right = rcCtrl.left + 138;
	rcCtrl.top = rect.Height() - 100;
	rcCtrl.bottom = rcCtrl.top + 44;
	m_btnStart.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_STARTBUTTON);
	m_btnStart.LoadStdImage(IDB_BTNCOPYSTART, _T("PNG"));
	m_btnStart.LoadAltImage(IDB_BTNCOPYSTART2, _T("PNG"));
	m_btnStart.EnableButton(TRUE);

	m_btnCombo.Create(_T("Source"), WS_CHILD|WS_VISIBLE, CRect(70,455,283,147), this, IDC_COPYPAGE_SOURCECOMBO);
	m_btnCombo.SetTextColor(RGB(255,255,255));
	m_btnCombo.SetToolTipText(_T("Source Device"));
	m_btnCombo.SetSkin(IDB_CBONORMAL, IDB_CBONORMAL, IDB_CBOFOCUS, IDB_CBONORMAL, 0, IDB_CBOMASK, 0, 0, 0);

	int nItemCount = 4;
	m_lstSource.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL,
		CRect(40,185,290,285), this, IDC_BACKUP_LIST);
	m_lstSource.MoveWindow(70, 260, 184, nItemCount*48+5);

	m_lstSource.Init();
	m_lstSource.SetBkColor(RGB(35,48,55));
	m_lstSource.SetTextColor(RGB(255,255,255));
	m_lstSource.InsertColumn ( 0, _T(""), LVCFMT_LEFT, -1, -1);

	m_lstSource.SetFont(&m_fntListCtrl);
	m_lstSource.SetColumnWidth ( 0, LVSCW_AUTOSIZE_USEHEADER);

	ListView_SetExtendedListViewStyle(m_lstSource.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);

	return 0;
}


void CBackupPage::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	rollupDeviceLists();

	if (m_bListFlag)
	{
		m_lstSource.ShowWindow(SW_HIDE);
		
		m_bListFlag = FALSE;

		redrawSourceContents();
	}

	for (int i=0; i<CHKBOXIDS_COUNT; i++)
	{
		UINT nCheckedItem = (1<<i);
		if ( m_rtCheckBtn[i]->PtInRect(point) ) {
			if ( (m_nDisableStates&nCheckedItem) > 0 ) {
				continue;
			}

			if ( (m_nCheckedStates&nCheckedItem) == 0 ) {
				m_nCheckedStates |= nCheckedItem;

				//m_chkBtn[i]->DeleteObject();
				m_chkBtn[i]->Load(IDB_CHKCHECKED, _T("PNG"));
				this->GetParent()->InvalidateRect(CRect(m_rtCheckBtn[i]->left, m_rtCheckBtn[i]->top+TITLE_BAR, 
					m_rtCheckBtn[i]->left + 14, m_rtCheckBtn[i]->top + TITLE_BAR + 18));
			} else {
				m_nCheckedStates &= ~nCheckedItem;

				//m_chkBtn[i]->DeleteObject();
				m_chkBtn[i]->Load(IDB_CHKNORMAL, _T("PNG"));
				this->GetParent()->InvalidateRect(CRect(m_rtCheckBtn[i]->left, m_rtCheckBtn[i]->top+TITLE_BAR, 
					m_rtCheckBtn[i]->left + 14, m_rtCheckBtn[i]->top + TITLE_BAR + 18));
			}
		}
	}

	CString phoneName;
	GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, phoneName);
	if ( m_FailedRect.PtInRect(point)==TRUE && m_devSource==NULL )
	{
		CAlert* alertDlg = new CAlert();
		alertDlg->DoModal();
	}

	CWnd::OnLButtonDown(nFlags, point);
}


HBRUSH CBackupPage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_COPYPAGE_BACKBUTTON:  
			m_btnBack.SetCtlColor(m_btnBack.GetDC());
			break;  
		case IDC_COPYPAGE_STARTBUTTON:  
			m_btnStart.SetCtlColor(m_btnStart.GetDC());
			break;  
		default:  
			break;  
		}  
	}
	return NULL;
}

void CBackupPage::OnClickBtnBack(void)
{
	this->ShowWindow(SW_HIDE);
	m_pParent->m_pStartPage->ShowWindow(SW_SHOW);
}

void CBackupPage::OnClickSourceList(NMHDR* pNMHDR, LRESULT* pResult)
{
	OnClickBtnSourceCombo();

	CString szSelDisplayName = _T("");
	int nSelIndex = m_lstSource.GetSelectionMark();
	if ( nSelIndex >= 0 ) {
		// get the selected display name.
		szSelDisplayName = m_lstSource.GetItemText(nSelIndex, 0);
	} else {
		// if there is no selection, just return.
		return;
	}

	CDeviceTempl *pDev = NULL;
	CString szDevID;

	// get the lock of devices list
	CGlobal::g_lockDevices.Lock();

	POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
	while ( pos != NULL ) {
		CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, pDev);

		// find the device which has the selected name.
		if ( pDev->getDisplayName().Compare(szSelDisplayName) == 0 ) {
			m_devSource = pDev;
			m_szSrcDisplayName = szSelDisplayName;

			selectSourceDevice();
			refreshSourceDeviceList();
			break;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();
}

void CBackupPage::selectSourceDevice()
{
	if ( m_devSource == NULL ) {
		POSITION pos;
		CString szDevID;

		// get the lock of devices list
		CGlobal::g_lockDevices.Lock();

		pos = CGlobal::g_arrDevices.GetStartPosition();
		while ( pos != NULL ) {
			CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, m_devSource);

			m_szSrcDisplayName = m_devSource->getDisplayName();

			break;
		}

		// release the lock of devices list
		CGlobal::g_lockDevices.Unlock();

		m_nCheckedStates = BACKUP_ITEM_NONE;
		m_nDisableStates = BACKUP_ITEM_ALL;

		for ( int i=0; i<CHKBOXIDS_COUNT; i++ ) {
			m_chkBtn[i]->Load(IDB_CHKNORMAL, _T("PNG"));
		}
	}

	refreshDeviceImage();

	refreshDeviceName();

	// refresh count infos
	ResetSourceCounts();	
}

void CBackupPage::OnClickBtnSourceCombo()
{
	if ( !m_bListFlag && m_lstSource.GetItemCount()>0 )
	{
		m_bListFlag = TRUE;
		m_lstSource.ShowWindow(SW_SHOW);
	}
	else
	{
		m_bListFlag = FALSE;
		m_lstSource.ShowWindow(SW_HIDE);

		redrawSourceContents();
	}
}

void CBackupPage::SetPhoneImg(int phoneResource)
{
	m_imgSourcePhone->Load(phoneResource, _T("PNG"));

	redrawSourceContents();
}

void CBackupPage::OnClickBtnStart(void)
{
	// check device
	if ( m_devSource == NULL ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("The source device is not selected."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	if ( m_nCheckedStates == BACKUP_ITEM_NONE ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("No selected items to be backed up."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	sendBackupRequest();

	m_pProgDlg = new CProgressDlg(_T("Backup Progress"), _T("Backing up data...."));
	m_pProgDlg->DoModal();

// 	m_pProgDlg->Create(IDD_PROGRESSDLG, this);
// 	m_pProgDlg->SetProgressMaxValue(100);
// 	m_pProgDlg->ShowWindow(SW_SHOW);
// 	m_pProgDlg->CenterWindow();
	/*if(IDCANCEL == progressDlg->DoModal())
	{
		CCopyCompleteDlg *completeDlg = new CCopyCompleteDlg();
		completeDlg->DoModal();
	}*/
		
	/*CString strDest, strSource;

	GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, strSource);

	if(strSource == _T("Source"))
		return;

	//if ( !CheckDeviceState(strSource) ) {
	//	return;
	//}

	bool flag = false;
	for(int i = 0; i < 7; i ++)
	{
		if(m_bCheckState[i] == TRUE)
		{
			flag = true;
			break;
		}
	}
	if(!flag)
		return;
	CProgressDlg *progressDlg = new CProgressDlg(_T("Backup Progress"), _T("Backing up data...."));
	if(IDOK == progressDlg->DoModal())
	{
		CCopyCompleteDlg *completeDlg = new CCopyCompleteDlg();
		completeDlg->DoModal();
	}*/
}

void CBackupPage::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if(m_backBtnRect.PtInRect(point) == TRUE)
		OnClickBtnBack();
	CWnd::OnLButtonUp(nFlags, point);
}

void CBackupPage::clearContentCounts()
{
	m_strContact = _T("Contacts(0)");
	m_strMsgs = _T("Text Messages(0)");
	m_strCallLogs = _T("Call logs(0)");
	m_strPhotos = _T("Photos(0)");
	m_strMusics = _T("Music(0)");
	m_strVideos = _T("Videos(0)");
	m_strApps = _T("Apps(0)");

	redrawContactsCount();
	redrawSmsCount();
	redrawCallLogsCount();
	redrawPhotosCount();
	redrawMusicCount();
	redrawVideosCount();
	redrawAppsCount();
}

void CBackupPage::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);
}

void CBackupPage::onDeviceAdded(LPCTSTR i_szNewDevID)
{
	selectSourceDevice();

	refreshSourceDeviceList();
}

void CBackupPage::onDeviceRemoved(LPCTSTR i_szDisplayName)
{
	// update devices list
	if ( m_szSrcDisplayName.Compare(i_szDisplayName) == 0 ) {
		m_devSource = NULL;
		m_szSrcDisplayName = _T("");
	}

	selectSourceDevice();

	refreshSourceDeviceList();
}

void CBackupPage::redrawSourceContents()
{
	// erase background
	CRect rtSrc(46,130,283,455);

	drawBackBitmap(rtSrc);

	// draw source contents
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);

	// draw phone image
	graphics.DrawImage(*m_imgSourcePhone, 145-(int)(m_imgSourcePhone->GetWidth()/2),170, 
		(int)(m_imgSourcePhone->GetWidth()*1.2), (int)(m_imgSourcePhone->GetHeight()*1.2));

	CString strSource;
	GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, strSource);
	if ( m_devSource != NULL )
	{
		graphics.DrawImage(*m_imgConnected, 120,140, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
	}

	if (m_txtFailedSource.IsWindowVisible())
	{
		m_txtFailedSource.Invalidate(TRUE);
	}
}


void CBackupPage::redrawContactsCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_CONTACTS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strContact, &CRect(BACKUP_CHECKBOX_X+18, BACKUP_CHECKBOX_Y+55, 
		BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgContacts, 
		BACKUP_CHECKBOX_X + 25, BACKUP_CHECKBOX_Y, 
		m_imgContacts->GetWidth(), m_imgContacts->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_CONTACTS], 
		BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawSmsCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_SMS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strMsgs, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y+55, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgMsgs, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 25, BACKUP_CHECKBOX_Y, 
		m_imgMsgs->GetWidth(), m_imgMsgs->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_SMS], 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawCallLogsCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 130, BACKUP_CHECKBOX_Y+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_CALLLOGS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strCallLogs, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 20, BACKUP_CHECKBOX_Y + 55, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 130, BACKUP_CHECKBOX_Y+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgCallLogs, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2 + 25, BACKUP_CHECKBOX_Y, 
		m_imgCallLogs->GetWidth(), m_imgCallLogs->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_CALLLOGS], 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*2, BACKUP_CHECKBOX_Y, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawPhotosCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3, BACKUP_CHECKBOX_Y, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3 + 130, BACKUP_CHECKBOX_Y+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_PHOTOS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strPhotos, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3+15, BACKUP_CHECKBOX_Y+55, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3 + 130, BACKUP_CHECKBOX_Y+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgPhotos, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3 + 25, BACKUP_CHECKBOX_Y, 
		m_imgPhotos->GetWidth(), m_imgPhotos->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_PHOTOS], 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W*3, BACKUP_CHECKBOX_Y, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawMusicCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_MUSIC)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strMusics, &CRect(BACKUP_CHECKBOX_X+28, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+55, 
		BACKUP_CHECKBOX_X+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgMusics, 
		BACKUP_CHECKBOX_X + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_imgMusics->GetWidth(), m_imgMusics->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_MUSIC], 
		BACKUP_CHECKBOX_X, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawVideosCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_VIDEOS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strVideos, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 23, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H + 55,
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W+130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgVideos, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_imgVideos->GetWidth(), m_imgVideos->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_VIDEOS], 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CBackupPage::redrawAppsCount()
{
	drawBackBitmap(CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_APPS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strApps, &CRect(BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 23, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H + 55,
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 130, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H+70), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgApps, 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2 + 25, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_imgApps->GetWidth(), m_imgApps->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_APPS], 
		BACKUP_CHECKBOX_X + BACKUP_CHECKBOX_W * 2, BACKUP_CHECKBOX_Y + BACKUP_CHECKBOX_H, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}


void CBackupPage::refreshSourceDeviceList()
{
	// update devices list
	m_lstSource.SetRedraw(FALSE);

	m_lstSource.DeleteAllItems();

	CString szDevID;
	CDeviceTempl *pDev;
	int nInsertPos = 0;

	// get the lock of devices list
	CGlobal::g_lockDevices.Lock();

	POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
	while ( pos != NULL ) {
		CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, pDev);

		if ( pDev != m_devSource ) {
			CString szDevDispName = pDev->getDisplayName();

			m_lstSource.InsertItem(nInsertPos, szDevDispName);

			nInsertPos++;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();

	m_lstSource.SetRedraw(TRUE);
}

void CBackupPage::refreshDeviceImage()
{
	if ( m_devSource != NULL ) {
		UINT resID = m_devSource->getDeviceImageResID();
		SetPhoneImg(resID);
	} else {
		SetPhoneImg(IDB_MISPHONE);
	}
}

void CBackupPage::refreshDeviceName()
{
	if ( m_devSource != NULL ) {
		m_btnCombo.SetWindowText( m_devSource->getDisplayName() );
	} else {
		m_btnCombo.SetWindowText( DEFAULT_SOURCE_DEVICE );
	}
}

void CBackupPage::rollupDeviceLists()
{
	m_lstSource.ShowWindow(SW_HIDE);
	
	redrawSourceContents();
}

void CBackupPage::sendCountInfosRequest()
{
	if ( m_pGetCountsInfoTask == NULL ) {
		m_pGetCountsInfoTask = (CGetCountsInfoTask*)AfxBeginThread(RUNTIME_CLASS(CGetCountsInfoTask), 
			THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);

		if ( m_pGetCountsInfoTask != NULL ) {
			m_pGetCountsInfoTask->ResumeThread();
		}
	}

	if ( m_pGetCountsInfoTask != NULL ) {
		m_pGetCountsInfoTask->PostThreadMessage ( MSG_SET_TARGET_DEVICE, (WPARAM)m_devSource, (LPARAM)NULL );

		m_pGetCountsInfoTask->PostThreadMessage ( MSG_GET_COUNTS_INFO, (WPARAM)NULL, (LPARAM)NULL );
	}
}

void CBackupPage::sendBackupRequest()
{
	if ( m_pBackupTask == NULL ) {
		m_pBackupTask = (CBackupTask *)AfxBeginThread(RUNTIME_CLASS(CBackupTask), 
			THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);

		if ( m_pBackupTask != NULL ) {
			m_pBackupTask->ResumeThread();
		}
	}

	if ( m_pBackupTask != NULL ) {
		m_pBackupTask->PostThreadMessage ( MSG_BACKUP_SET_SOURCE_DEVICE, (WPARAM)m_devSource, (LPARAM)NULL );
		m_pBackupTask->PostThreadMessage ( MSG_DO_BACKUP, (WPARAM)m_nCheckedStates, (LPARAM)NULL );
	}
}

void CBackupPage::onContactsCountChanged(int i_nContactsCount)
{
	SetAnimationVisible(CHKBOXID_CONTACTS, FALSE);

	if ( i_nContactsCount == 0 ) {
		m_chkBtn[CHKBOXID_CONTACTS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_CONTACTS);
	} else {
		m_chkBtn[CHKBOXID_CONTACTS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_CONTACTS);
	}
	m_strContact.Format(_T("Contacts(%d)"), i_nContactsCount);

	redrawContactsCount();
}

void CBackupPage::onSmsCountChanged(int i_nSmsCount)
{
	SetAnimationVisible(CHKBOXID_SMS, FALSE);

	if ( i_nSmsCount == 0 ) {
		m_chkBtn[CHKBOXID_SMS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_SMS);
	} else {
		m_chkBtn[CHKBOXID_SMS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_SMS);
	}
	m_strMsgs.Format(_T("Text Messages(%d)"), i_nSmsCount);

	redrawSmsCount();
}

void CBackupPage::onCallLogsCountChanged(int i_nCallLogsCount)
{
	SetAnimationVisible(CHKBOXID_CALLLOGS, FALSE);

	if ( i_nCallLogsCount == 0 ) {
		m_chkBtn[CHKBOXID_CALLLOGS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_CALLLOGS);
	} else {
		m_chkBtn[CHKBOXID_CALLLOGS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_CALLLOGS);
	}
	m_strCallLogs.Format(_T("Call Logs(%d)"), i_nCallLogsCount);

	redrawCallLogsCount();
}

void CBackupPage::onPhotosCountChanged(int i_nPhotosCount)
{
	SetAnimationVisible(CHKBOXID_PHOTOS, FALSE);

	if ( i_nPhotosCount == 0 ) {
		m_chkBtn[CHKBOXID_PHOTOS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_PHOTOS);
	} else {
		m_chkBtn[CHKBOXID_PHOTOS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_PHOTOS);
	}
	m_strPhotos.Format(_T("Photos(%d)"), i_nPhotosCount);

	redrawPhotosCount();
}

void CBackupPage::onMusicCountChanged(int i_nMusicCount)
{
	SetAnimationVisible(CHKBOXID_MUSIC, FALSE);

	if ( i_nMusicCount == 0 ) {
		m_chkBtn[CHKBOXID_MUSIC]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_MUSIC);
	} else {
		m_chkBtn[CHKBOXID_MUSIC]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_MUSIC);
	}
	m_strMusics.Format(_T("Music(%d)"), i_nMusicCount);

	redrawMusicCount();
}

void CBackupPage::onVideosCountChanged(int i_nVideosCount)
{
	SetAnimationVisible(CHKBOXID_VIDEOS, FALSE);

	if ( i_nVideosCount == 0 ) {
		m_chkBtn[CHKBOXID_VIDEOS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_VIDEOS);
	} else {
		m_chkBtn[CHKBOXID_VIDEOS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_VIDEOS);
	}
	m_strVideos.Format(_T("Videos(%d)"), i_nVideosCount);

	redrawVideosCount();
}

void CBackupPage::onAppsCountChanged(int i_nAppsCount)
{
	SetAnimationVisible(CHKBOXID_APPS, FALSE);

	if ( i_nAppsCount == 0 ) {
		m_chkBtn[CHKBOXID_APPS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_APPS);
	} else {
		m_chkBtn[CHKBOXID_APPS]->Load(IDB_CHKNORMAL, _T("PNG"));
		m_nDisableStates &= ~(1<<CHKBOXID_APPS);
	}
	m_strApps.Format(_T("Apps(%d)"), i_nAppsCount);

	redrawAppsCount();
}

void CBackupPage::onBackupProgress(BOOL i_bCompleteness, int i_nProgress)
{
	if ( m_pProgDlg != NULL ) {
		m_pProgDlg->DrawPercent(i_nProgress);

		if ( i_bCompleteness==TRUE && i_nProgress==100 ) {
			// remove the progress window
			m_pProgDlg->ShowWindow(SW_HIDE);
			//m_pProgDlg->DestroyWindow();
			//delete m_pProgDlg;
			//m_pProgDlg = NULL;

			// notify completion
			CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, 
				_T("The selected items was backed up successfully."), MESSAGE_TYPE_INFORMATION);
			dlgMsg->DoModal();
		}
	}
}

void CBackupPage::exitCurrentJob()
{
	if ( m_pGetCountsInfoTask != NULL ) {
		m_pGetCountsInfoTask->ExitInstance();
		WaitForSingleObject(m_pGetCountsInfoTask->m_hThread, 0);

		delete m_pGetCountsInfoTask;
		m_pGetCountsInfoTask = NULL;
	}

	if ( m_pBackupTask != NULL ) {
		m_pBackupTask->ExitInstance();
		WaitForSingleObject(m_pBackupTask->m_hThread, 0);

		delete m_pBackupTask;
		m_pBackupTask = NULL;
	}
}

void CBackupPage::ResetSourceCounts()
{
	clearContentCounts();

	if ( m_devSource != NULL ) {
		sendCountInfosRequest();

		clearContentCounts();
		for ( int i=CHKBOXID_CONTACTS; i<CHKBOXIDS_COUNT; i++ )
		{
			SetAnimationVisible(i, TRUE);
		}

		m_btnStart.EnableButton(FALSE);
		m_btnStart.Invalidate(TRUE);
	} 
}

void CBackupPage::SetAnimationVisible(int index, BOOL show)
{
	CAnimateCtrl* ctrl = m_anmItems[index];

	if (show)
	{
		ctrl->Open(IDR_PROGRESS);
		ctrl->ShowWindow(SW_SHOW);
		ctrl->Play(0, -1, -1);
		m_countItems[index] = TRUE;
	}
	else
	{
		ctrl->Stop();
		ctrl->ShowWindow(SW_HIDE);
		m_countItems[index] = FALSE;

		BOOL bAll = TRUE;
		for ( int i=CHKBOXID_CONTACTS; i<CHKBOXIDS_COUNT; i++ )
		{
			if (m_countItems[i] == TRUE)
				bAll = FALSE;
		}
		if (bAll)
		{
			m_btnStart.EnableButton(TRUE);
			m_btnStart.Invalidate(TRUE);
		}
	}
}
