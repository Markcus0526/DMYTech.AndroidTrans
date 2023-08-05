// RestorePage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "RestorePage.h"
#include "USBDebugDlg.h"
#include "Alert.h"
#include "ConfirmDlg.h"
#include "ProgressDlg.h"
#include "CopyCompleteDlg.h"
#include "EraseProcess.h"
#include "MessageDlg.h"
#include "Global.h"
#include "MyBackupPackageManager.h"
#include "MyBackupPackage.h"

// CRestorePage

IMPLEMENT_DYNAMIC(CRestorePage, CPageBase)

CRestorePage::CRestorePage(CMobileToolsDlg *pParent)
	: CPageBase(pParent, RESTOREPAGE_WINDOWCLASS)
{
	m_strApps = CString("Apps(0)");
	m_strContact = CString("Contacts(0)");
	m_strMusics = CString("Music(0)");
	m_strVideos = CString("Videos(0)");
	m_strPhotos = CString("Photos(0)");
	m_strMsgs = CString("Text Messages(0)");
	m_strCallLogs = CString("Call logs(0)");
	m_bMainListFlag = FALSE;
	m_bListContentFlag = FALSE;

	m_pRestoreTask = NULL;

	m_devDest = NULL;
	m_szDstDisplayName = _T("");

	m_pBackupPackage = NULL;
}

CRestorePage::~CRestorePage()
{
}


BEGIN_MESSAGE_MAP(CRestorePage, CPageBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(IDC_BTN_RESTOREPAGE_DESTDEV, OnClickBtnDestDev)
	ON_COMMAND(IDC_BTN_RESTOREPAGE_BACKUPTYPE, OnClickBtnBackupType)
	ON_COMMAND(IDC_BTN_RESTOREPAGE_START, OnClickBtnStart)
	ON_COMMAND(IDC_BTN_RESTOREPAGE_BACK, OnClickBtnBack)
	ON_NOTIFY(NM_CLICK, IDC_LST_RESTOREPAGE_BACKUPTYPE, OnClickBackupTypeList)
	ON_NOTIFY(NM_CLICK, IDC_LST_RESTOREPAGE_BACKUPFILE, OnClickBackupFileList)
	ON_NOTIFY(NM_CLICK, IDC_LST_RESTOREPAGE_DESTDEV, OnClickDestList)
	ON_WM_MOUSEMOVE()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


void CRestorePage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	m_btnStart.Invalidate();
}

void CRestorePage::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);

	if ( bShow == TRUE ) {
		for(int i=0; i<CHKBOXIDS_COUNT; i++)
		{
			m_chkBtn[i] = new CGdiPlusBitmapResource;
			m_chkBtn[i]->Load(IDB_CHKDISABLED, _T("PNG"));
		}

		m_chkClearTarget = new CGdiPlusBitmapResource;
		m_chkClearTarget->Load(IDB_CHKNORMAL, _T("PNG"));

		m_nCheckedStates = BACKUP_ITEM_NONE;
		m_nDisableStates = BACKUP_ITEM_ALL;
		m_bChkClearTarget = FALSE;

		m_lstDest.ShowWindow(SW_HIDE);

		m_bDestFlag = FALSE;

		m_lstBackupFiles.ShowWindow(SW_HIDE);
		m_lstBackupType.ShowWindow(SW_HIDE);

		m_bMainListFlag = FALSE;

		selectDestDevice();
		refreshDestDeviceList();

		refreshBackupFileList();
	}
}


BOOL CRestorePage::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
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

		//Contacts, Photos, apps, msgs, musics, calllogs, videos
		graphics.DrawImage(*m_imgContacts, COPY_CHECKBOX_X, COPY_CHECKBOX_Y,m_imgContacts->GetWidth(), m_imgContacts->GetHeight());
		graphics.DrawImage(*m_imgMsgs, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y,m_imgMsgs->GetWidth(), m_imgMsgs->GetHeight());
		graphics.DrawImage(*m_imgCallLogs, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y,m_imgCallLogs->GetWidth(), m_imgCallLogs->GetHeight());
		graphics.DrawImage(*m_imgPhotos, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgPhotos->GetWidth(), m_imgPhotos->GetHeight());
		graphics.DrawImage(*m_imgMusics, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgMusics->GetWidth(), m_imgMusics->GetHeight());
		graphics.DrawImage(*m_imgVideos, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgVideos->GetWidth(), m_imgVideos->GetHeight());
		graphics.DrawImage(*m_imgApps, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2,m_imgApps->GetWidth(), m_imgApps->GetHeight());

		graphics.DrawImage(*m_chkBtn[CHKBOXID_CONTACTS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y+3, 
			m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_SMS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y+3, 
			m_chkBtn[CHKBOXID_SMS]->GetWidth(), m_chkBtn[CHKBOXID_SMS]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_CALLLOGS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y+3, 
			m_chkBtn[CHKBOXID_CALLLOGS]->GetWidth(), m_chkBtn[CHKBOXID_CALLLOGS]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_PHOTOS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
			m_chkBtn[CHKBOXID_PHOTOS]->GetWidth(), m_chkBtn[CHKBOXID_PHOTOS]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_MUSIC], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
			m_chkBtn[CHKBOXID_MUSIC]->GetWidth(), m_chkBtn[CHKBOXID_MUSIC]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_VIDEOS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
			m_chkBtn[CHKBOXID_VIDEOS]->GetWidth(), m_chkBtn[CHKBOXID_VIDEOS]->GetHeight());
		graphics.DrawImage(*m_chkBtn[CHKBOXID_APPS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2+3, 
			m_chkBtn[CHKBOXID_APPS]->GetWidth(), m_chkBtn[CHKBOXID_APPS]->GetHeight());

		graphics.DrawImage(*m_chkClearTarget, 605,385,14,14);

		graphics.DrawImage(*m_imgDestPhone, 680-(m_imgDestPhone->GetWidth()/2),150, m_imgDestPhone->GetWidth(), m_imgDestPhone->GetHeight());

		CString strDest;
		GetDlgItemText(IDC_BTN_RESTOREPAGE_DESTDEV, strDest);

		if ( m_devDest != NULL ) {
			graphics.DrawImage(*m_imgConnected, 640,360, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
		}

		CString strBackupType;
		GetDlgItemText(IDC_BTN_RESTOREPAGE_BACKUPTYPE, strBackupType);
		if(strBackupType == _T("iTunes Musics"))
			graphics.DrawImage(*m_backCbo, 126,145, m_backCbo->GetWidth(), m_backCbo->GetHeight());
		m_btnBack.SetBkGnd(pDC);
		m_btnStart.SetBkGnd(pDC);

		pDC->SetBkMode(TRANSPARENT);

		if ( (m_nDisableStates&(1<<CHKBOXID_CONTACTS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strContact, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W-25,COPY_CHECKBOX_Y+20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_PHOTOS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strPhotos, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W-25,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_APPS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strApps, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2, COPY_CHECKBOX_X+COPY_CHECKBOX_W-25,COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_SMS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strMsgs, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W+25, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25,COPY_CHECKBOX_Y+20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_MUSIC)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strMusics, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25,COPY_CHECKBOX_Y + COPY_CHECKBOX_H +20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_CALLLOGS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strCallLogs, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2 +25, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3,COPY_CHECKBOX_Y+20), DT_LEFT);

		if ( (m_nDisableStates&(1<<CHKBOXID_VIDEOS)) > 0 ) {
			pDC->SetTextColor(RGB(175,175,175));
		} else {
			pDC->SetTextColor(RGB(255,255,255));
		}
		pDC->DrawText(m_strVideos, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20), DT_LEFT);
	}
	return TRUE;
}

HBRUSH CRestorePage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_BTN_RESTOREPAGE_BACK:  
			m_btnBack.SetCtlColor(m_btnBack.GetDC());
			break;  
		case IDC_BTN_RESTOREPAGE_START:  
			m_btnStart.SetCtlColor(m_btnStart.GetDC());
			break;  
		case IDC_IMG_RESTOREPAGE_ARROW:
			m_imgArrow.SetCtlColor(m_imgArrow.GetDC());
			break;
		case IDC_BTN_RESTOREPAGE_ADD:
			m_btnAdd.SetCtlColor(m_btnAdd.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}

int CRestorePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	ntem = 1;

	// TODO:  Add your specialized creation code here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKPHONECOPY, _T("PNG"));	

	m_imgContacts = new CGdiPlusBitmapResource;
	m_imgContacts->Load(IDB_IMGCONTACTS, _T("PNG"));

	m_imgPhotos = new CGdiPlusBitmapResource;
	m_imgPhotos->Load(IDB_IMGPHOTOS, _T("PNG"));

	m_imgApps = new CGdiPlusBitmapResource;
	m_imgApps->Load(IDB_IMGAPPS, _T("PNG"));

	m_imgMsgs = new CGdiPlusBitmapResource;
	m_imgMsgs->Load(IDB_IMGMSGS, _T("PNG"));

	m_imgMusics = new CGdiPlusBitmapResource;
	m_imgMusics->Load(IDB_IMGMUSICS, _T("PNG"));

	m_imgCallLogs = new CGdiPlusBitmapResource;
	m_imgCallLogs->Load(IDB_IMGCALLLOGS, _T("PNG"));

	m_imgVideos = new CGdiPlusBitmapResource;
	m_imgVideos->Load(IDB_IMGVIDEOS, _T("PNG"));

	m_imgDestPhone = new CGdiPlusBitmapResource;
	m_imgDestPhone->Load(IDB_MISPHONE, _T("PNG"));

	m_imgConnected = new CGdiPlusBitmapResource;
	m_imgConnected->Load(IDB_IMGCONNECTED, _T("PNG"));

	m_backCbo = new CGdiPlusBitmapResource;
	m_backCbo->Load(IDB_BACKCOMBO, _T("PNG"));

	m_rtCheckBtn[CHKBOXID_CONTACTS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_SMS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W-20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_CALLLOGS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2 -20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_PHOTOS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20);
	m_rtCheckBtn[CHKBOXID_MUSIC] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20);
	m_rtCheckBtn[CHKBOXID_VIDEOS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20);
	m_rtCheckBtn[CHKBOXID_APPS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20);

	m_rtChkClearTarget = new CRect(605,385,780,400);

	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	
	rcCtrl.left = rect.left + 40;
	rcCtrl.right = rcCtrl.left + 38;
	rcCtrl.top = rect.top + 40;
	rcCtrl.bottom = rcCtrl.top + 60;
	m_btnBack.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_BTN_RESTOREPAGE_BACK);
	m_btnBack.LoadStdImage(IDB_BTNBACK, _T("PNG"));

	rcCtrl.left = rcCtrl.right + 10;
	rcCtrl.right = rcCtrl.left + 300;
	rcCtrl.top = rcCtrl.top + 8;
	rcCtrl.bottom = rcCtrl.top + 25;
	m_backBtnRect = rcCtrl;
	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_BACKBUTTON);
	m_txtTitle.SetFont(22, L"Arial", RGB(245,245,255), TRUE, 2, RGB(0,0,0));
	m_txtTitle.SetWindowText(L"Back to homepage");
	
	m_FailedRect = CRect(620, 360,750, 380);

	m_txtFailedDest.Create(NULL, WS_CHILD|WS_VISIBLE, m_FailedRect, this);
	m_txtFailedDest.SetFont(18, L"Arial", RGB(255,0,0), TRUE, 2, RGB(0,0,0));
	m_txtFailedDest.SetWindowText(L"Failed to Connect");
	m_txtFailedDest.ShowWindow(SW_HIDE);

	m_txtClearChk.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(625, 383, 780, 400), this);
	m_txtClearChk.SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_txtClearChk.SetWindowText(L"Clear data before copy");

	rcCtrl.left = rect.Width() - 223;
	rcCtrl.right = rcCtrl.left + 138;
	rcCtrl.top = rect.Height() - 100;
	rcCtrl.bottom = rcCtrl.top + 44;
	m_btnStart.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_BTN_RESTOREPAGE_START);
	m_btnStart.LoadStdImage(IDB_BTNCOPYSTART, _T("PNG"));
	m_btnStart.LoadAltImage(IDB_BTNCOPYSTART2, _T("PNG"));
	m_btnStart.EnableButton(TRUE);
	
	rcCtrl.left = (rect.Width() - 139) / 2;
	rcCtrl.right = rcCtrl.left + 139;
	rcCtrl.top = (rect.Height() - 65) / 2;
	rcCtrl.bottom = rcCtrl.top + 65;
	m_imgArrow.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_IMG_RESTOREPAGE_ARROW);
	m_imgArrow.LoadStdImage(IDB_IMGARROW, _T("PNG"));
	m_imgArrow.LoadAltImage(IDB_IMGARROW1, _T("PNG"));
	m_imgArrow.ShowWindow(SW_SHOW);

	CRect rtBtnAdd = new CRect(126+((m_backCbo->GetWidth()-82)/2),320,126+((m_backCbo->GetWidth()-82)/2)+82, 350);
	m_btnAdd.Create(NULL, WS_CHILD|WS_VISIBLE, rtBtnAdd, this, IDC_BTN_RESTOREPAGE_ADD);
	m_btnAdd.LoadStdImage(IDB_BTNCANCEL1, _T("PNG"));
	m_btnAdd.SetFont(16, L"Arial", RGB(255,255,255));
	m_btnAdd.SetButtonText(CString("Add"));
	m_btnAdd.ShowWindow(SW_HIDE);

	m_txtNoFiles.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(155,220,285,370), this);
	m_txtNoFiles.SetFont(15, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_txtNoFiles.SetWindowText(L"No iTunes Music Files. \n\n Please Back First");
	m_txtNoFiles.ShowWindow(SW_HIDE);

	drawBackupTypeList();

	m_btnDestCombo.Create(_T("Destination"),WS_CHILD|WS_VISIBLE, CRect(585,105,768,147), this, IDC_BTN_RESTOREPAGE_DESTDEV);
	m_btnDestCombo.SetTextColor(RGB(255,255,255));
	m_btnDestCombo.SetSkin(IDB_CBONORMAL,IDB_CBONORMAL,IDB_CBOFOCUS,IDB_CBONORMAL,0,IDB_CBOMASK,0,0,0);
	
	int nItemCount = 4;
	m_lstDest.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL,
		CRect(40,185,290,285), this, IDC_LST_RESTOREPAGE_DESTDEV);
	m_lstDest.MoveWindow(586, 148, 182, 215);

	m_lstDest.Init();
	m_lstDest.SetBkColor(RGB(35,48,55));
	m_lstDest.SetTextColor(RGB(255,255,255));
	m_lstDest.InsertColumn ( 0, _T(""), LVCFMT_LEFT, -1, -1);

	m_lstDest.SetFont(&m_fntListCtrl);
	m_lstDest.SetColumnWidth ( 0, LVSCW_AUTOSIZE_USEHEADER);

	ListView_SetExtendedListViewStyle(m_lstDest.m_hWnd, LVS_EX_FULLROWSELECT | LVS_EX_HEADERDRAGDROP);

	return 0;
}

void CRestorePage::OnClickBtnBack(void)
{
	this->ShowWindow(SW_HIDE);
	m_pParent->m_pStartPage->ShowWindow(SW_SHOW);
}

void CRestorePage::redrawDestContents(void)
{
	// erase background
	CRect rtDstList;
	m_lstDest.GetWindowRect(&rtDstList);

	ScreenToClient(&rtDstList);
	rtDstList.right += 18;
	rtDstList.bottom += 40;

	drawBackBitmap(rtDstList);

	// draw source contents
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);

	// draw phone image
	graphics.DrawImage(*m_imgDestPhone, 680-(m_imgDestPhone->GetWidth()/2),150, m_imgDestPhone->GetWidth(), m_imgDestPhone->GetHeight());

	if ( m_devDest != NULL )
	{
		graphics.DrawImage(*m_imgConnected, 640,360, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
	}

	if (m_txtFailedDest.IsWindowVisible())
	{
		m_txtFailedDest.Invalidate(TRUE);
	}

	graphics.DrawImage(*m_chkClearTarget, 605,385,14,14);
	m_txtClearChk.Invalidate(FALSE);
}

void CRestorePage::OnClickBtnDestDev(void)
{
	if ( !m_bDestFlag && m_lstDest.GetItemCount()>0 )
	{
		m_bDestFlag = TRUE;
		m_lstDest.ShowWindow(SW_SHOW);
	}
	else
	{
		m_bDestFlag = FALSE;
		m_lstDest.ShowWindow(SW_HIDE);

		redrawDestContents();
	}
}

void CRestorePage::SetDestPhoneImg(int phoneResource)
{
	m_imgDestPhone->Load(phoneResource, _T("PNG"));
	redrawDestContents();

	//POSITION pos = m_lstDest.GetFirstSelectedItemPosition();
	//int nIndex = m_lstDest.GetNextSelectedItem(pos);///; + m_lstDest.m_SkinVerticleScrollbar.nCurrentPos;
	/*if(!CheckDeviceState(m_pParent->arr_phoneNames[nIndex]))
	{
		COpenUSBDebug *usbDebugDlg = new COpenUSBDebug();
		usbDebugDlg->DoModal();
		m_txtFailedDest.ShowWindow(SW_SHOW);
	}
	else
		m_txtFailedDest.ShowWindow(SW_HIDE);*/

}

void CRestorePage::sendRestoreRequest()
{
	if ( m_pRestoreTask == NULL ) {
		m_pRestoreTask = (CRestoreTask *)AfxBeginThread(RUNTIME_CLASS(CRestoreTask), 
			THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);

		if ( m_pRestoreTask != NULL ) {
			m_pRestoreTask->ResumeThread();
		}
	}

	if ( m_pRestoreTask != NULL ) {
		m_pRestoreTask->PostThreadMessage ( MSG_RESTORE_SET_DEST_DEVICE, (WPARAM)m_devDest, (LPARAM)NULL );
		m_pRestoreTask->PostThreadMessage ( MSG_DO_RESTORE, (WPARAM)m_nCheckedStates, (LPARAM)m_pBackupPackage );
	}
}

void CRestorePage::OnClickBtnStart(void)
{
	// check device
	if ( m_devDest == NULL ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("The target device is not selected."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	if ( m_nCheckedStates == BACKUP_ITEM_NONE ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("No selected items to be restored."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	sendRestoreRequest();

	m_pProgDlg = new CProgressDlg(_T("Restore Progress"), _T("Restoring data...."));
	m_pProgDlg->DoModal();

// 	m_pProgDlg->Create(IDD_PROGRESSDLG, this);
// 	m_pProgDlg->SetProgressMaxValue(100);
// 	m_pProgDlg->ShowWindow(SW_SHOW);
// 	m_pProgDlg->CenterWindow();

	
	/*CString strDest, strBackupType;
	GetDlgItemText(IDC_BTN_RESTOREPAGE_BACKUPTYPE, strBackupType);
	GetDlgItemText(IDC_BTN_RESTOREPAGE_DESTDEV, strDest);
	if(strBackupType == _T("Backup Type") || strDest == _T("Destination"))
		return;
	if(!CheckDeviceState(strBackupType) || !CheckDeviceState(strDest))
		return;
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
	if(m_bCheckState[7] == TRUE)
	{
		CConfirmDlg * confirmDlg = new CConfirmDlg();
		if(IDCANCEL == confirmDlg->DoModal())
			return;
		else
		{
			CEraseProcess *eraseDlg = new CEraseProcess();
			eraseDlg->DoModal();
		}
	}
	CProgressDlg *progressDlg = new CProgressDlg(_T("Restoring Progress"), _T("Restoring data..."));
	if(IDOK == progressDlg->DoModal())
	{
		CCopyCompleteDlg *completeDlg = new CCopyCompleteDlg();
		completeDlg->DoModal();
	}*/
}

bool CRestorePage::CheckDeviceState(CString deviceName)
{
	//if(deviceName == _T("lg")||deviceName == _T("nokia") || deviceName== _T("motorola"))
		return false;
	//else
	//	return true;
}


void CRestorePage::clearContentCounts()
{
	m_strContact =_T("Contacts(0)");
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


void CRestorePage::redrawContactsCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W-25, COPY_CHECKBOX_Y+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_CONTACTS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strContact, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W-25,COPY_CHECKBOX_Y+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgContacts, COPY_CHECKBOX_X, COPY_CHECKBOX_Y,m_imgContacts->GetWidth(), m_imgContacts->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_CONTACTS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y+3, 
		m_chkBtn[CHKBOXID_CONTACTS]->GetWidth(), m_chkBtn[CHKBOXID_CONTACTS]->GetHeight());
}

void CRestorePage::redrawSmsCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25, COPY_CHECKBOX_Y+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_SMS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strMsgs, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W+25, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25,COPY_CHECKBOX_Y+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgMsgs, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y,m_imgMsgs->GetWidth(), m_imgMsgs->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_SMS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y+3, 
		m_chkBtn[CHKBOXID_SMS]->GetWidth(), m_chkBtn[CHKBOXID_SMS]->GetHeight());
}

void CRestorePage::redrawCallLogsCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-25, COPY_CHECKBOX_Y+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_CALLLOGS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strCallLogs, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2 +25, COPY_CHECKBOX_Y, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*3, COPY_CHECKBOX_Y+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgCallLogs, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y,m_imgCallLogs->GetWidth(), m_imgCallLogs->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_CALLLOGS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y+3, 
		m_chkBtn[CHKBOXID_CALLLOGS]->GetWidth(), m_chkBtn[CHKBOXID_CALLLOGS]->GetHeight());
}

void CRestorePage::redrawPhotosCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W-25, COPY_CHECKBOX_Y+COPY_CHECKBOX_H+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_PHOTOS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strPhotos, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W-25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgPhotos, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgPhotos->GetWidth(), m_imgPhotos->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_PHOTOS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
		m_chkBtn[CHKBOXID_PHOTOS]->GetWidth(), m_chkBtn[CHKBOXID_PHOTOS]->GetHeight());
}

void CRestorePage::redrawMusicCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25, COPY_CHECKBOX_Y+COPY_CHECKBOX_H+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_MUSIC)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strMusics, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H +20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgMusics, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgMusics->GetWidth(), m_imgMusics->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_MUSIC], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
		m_chkBtn[CHKBOXID_MUSIC]->GetWidth(), m_chkBtn[CHKBOXID_MUSIC]->GetHeight());
}

void CRestorePage::redrawVideosCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-25, COPY_CHECKBOX_Y+COPY_CHECKBOX_H+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_VIDEOS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strVideos, &CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W*3, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgVideos, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgVideos->GetWidth(), m_imgVideos->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_VIDEOS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3, 
		m_chkBtn[CHKBOXID_VIDEOS]->GetWidth(), m_chkBtn[CHKBOXID_VIDEOS]->GetHeight());
}

void CRestorePage::redrawAppsCount()
{
	drawBackBitmap(CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W-25, COPY_CHECKBOX_Y+COPY_CHECKBOX_H*2+20));

	CClientDC dc(this);

	if ( (m_nDisableStates&(1<<CHKBOXID_APPS)) > 0 ) {
		dc.SetTextColor(RGB(175,175,175));
	} else {
		dc.SetTextColor(RGB(255,255,255));
	}
	dc.SetBkMode(TRANSPARENT);
	dc.DrawText(m_strApps, &CRect(COPY_CHECKBOX_X+25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2, 
		COPY_CHECKBOX_X+COPY_CHECKBOX_W-25, COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20), DT_LEFT);

	Graphics graphics(dc.m_hDC);

	graphics.DrawImage(*m_imgApps, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2,m_imgApps->GetWidth(), m_imgApps->GetHeight());

	graphics.DrawImage(*m_chkBtn[CHKBOXID_APPS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2+3, 
		m_chkBtn[CHKBOXID_APPS]->GetWidth(), m_chkBtn[CHKBOXID_APPS]->GetHeight());
}

void CRestorePage::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	if (m_bMainListFlag)
	{
		m_lstBackupType.ShowWindow(SW_HIDE);
		m_bMainListFlag = FALSE;
		EraseBackupTypeList();
	}
	else if (m_bDestFlag)
	{
		m_lstDest.ShowWindow(SW_HIDE);
		m_bDestFlag = FALSE;
		redrawDestContents();

	}
	else if (m_bListContentFlag)
	{
		/*
		m_lstBackupFiles.ShowWindow(SW_HIDE);
		m_lstBackupFiles.m_SkinVerticleScrollbar.ShowWindow(SW_HIDE);
		m_bListContentFlag = FALSE;
		EraseBackupTypeList();
		*/
	}

	// 7개의 restore항목에 대한 상태절환.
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

	// clear data before copy항목에 대한 상태절환.
	if ( m_rtChkClearTarget->PtInRect(point) ) {
		if ( m_bChkClearTarget == FALSE ) {
			m_bChkClearTarget = TRUE;

			//m_chkBtn[i]->DeleteObject();
			m_chkClearTarget->Load(IDB_CHKCHECKED, _T("PNG"));
			this->GetParent()->InvalidateRect(CRect(m_rtChkClearTarget->left, m_rtChkClearTarget->top+TITLE_BAR, 
				m_rtChkClearTarget->left + 14, m_rtChkClearTarget->top + TITLE_BAR + 18));
		} else {
			m_bChkClearTarget = FALSE;

			//m_chkBtn[i]->DeleteObject();
			m_chkClearTarget->Load(IDB_CHKNORMAL, _T("PNG"));
			this->GetParent()->InvalidateRect(CRect(m_rtChkClearTarget->left, m_rtChkClearTarget->top+TITLE_BAR, 
				m_rtChkClearTarget->left + 14, m_rtChkClearTarget->top + TITLE_BAR + 18));
		}
	}

	CString phoneName;
	GetDlgItemText(IDC_BTN_RESTOREPAGE_DESTDEV, phoneName);
	if(m_FailedRect.PtInRect(point) == TRUE && m_devDest==NULL)
	{
		CAlert* alertDlg = new CAlert();
		alertDlg->DoModal();
	}

	/*if(m_backBtnRect.PtInRect(point) == TRUE)
		OnClickBtnBack();*/

	CWnd::OnLButtonDown(nFlags, point);
}

void CRestorePage::drawBackupTypeList()
{
	m_btnMainCombo.Create(_T("Backup Type"),WS_CHILD|WS_VISIBLE, CRect(125,105,308,147), this, IDC_BTN_RESTOREPAGE_BACKUPTYPE);
	m_btnMainCombo.SetTextColor(RGB(255,255,255));
	m_btnMainCombo.SetSkin(IDB_CBONORMAL,IDB_CBONORMAL,IDB_CBOFOCUS,IDB_CBONORMAL,0,IDB_CBOMASK,0,0,0);

	CFont m_temfont;
	int nItemCount = 4;
	m_lstBackupFiles.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER,//|LVS_NOSCROLL, 
		CRect(126,148,183, nItemCount*48+5), this, IDC_LST_RESTOREPAGE_BACKUPFILE);
	m_lstBackupFiles.MoveWindow(126,148,183, nItemCount*48+5);

	m_lstBackupFiles.Init();
	m_lstBackupFiles.SetBkColor(RGB(35,48,55));
	m_lstBackupFiles.SetTextColor(RGB(255,255,255));
	m_lstBackupFiles.InsertColumn ( 0, _T(""), LVCFMT_LEFT, -1, -1);

	m_temfont.CreatePointFont(50,_T("MS Serif"));
	m_lstBackupFiles.SetFont(&m_temfont);
	m_lstBackupFiles.SetColumnWidth ( 0, LVSCW_AUTOSIZE_USEHEADER);
	m_lstBackupFiles.HideScrollBars(LCSB_CLIENTDATA, SB_VERT);

	///m_lstBackupFiles.SetListStyle(1,7);
	///m_lstBackupFiles.AddCheckBitmap(IDB_LIST_CHECK);
	ListView_SetExtendedListViewStyle(m_lstBackupFiles.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);

	nItemCount = 3;
	m_lstBackupType.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL,
		CRect(126,148,183, nItemCount*48+5), this, IDC_LST_RESTOREPAGE_BACKUPTYPE);
	m_lstBackupType.MoveWindow(126,148,183, nItemCount*48+5);

	m_lstBackupType.Init();
	arrBackupTypes = new CString[3];
	arrBackupTypes[0] = _T("MobileBackupFile");
	arrBackupTypes[1] = _T("iTunesBackupFile");
	arrBackupTypes[2] = _T("iTunes Musics");

	///m_lstBackupType.m_SkinVerticleScrollbar.InistListOption(arrBackupTypes, 3,3);
	m_lstBackupType.SetBkColor(RGB(35,48,55));
	m_lstBackupType.SetTextColor(RGB(255,255,255));
	m_lstBackupType.InsertColumn ( 0, _T(""), LVCFMT_LEFT, -1, -1);
	m_lstBackupType.InsertItem(0, arrBackupTypes[0]);
	m_lstBackupType.InsertItem(1, arrBackupTypes[1]);
	m_lstBackupType.InsertItem(2, arrBackupTypes[2]);

	m_lstBackupType.SetFont(&m_temfont);
	m_lstBackupType.SetColumnWidth ( 0, LVSCW_AUTOSIZE_USEHEADER);

	///m_lstBackupType.SetListStyle(0,6);
	///m_lstBackupType.AddCheckBitmap(IDB_LIST_CHECK);
	ListView_SetExtendedListViewStyle(m_lstBackupType.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);
}

void CRestorePage::OnClickBtnBackupType()
{
	if (!m_bMainListFlag)
	{
		m_bMainListFlag =TRUE;
		if ( m_lstBackupFiles.IsWindowVisible() ) {
			m_lstBackupFiles.ShowWindow(SW_HIDE);
		}
		
		m_lstBackupType.ShowWindow(SW_SHOW);

		// reDraw_part
		CRect  rt_listcontent;
		m_lstBackupFiles.GetWindowRect(&rt_listcontent);
		ScreenToClient(&rt_listcontent);
		drawBackBitmap(rt_listcontent);
		// end redraw_part
	}
	else
	{
		m_bMainListFlag =FALSE;
		m_lstBackupType.ShowWindow(SW_HIDE);
		
		CRect  rt_backuplist;
		m_lstBackupType.GetWindowRect(&rt_backuplist);
		ScreenToClient(&rt_backuplist);
		drawBackBitmap(rt_backuplist);
	}
}

void CRestorePage::OnClickBackupTypeList(NMHDR* pNMHDR, LRESULT* pResult)
{
	OnClickBtnBackupType();
	EraseBackupTypeList();

	int nIndex = m_lstBackupType.GetSelectionMark();
	if ( nIndex >= 0 ) {
		SetDlgItemTextW(IDC_BTN_RESTOREPAGE_BACKUPTYPE, arrBackupTypes[nIndex]);

		showBackupFileList();
	}
}

void CRestorePage::OnClickBackupFileList(NMHDR* pNMHDR, LRESULT* pResult)
{
	CString szSelBackupFile = _T("");
	int nSelIndex = m_lstBackupFiles.GetSelectionMark();
	if ( nSelIndex >= 0 ) {
		// get the selected backup file name.
		szSelBackupFile = m_lstBackupFiles.GetItemText(nSelIndex, 0);
	} else {
		// if there is no selection, just return.
		return;
	}

	m_pBackupPackage = CGlobal::g_pMyBackupPackageManager->getBackupPackageByName(szSelBackupFile);

	// recalc disable states
	int nCount = m_pBackupPackage->getContactsCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_CONTACTS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_CONTACTS);
	}
	m_strContact.Format(_T("Contacts(%d)"), nCount);

	nCount = m_pBackupPackage->getSmsCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_SMS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_SMS);
	}
	m_strMsgs.Format(_T("Text Messages(%d)"), nCount);

	nCount = m_pBackupPackage->getCallLogsCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_CALLLOGS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_CALLLOGS);
	}
	m_strCallLogs.Format(_T("Call logs(%d)"), nCount);

	nCount = m_pBackupPackage->getPhotosCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_PHOTOS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_PHOTOS);
	}
	m_strPhotos.Format(_T("Photos(%d)"), nCount);

	nCount = m_pBackupPackage->getMusicCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_MUSIC);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_MUSIC);
	}
	m_strMusics.Format(_T("Music(%d)"), nCount);

	nCount = m_pBackupPackage->getVideosCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_VIDEOS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_VIDEOS);
	}
	m_strVideos.Format(_T("Videos(%d)"), nCount);

	nCount = m_pBackupPackage->getAppsCount();
	if ( nCount == 0 ) {
		m_nDisableStates |= (1<<CHKBOXID_APPS);
	} else {
		m_nDisableStates &= ~(1<<CHKBOXID_APPS);
	}
	m_strApps.Format(_T("Apps(%d)"), nCount);

	// initialize check states
	m_nCheckedStates = BACKUP_ITEM_NONE;
	for ( int i=0; i<CHKBOXIDS_COUNT; i++ ) {
		if ( (m_nDisableStates&(1<<i)) > 0 ) {
			m_chkBtn[i]->Load(IDB_CHKDISABLED, _T("PNG"));
		} else {
			m_chkBtn[i]->Load(IDB_CHKNORMAL, _T("PNG"));
		}
	}

	redrawContactsCount();
	redrawSmsCount();
	redrawCallLogsCount();
	redrawPhotosCount();
	redrawMusicCount();
	redrawVideosCount();
	redrawAppsCount();
}

void CRestorePage::OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult)
{
	OnClickBtnDestDev();

	CString szSelDisplayName = _T("");
	int nSelIndex = m_lstDest.GetSelectionMark();
	if ( nSelIndex >= 0 ) {
		// get the selected display name.
		szSelDisplayName = m_lstDest.GetItemText(nSelIndex, 0);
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
			m_devDest = pDev;
			m_szDstDisplayName = szSelDisplayName;

			selectDestDevice();
			refreshDestDeviceList();
			break;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();
}

void CRestorePage::refreshDeviceImage()
{
	if ( m_devDest != NULL ) {
		UINT resID = m_devDest->getDeviceImageResID();
		SetDestPhoneImg(resID);
	} else {
		SetDestPhoneImg(IDB_MISPHONE);
	}
}

void CRestorePage::refreshDeviceName()
{
	if ( m_devDest != NULL ) {
		m_btnDestCombo.SetWindowText( m_devDest->getDisplayName() );
	} else {
		m_btnDestCombo.SetWindowText( DEFAULT_DEST_DEVICE );
	}
}


void CRestorePage::EraseBackupTypeList(void)
{
	this->GetParent()->InvalidateRect(&CRect(126,185,311,430), TRUE);
}

void CRestorePage::showBackupFileList()
{
	CString strBackupType;
	GetDlgItemText(IDC_BTN_RESTOREPAGE_BACKUPTYPE, strBackupType);
	if(strBackupType == _T("MobileBackupFile"))
	{
		m_txtNoFiles.ShowWindow(SW_HIDE);
		m_btnAdd.ShowWindow(SW_HIDE);
		m_lstBackupFiles.ShowWindow(SW_SHOW);
		m_bListContentFlag = TRUE;
		
		m_imgArrow.SetImage(1);
	}
	else if(strBackupType == _T("iTunesBackupFile"))
	{
		m_txtNoFiles.ShowWindow(SW_HIDE);
		m_btnAdd.ShowWindow(SW_HIDE);
		m_lstBackupFiles.ShowWindow(SW_HIDE);
		m_bListContentFlag = TRUE;
		m_imgArrow.SetImage(1);
	}
	else
	{
		m_txtNoFiles.ShowWindow(SW_SHOW);
		m_btnAdd.ShowWindow(SW_SHOW);
		m_lstBackupFiles.ShowWindow(SW_HIDE);
		m_bListContentFlag = FALSE;
		m_imgArrow.SetImage(0);
	}
}

void CRestorePage::refreshBackupFileList()
{
	CGlobal::g_pMyBackupPackageManager->rescanBackupRoot();

	// http://stackoverflow.com/questions/11833496/return-a-cstringarray-gives-errors
	CStringArray arrBackupPackageNames;
	arrBackupPackageNames.Append(CGlobal::g_pMyBackupPackageManager->getBackupPackageNames());

	m_lstBackupFiles.DeleteAllItems();
	for ( int i=0; i<arrBackupPackageNames.GetCount(); i++ ) {
		m_lstBackupFiles.InsertItem(i, arrBackupPackageNames[i]);
	}
}

void CRestorePage::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default


	/*
	CRect rt_list;
	m_lstDest.m_SkinVerticleScrollbar.GetClientRect(rt_list);
	if (!rt_list.PtInRect(point))
	{
		for (int i=0; i<2; i++)
		{
			if (m_lstDest.m_SkinVerticleScrollbar.bbutton_focus[i])
			{
				m_lstDest.m_SkinVerticleScrollbar.bbutton_focus[i] =FALSE;
				m_lstDest.m_SkinVerticleScrollbar.DrawControl(i,FALSE);

			}
		}

	}
	

	m_lstBackupFiles.m_SkinVerticleScrollbar.GetClientRect(rt_list);
	if (!rt_list.PtInRect(point))
	{
		for (int i=0; i<2; i++)
		{
			if (m_lstBackupFiles.m_SkinVerticleScrollbar.bbutton_focus[i])
			{
				m_lstBackupFiles.m_SkinVerticleScrollbar.bbutton_focus[i] =FALSE;
				m_lstBackupFiles.m_SkinVerticleScrollbar.DrawControl(i,FALSE);

			}
		}

	}

	
	*/
	

	CWnd::OnMouseMove(nFlags, point);
}


void CRestorePage::onDeviceAdded(LPCTSTR i_szNewDevID)
{
	selectDestDevice();

	refreshDestDeviceList();
}

void CRestorePage::onDeviceRemoved(LPCTSTR i_szDisplayName)
{
	// update devices list
	if ( m_szDstDisplayName.Compare(i_szDisplayName) == 0 ) {
		m_devDest = NULL;
		m_szDstDisplayName = _T("");
	}

	selectDestDevice();

	refreshDestDeviceList();
}

void CRestorePage::selectDestDevice()
{
	if ( m_devDest == NULL ) {
		CString szDevID;

		// get the lock of devices list
		CGlobal::g_lockDevices.Lock();

		POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
		while ( pos != NULL ) {
			CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, m_devDest);

			m_szDstDisplayName = m_devDest->getDisplayName();

			break;
		}

		// release the lock of devices list
		CGlobal::g_lockDevices.Unlock();
	}

	refreshDeviceImage();

	refreshDeviceName();
}

void CRestorePage::refreshDestDeviceList()
{
	// update devices list
	m_lstDest.SetRedraw(FALSE);

	m_lstDest.DeleteAllItems();

	CString szDevID;
	CDeviceTempl *pDev;
	int nInsertPos = 0;

	// get the lock of devices list
	CGlobal::g_lockDevices.Lock();

	POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
	while ( pos != NULL ) {
		CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, pDev);

		if ( pDev != m_devDest ) {
			CString szDevDispName = pDev->getDisplayName();

			m_lstDest.InsertItem(nInsertPos, szDevDispName);
			nInsertPos++;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();

	m_lstDest.SetRedraw(TRUE);
}

void CRestorePage::onRestoreProgress(BOOL i_bCompleteness, int i_nProgress)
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
				_T("The selected items was restored successfully."), MESSAGE_TYPE_INFORMATION);
			dlgMsg->DoModal();
		}
	}
}

void CRestorePage::exitCurrentJob()
{
	if ( m_pRestoreTask != NULL ) {
		m_pRestoreTask->ExitInstance();
		WaitForSingleObject(m_pRestoreTask->m_hThread, 0);

		delete m_pRestoreTask;
		m_pRestoreTask = NULL;
	}
}
