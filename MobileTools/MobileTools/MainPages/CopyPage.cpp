// StartPage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "CopyPage.h"
#include "ConfirmDlg.h"
#include "ProgressDlg.h"
#include "CopyCompleteDlg.h"
#include "Alert.h"
#include "USBDebugDlg.h"
#include "EraseProcess.h"
#include "MessageDlg.h"
#include "ProgressDlg.h"
#include "MyBackupPackageManager.h"
#include "MyBackupPackage.h"

// CCopyPage

#include "Global.h"
#include "DeviceTempl.h"

IMPLEMENT_DYNAMIC(CCopyPage, CPageBase)

CCopyPage::CCopyPage(CMobileToolsDlg* pParent)
	: CPageBase(pParent, COPYPAGE_WINDOWCLASS)
{
	m_strApps = CString("Apps(0)");
	m_strContact = CString("Contacts(0)");
	m_strMusics = CString("Music(0)");
	m_strVideos = CString("Videos(0)");
	m_strPhotos = CString("Photos(0)");
	m_strMsgs = CString("Text Messages(0)");
	m_strCallLogs = CString("Call Logs(0)");

	m_pGetCountsInfoTask = NULL;
	m_pBackupTask = NULL;
	m_pRestoreTask = NULL;

	m_devSource = NULL;
	m_szSrcDisplayName = _T("");

	m_devDest = NULL;
	m_szDstDisplayName = _T("");
}

CCopyPage::~CCopyPage()
{
}


BEGIN_MESSAGE_MAP(CCopyPage, CPageBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_COPYPAGE_BACKBUTTON, OnClickBtnBack)
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(IDC_COPYPAGE_SOURCECOMBO, OnClickBtnSourceCombo)
	ON_COMMAND(IDC_COPYPAGE_DESTCOMBO, OnClickBtnDestCombo)
	ON_COMMAND(IDC_COPYPAGE_FLIPBUTTON, OnClickBtnFlip)
	ON_COMMAND(IDC_COPYPAGE_STARTBUTTON, OnClickBtnStart)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_NOTIFY(NM_CLICK, IDC_SOURCE_LIST, OnClickSourceList)
	ON_NOTIFY(NM_CLICK, IDC_DEST_LIST, OnClickDestList)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()



// CStartPage message handlers

void CCopyPage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	m_btnFlip.Invalidate();
	m_btnStart.Invalidate();
	// Do not call CWnd::OnPaint() for painting messages
}

void CCopyPage::PreSubclassWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	// In our case this is not needed - yet - so just drop through to
	// the base class
	//CWnd::PreSubclassWindow();
}

void CCopyPage::OnShowWindow(BOOL bShow, UINT nStatus)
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

		m_lstSource.ShowWindow(SW_HIDE);
		m_lstDest.ShowWindow(SW_HIDE);

		m_bSourceFlag = FALSE;
		m_bDestFlag = FALSE;

		selectSourceDevice();
		selectDestDevice();
		refreshSourceDeviceList();
		refreshDestDeviceList();
	}
}

BOOL CCopyPage::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	//CUserMemDC pDC(dc);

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

			//Contacts, Photos, apps, msgs, musics, calllogs, videos
			graphics.DrawImage(*m_imgContacts, COPY_CHECKBOX_X, COPY_CHECKBOX_Y,m_imgContacts->GetWidth(), m_imgContacts->GetHeight());
			graphics.DrawImage(*m_imgPhotos, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgPhotos->GetWidth(), m_imgPhotos->GetHeight());
			graphics.DrawImage(*m_imgApps, COPY_CHECKBOX_X, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2,m_imgApps->GetWidth(), m_imgApps->GetHeight());
			graphics.DrawImage(*m_imgMsgs, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y,m_imgMsgs->GetWidth(), m_imgMsgs->GetHeight());
			graphics.DrawImage(*m_imgMusics, COPY_CHECKBOX_X + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgMusics->GetWidth(), m_imgMusics->GetHeight());
			graphics.DrawImage(*m_imgCallLogs, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y,m_imgCallLogs->GetWidth(), m_imgCallLogs->GetHeight());
			graphics.DrawImage(*m_imgVideos, COPY_CHECKBOX_X + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H,m_imgVideos->GetWidth(), m_imgVideos->GetHeight());
			
			graphics.DrawImage(*m_chkBtn[CHKBOXID_CONTACTS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_PHOTOS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_APPS], COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H*2+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_SMS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_MUSIC], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_CALLLOGS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());
			graphics.DrawImage(*m_chkBtn[CHKBOXID_VIDEOS], COPY_CHECKBOX_X-20 + COPY_CHECKBOX_W*2, COPY_CHECKBOX_Y + COPY_CHECKBOX_H+3,m_chkBtn[0]->GetWidth(), m_chkBtn[0]->GetHeight());

			graphics.DrawImage(*m_chkClearTarget, 605,385,14,14);

			graphics.DrawImage(*m_imgSourcePhone, 215-(m_imgSourcePhone->GetWidth()/2),150, m_imgSourcePhone->GetWidth(), m_imgSourcePhone->GetHeight());
			graphics.DrawImage(*m_imgDestPhone, 680-(m_imgDestPhone->GetWidth()/2),150, m_imgDestPhone->GetWidth(), m_imgDestPhone->GetHeight());
			
			CString strSource, strDest;
			GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, strSource);
			GetDlgItemText(IDC_COPYPAGE_DESTCOMBO, strDest);

			if ( m_devSource != NULL ) {
				graphics.DrawImage(*m_imgConnected, 170,370, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
			}

			if ( m_devDest != NULL ) {
				graphics.DrawImage(*m_imgConnected, 640,360, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
			}
			
			m_btnBack.SetBkGnd(pDC);
			m_btnStart.SetBkGnd(pDC);
			m_btnFlip.SetBkGnd(pDC);
			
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
	}

	return TRUE;
}

// all CPageBase-derived page will be created on program start.
int CCopyPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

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

	m_imgSourcePhone = new CGdiPlusBitmapResource;
	m_imgSourcePhone->Load(IDB_MISPHONE, _T("PNG"));

	m_imgConnected = new CGdiPlusBitmapResource;
	m_imgConnected->Load(IDB_IMGCONNECTED, _T("PNG"));

	m_rtCheckBtn[CHKBOXID_CONTACTS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_SMS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W-20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_CALLLOGS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2 -20, COPY_CHECKBOX_Y, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-40,COPY_CHECKBOX_Y+20);
	m_rtCheckBtn[CHKBOXID_PHOTOS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20);
	m_rtCheckBtn[CHKBOXID_MUSIC] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*2-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20);
	m_rtCheckBtn[CHKBOXID_VIDEOS] = new CRect(COPY_CHECKBOX_X + COPY_CHECKBOX_W * 2-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H, COPY_CHECKBOX_X+COPY_CHECKBOX_W*3-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H+20);
	m_rtCheckBtn[CHKBOXID_APPS] = new CRect(COPY_CHECKBOX_X-20, COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2, COPY_CHECKBOX_X+COPY_CHECKBOX_W-40,COPY_CHECKBOX_Y + COPY_CHECKBOX_H * 2+20);

	for ( int i=CHKBOXID_CONTACTS; i<CHKBOXIDS_COUNT; i++ ) {
		CAnimateCtrl* ctrl = new CAnimateCtrl();
		ctrl->Create(WS_CHILD, *(m_rtCheckBtn[i]), this, 0);
		ctrl->ShowWindow(SW_HIDE);
		m_anmItems[i] = ctrl;
	}

	m_rtChkClearTarget = new CRect(605,385,780,400);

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
	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_BACKBUTTON);
	m_txtTitle.SetFont(22, L"Arial", RGB(245,245,255), TRUE, 2, RGB(0,0,0));
	m_txtTitle.SetWindowText(L"Back to homepage");
	
	m_FailedRect[0] = CRect(155, 370,285, 390);
	m_FailedRect[1] = CRect(620, 360,750, 380);
	
	m_txtFailedSource.Create(NULL, WS_CHILD|WS_VISIBLE, m_FailedRect[0], this);
	m_txtFailedSource.SetFont(18, L"Arial", RGB(255,0,0), TRUE, 2, RGB(0,0,0));
	m_txtFailedSource.SetWindowText(L"Failed to Connect");
	m_txtFailedSource.ShowWindow(SW_HIDE);

	m_txtFailedDest.Create(NULL, WS_CHILD|WS_VISIBLE, m_FailedRect[1], this);
	m_txtFailedDest.SetFont(18, L"Arial", RGB(255,0,0), TRUE, 2, RGB(0,0,0));
	m_txtFailedDest.SetWindowText(L"Failed to Connect");
	m_txtFailedDest.ShowWindow(SW_HIDE);

	m_txtClearChk.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(625, 383, 780, 400), this);
	m_txtClearChk.SetFont(16, L"Arial", RGB(255,255,255), TRUE, 1, RGB(0,0,0));
	m_txtClearChk.SetWindowText(L"Clear data before copy");
	
	rcCtrl.left = (rect.Width() - 186) / 2;
	rcCtrl.right = rcCtrl.left + 186;
	rcCtrl.top = (rect.Height() - 100) / 2;
	rcCtrl.bottom = rcCtrl.top + 47;
	m_btnFlip.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_FLIPBUTTON);
	m_btnFlip.LoadStdImage(IDB_BTNFLIP, _T("PNG"));
	m_btnFlip.LoadAltImage(IDB_BTNFLIP2, _T("PNG"));
	m_btnFlip.EnableButton(TRUE);

	rcCtrl.left = rect.Width() - 223;
	rcCtrl.right = rcCtrl.left + 138;
	rcCtrl.top = rect.Height() - 100;
	rcCtrl.bottom = rcCtrl.top + 44;
	m_btnStart.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_STARTBUTTON);
	m_btnStart.LoadStdImage(IDB_BTNCOPYSTART, _T("PNG"));
	m_btnStart.LoadAltImage(IDB_BTNCOPYSTART2, _T("PNG"));
	m_btnStart.EnableButton(TRUE);

	m_btnSourceCombo.Create(DEFAULT_SOURCE_DEVICE, WS_CHILD|WS_VISIBLE, CRect(125,105,308,147), 
		this, IDC_COPYPAGE_SOURCECOMBO);
	m_btnSourceCombo.SetTextColor(RGB(255,255,255));
	m_btnSourceCombo.SetToolTipText(SOURCE_DEVICE_TOOLTIP);
	m_btnSourceCombo.SetSkin(IDB_CBONORMAL,IDB_CBONORMAL,IDB_CBOFOCUS,IDB_CBONORMAL,0,IDB_CBOMASK,0,0,0);

	m_btnDestCombo.Create(DEFAULT_DEST_DEVICE, WS_CHILD|WS_VISIBLE, CRect(585,105,768,147), 
		this, IDC_COPYPAGE_DESTCOMBO);
	m_btnDestCombo.SetTextColor(RGB(255,255,255));
	m_btnDestCombo.SetToolTipText(DEST_DEVICE_TOOLTIP);
	m_btnDestCombo.SetSkin(IDB_CBONORMAL,IDB_CBONORMAL,IDB_CBOFOCUS,IDB_CBONORMAL,0,IDB_CBOMASK,0,0,0);
	
	// Source Devices List
	int nItemCount = 4;
	m_lstSource.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL,
		CRect(126,148,169,nItemCount*48+5), this, IDC_SOURCE_LIST);
	m_lstSource.MoveWindow(126,148,169, nItemCount*48+5);

	m_lstSource.Init();
	m_lstSource.SetBkColor(RGB(35,48,55));
	m_lstSource.SetTextColor(RGB(255,255,255));
	m_lstSource.SetFont(&m_fntListCtrl);

	m_lstSource.InsertColumn ( 0, _T("DisplayName"), LVCFMT_LEFT, 165);

	ListView_SetExtendedListViewStyle(m_lstSource.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);


	// Destination Devices List
	m_lstDest.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL,
		CRect(586,148,169,nItemCount*48+5), this, IDC_DEST_LIST);
	m_lstDest.MoveWindow(586,148,169,nItemCount*48+5);

	m_lstDest.Init();
	m_lstDest.SetBkColor(RGB(35,48,55));
	m_lstDest.SetTextColor(RGB(255,255,255));
	m_lstDest.SetFont(&m_fntListCtrl);

	m_lstDest.InsertColumn ( 0, _T("DisplayName"), LVCFMT_LEFT, 165);

	ListView_SetExtendedListViewStyle(m_lstDest.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);

	return 0;
}

HBRUSH CCopyPage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
		case IDC_COPYPAGE_FLIPBUTTON:
			m_btnFlip.SetCtlColor(m_btnFlip.GetDC());
			break;
		default:  
			break;
		}  
	}
	return NULL;
}

void CCopyPage::OnClickBtnBack(void)
{
	this->ShowWindow(SW_HIDE);
	m_pParent->m_pStartPage->ShowWindow(SW_SHOW);
}


void CCopyPage::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	rollupDeviceLists();
	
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

	CString strSource, strDest;
	GetDlgItemText(IDC_COPYPAGE_SOURCECOMBO, strSource);
	GetDlgItemText(IDC_COPYPAGE_DESTCOMBO, strDest);
	if((m_FailedRect[0].PtInRect(point) == TRUE && !CheckDeviceState(strSource)) || (m_FailedRect[1].PtInRect(point) == TRUE && !CheckDeviceState(strDest)))
	{
		CAlert* alertDlg = new CAlert();
		alertDlg->DoModal();
	}

	CWnd::OnLButtonDown(nFlags, point);
}

void CCopyPage::OnClickBtnSourceCombo()
{
	if ( !m_bSourceFlag && m_lstSource.GetItemCount()>0 )
	{
		m_bSourceFlag = TRUE;
		m_lstSource.ShowWindow(SW_SHOW);
	}
	else
	{
		m_bSourceFlag = FALSE;
		m_lstSource.ShowWindow(SW_HIDE);

		redrawSourceContents();
	}

	if ( m_bDestFlag == TRUE ) {
		m_bDestFlag = FALSE;
		m_lstDest.ShowWindow(SW_HIDE);

		redrawDestContents();
	}
}

void CCopyPage::OnClickBtnDestCombo(void)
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

	if ( m_bSourceFlag == TRUE ) {
		m_bSourceFlag = FALSE;
		m_lstSource.ShowWindow(SW_HIDE);

		redrawSourceContents();
	}
}

void CCopyPage::SetPhoneImg(int phoneResource)
{
	m_imgSourcePhone->Load(phoneResource, _T("PNG"));

	redrawSourceContents();
}

void CCopyPage::SetDestPhoneImg(int phoneResource)
{
	m_imgDestPhone->Load(phoneResource, _T("PNG"));

	redrawDestContents();
}


void CCopyPage::OnClickBtnFlip(void)
{
	// roll up the opened lists.
	rollupDeviceLists();

	// exchange device handle
	CDeviceTempl *tmpdev = m_devSource;
	CString szTmp = m_szSrcDisplayName;

	m_devSource = m_devDest;
	m_devDest = tmpdev;

	m_szSrcDisplayName = m_szDstDisplayName;
	m_szDstDisplayName = szTmp;

	selectSourceDevice();
	selectDestDevice();

	refreshSourceDeviceList();
	refreshDestDeviceList();
}

void CCopyPage::OnClickBtnStart(void)
{
	if (m_btnStart.IsDisabled())
		return;

	// check device
	if ( m_devSource == NULL ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("The source device is not selected."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	if ( m_devDest == NULL ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("The target device is not selected."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	if ( m_nCheckedStates == BACKUP_ITEM_NONE ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("No selected items to be backed up."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	sendBackupRequest();

	m_pProgDlg = new CProgressDlg(_T("Transfer Progress"), _T("Transfer data...."));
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

	
}


void CCopyPage::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if(m_backBtnRect.PtInRect(point) == TRUE)
		OnClickBtnBack();
	CWnd::OnLButtonUp(nFlags, point);
}


bool CCopyPage::CheckDeviceState(CString deviceName)
{
	/*if(deviceName == _T("lg")||deviceName == _T("nokia") || deviceName== _T("motorola"))
		return false;
	else*/
		return false;
}


void CCopyPage::clearContentCounts()
{
	m_strContact = _T("Contacts(0)");
	m_strMsgs = _T("Text Messages(0)");
	m_strCallLogs = _T("Call logs(0)");
	m_strPhotos = _T("Photos(0)");
	m_strMusics = _T("Music(0)");
	m_strVideos = _T("Videos(0)");
	m_strApps = _T("Apps(0)");

	m_nCheckedStates = BACKUP_ITEM_NONE;
	m_nDisableStates = BACKUP_ITEM_ALL;

	redrawContactsCount();
	redrawSmsCount();
	redrawCallLogsCount();
	redrawPhotosCount();
	redrawMusicCount();
	redrawVideosCount();
	redrawAppsCount();
}



void CCopyPage::OnClickSourceList(NMHDR* pNMHDR, LRESULT* pResult)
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
			refreshDestDeviceList();
			break;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();
}


void CCopyPage::OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult)
{
	OnClickBtnDestCombo();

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
			refreshSourceDeviceList();
			refreshDestDeviceList();
			break;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();
}

void CCopyPage::onDeviceAdded(LPCTSTR i_szNewDevID)
{
	selectSourceDevice();
	selectDestDevice();

	refreshSourceDeviceList();
	refreshDestDeviceList();
}

void CCopyPage::onDeviceRemoved(LPCTSTR i_szDisplayName)
{
	// update devices list
	if ( m_szSrcDisplayName.Compare(i_szDisplayName) == 0 ) {
		m_devSource = NULL;
		m_szSrcDisplayName = _T("");
	}

	if ( m_szDstDisplayName.Compare(i_szDisplayName) == 0 ) {
		m_devDest = NULL;
		m_szDstDisplayName = _T("");
	}

	selectSourceDevice();
	selectDestDevice();

	refreshSourceDeviceList();
	refreshDestDeviceList();
}

void CCopyPage::redrawSourceContents()
{
	// erase background
	CRect rtSrcList;
	m_lstSource.GetWindowRect(&rtSrcList);
	rtSrcList.right = rtSrcList.left+190;
	rtSrcList.bottom = rtSrcList.top+260;

	ScreenToClient(&rtSrcList);

	drawBackBitmap(rtSrcList);

	// draw source contents
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);

	// draw phone image
	graphics.DrawImage(*m_imgSourcePhone, 215-(m_imgSourcePhone->GetWidth()/2),150, m_imgSourcePhone->GetWidth(), m_imgSourcePhone->GetHeight());

	if ( m_devSource != NULL )
	{
		graphics.DrawImage(*m_imgConnected, 170,370, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
	}

	if (m_txtFailedSource.IsWindowVisible())
	{
		m_txtFailedSource.Invalidate(TRUE);
	}
}

void CCopyPage::redrawDestContents()
{
	// erase background
	CRect rtDstList;
	m_lstDest.GetWindowRect(&rtDstList);
	rtDstList.right = rtDstList.left+190;
	rtDstList.bottom = rtDstList.top+260;

	ScreenToClient(&rtDstList);

	drawBackBitmap(rtDstList);

	// draw dest contents
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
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

void CCopyPage::redrawContactsCount()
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

void CCopyPage::redrawSmsCount()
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

void CCopyPage::redrawCallLogsCount()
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

void CCopyPage::redrawPhotosCount()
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

void CCopyPage::redrawMusicCount()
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

void CCopyPage::redrawVideosCount()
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

void CCopyPage::redrawAppsCount()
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


void CCopyPage::selectSourceDevice()
{
	if ( m_devSource == NULL ) {
		CString szDevID;
		CDeviceTempl *pDev;

		// get the lock of devices list
		CGlobal::g_lockDevices.Lock();

		POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
		while ( pos != NULL ) {
			CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, pDev);

			if ( pDev != m_devDest ) {
				m_devSource = pDev;
				m_szSrcDisplayName = m_devSource->getDisplayName();
				break;
			}
		}

		// release the lock of devices list
		CGlobal::g_lockDevices.Unlock();

	}

	refreshSourceDeviceImage();

	refreshSourceDeviceName();

	// refresh count infos
	ResetSourceCounts();	
}

void CCopyPage::selectDestDevice()
{
	if ( m_devDest == NULL ) {
		CString szDevID;
		CDeviceTempl *pDev;

		// get the lock of devices list
		CGlobal::g_lockDevices.Lock();

		POSITION pos = CGlobal::g_arrDevices.GetStartPosition();
		while ( pos != NULL ) {
			CGlobal::g_arrDevices.GetNextAssoc(pos, szDevID, pDev);

			if ( pDev != m_devSource ) {
				m_devDest = pDev;
				m_szDstDisplayName = m_devDest->getDisplayName();
				break;
			}
		}

		// release the lock of devices list
		CGlobal::g_lockDevices.Unlock();
	}

	refreshDestDeviceImage();

	refreshDestDeviceName();
}

void CCopyPage::refreshSourceDeviceList()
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

		if ( pDev!=m_devSource && pDev!=m_devDest ) {
			CString szDevDispName = pDev->getDisplayName();

			m_lstSource.InsertItem(nInsertPos, szDevDispName);

			nInsertPos++;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();

	m_lstSource.SetRedraw(TRUE);
}

void CCopyPage::refreshDestDeviceList()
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

		if ( pDev!=m_devSource && pDev!=m_devDest ) {
			CString szDevDispName = pDev->getDisplayName();

			m_lstDest.InsertItem(nInsertPos, szDevDispName);

			nInsertPos++;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();

	m_lstDest.SetRedraw(TRUE);
}

void CCopyPage::refreshSourceDeviceName()
{
	if ( m_devSource != NULL ) {
		m_btnSourceCombo.SetWindowText( m_devSource->getDisplayName() );
	} else {
		m_btnSourceCombo.SetWindowText( DEFAULT_SOURCE_DEVICE );
	}
}

void CCopyPage::refreshDestDeviceName()
{
	if ( m_devDest != NULL ) {
		m_btnDestCombo.SetWindowText( m_devDest->getDisplayName() );
	} else {
		m_btnDestCombo.SetWindowText( DEFAULT_DEST_DEVICE );
	}
}

void CCopyPage::refreshSourceDeviceImage()
{
	if ( m_devSource != NULL ) {
		UINT resID = m_devSource->getDeviceImageResID();
		SetPhoneImg(resID);
	} else {
		SetPhoneImg(IDB_MISPHONE);
	}
}

void CCopyPage::refreshDestDeviceImage()
{
	if ( m_devDest != NULL ) {
		UINT resID = m_devDest->getDeviceImageResID();
		SetDestPhoneImg(resID);
	} else {
		SetDestPhoneImg(IDB_MISPHONE);
	}
}

void CCopyPage::rollupDeviceLists()
{
	if (m_bSourceFlag)
	{
		m_lstSource.ShowWindow(SW_HIDE);
		m_bSourceFlag = FALSE;

		redrawSourceContents();
	}

	if (m_bDestFlag)
	{
		m_lstDest.ShowWindow(SW_HIDE);
		m_bDestFlag = FALSE;

		redrawDestContents();
	}
}

void CCopyPage::sendCountInfosRequest()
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


void CCopyPage::sendBackupRequest()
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


void CCopyPage::sendRestoreRequest()
{
	if ( m_pRestoreTask == NULL ) {
		m_pRestoreTask = (CRestoreTask *)AfxBeginThread(RUNTIME_CLASS(CRestoreTask), 
			THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);

		if ( m_pRestoreTask != NULL ) {
			m_pRestoreTask->ResumeThread();
		}
	}

	if ( m_pRestoreTask!=NULL && m_pBackupPackage!=NULL ) {
		m_pRestoreTask->PostThreadMessage ( MSG_RESTORE_SET_DEST_DEVICE, (WPARAM)m_devDest, (LPARAM)NULL );
		m_pRestoreTask->PostThreadMessage ( MSG_DO_RESTORE, (WPARAM)m_nCheckedStates, (LPARAM)m_pBackupPackage );
	}
}


void CCopyPage::onContactsCountChanged(int i_nContactsCount)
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

void CCopyPage::onSmsCountChanged(int i_nSmsCount)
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

void CCopyPage::onCallLogsCountChanged(int i_nCallLogsCount)
{
	SetAnimationVisible(CHKBOXID_CALLLOGS, FALSE);

	if ( i_nCallLogsCount == 0 ) {
		m_chkBtn[CHKBOXID_CALLLOGS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_CALLLOGS);
	} else {
		if (!CheckDeivceKind(CHKBOXID_CALLLOGS))
		{
			m_chkBtn[CHKBOXID_CALLLOGS]->Load(IDB_CHKDISABLED, _T("PNG"));
			m_nDisableStates |= (1<<CHKBOXID_CALLLOGS);
		}
		else
		{
			m_chkBtn[CHKBOXID_CALLLOGS]->Load(IDB_CHKNORMAL, _T("PNG"));
			m_nDisableStates &= ~(1<<CHKBOXID_CALLLOGS);
		}
	}

	m_strCallLogs.Format(_T("Call Logs(%d)"), i_nCallLogsCount);

	redrawCallLogsCount();
}

void CCopyPage::onPhotosCountChanged(int i_nPhotosCount)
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

void CCopyPage::onMusicCountChanged(int i_nMusicCount)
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

void CCopyPage::onVideosCountChanged(int i_nVideosCount)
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

void CCopyPage::onAppsCountChanged(int i_nAppsCount)
{
	SetAnimationVisible(CHKBOXID_APPS, FALSE);

	if ( i_nAppsCount == 0 ) {
		m_chkBtn[CHKBOXID_APPS]->Load(IDB_CHKDISABLED, _T("PNG"));
		m_nDisableStates |= (1<<CHKBOXID_APPS);
	} else {
		if (!CheckDeivceKind(CHKBOXID_APPS))
		{
			m_chkBtn[CHKBOXID_APPS]->Load(IDB_CHKDISABLED, _T("PNG"));
			m_nDisableStates |= (1<<CHKBOXID_CALLLOGS);
		}
		else
		{
			m_chkBtn[CHKBOXID_APPS]->Load(IDB_CHKNORMAL, _T("PNG"));
			m_nDisableStates &= ~(1<<CHKBOXID_APPS);
		}
	}

	m_strApps.Format(_T("Apps(%d)"), i_nAppsCount);

	redrawAppsCount();
}

void CCopyPage::onBackupProgress(BOOL i_bCompleteness, int i_nProgress)
{
	if ( m_pProgDlg != NULL ) {
		m_pProgDlg->DrawPercent(i_nProgress/2);

		if ( i_bCompleteness==TRUE && i_nProgress==100 ) {
			CGlobal::g_pMyBackupPackageManager->rescanBackupRoot();
			m_pBackupPackage = CGlobal::g_pMyBackupPackageManager->getBackupPackageByName(CGlobal::g_szCurBackupPackage);

			// start the restore task
			if ( m_pBackupPackage != NULL ) {
				sendRestoreRequest();
			}
		}
	}
}

void CCopyPage::onRestoreProgress(BOOL i_bCompleteness, int i_nProgress)
{
	if ( m_pProgDlg != NULL ) {
		m_pProgDlg->DrawPercent(50+i_nProgress/2);

		if ( i_bCompleteness==TRUE && i_nProgress==100 ) {
			// remove the progress window
			m_pProgDlg->ShowWindow(SW_HIDE);
			//m_pProgDlg->DestroyWindow();
			//delete m_pProgDlg;
			//m_pProgDlg = NULL;

			// notify completion
			CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, 
				_T("The selected items was transfered successfully."), MESSAGE_TYPE_INFORMATION);
			dlgMsg->DoModal();
		}
	}
}

void CCopyPage::exitCurrentJob()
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

	if ( m_pRestoreTask != NULL ) {
		m_pRestoreTask->ExitInstance();
		WaitForSingleObject(m_pRestoreTask->m_hThread, 0);

		delete m_pRestoreTask;
		m_pRestoreTask = NULL;
	}
}

void CCopyPage::ResetSourceCounts()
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

void CCopyPage::SetAnimationVisible(int index, BOOL show)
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


BOOL CCopyPage::CheckDeivceKind(int index)
{
	BOOL checkEnable = TRUE;

	if (m_devSource->getDeviceType() == DEVICE_ANDROID)
	{
		if (m_devDest != NULL && m_devDest->getDeviceType() == DEVICE_IOS)
		{
			if (index == CHKBOXID_CALLLOGS || index == CHKBOXID_APPS)
			{
				checkEnable = FALSE;
			}
		}
	}
	else if (m_devSource->getDeviceType() == DEVICE_IOS)
	{
		if (index == CHKBOXID_CALLLOGS || index == CHKBOXID_APPS)
		{
			checkEnable = FALSE;
		}
	}

	return checkEnable;
}