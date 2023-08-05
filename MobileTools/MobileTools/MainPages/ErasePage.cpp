// ErasePage.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "ErasePage.h"
#include "EraseScan.h"
#include "EraseNotice.h"
#include "USBDebugDlg.h"
#include "Alert.h"
#include "MessageDlg.h"
#include "EraseTask.h"
#include "EraseProcess.h"
#include "EraseFactory.h"

// CErasePage

#include "Global.h"

IMPLEMENT_DYNAMIC(CErasePage, CPageBase)

CErasePage::CErasePage(CMobileToolsDlg* pParent)
	: CPageBase(pParent, ERASEPAGE_WINDOWCLASS)
{
	m_Textfont[0].CreateFontW(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_Textfont[1].CreateFontW(
		15,                        // nHeight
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
		_T("Arial"));                 // lpszFacename

	m_Textfont[2].CreateFontW(
		14,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		TRUE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename

	m_bListFlag = FALSE;

	m_pEraseTask = NULL;

	m_devDest = NULL;
	m_szDstDisplayName = _T("");
}

CErasePage::~CErasePage()
{

}


BEGIN_MESSAGE_MAP(CErasePage, CPageBase)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(IDC_COPYPAGE_BACKBUTTON, OnClickBtnBack)
	ON_COMMAND(IDC_ERASEPAGE_START, OnClickBtnStart)
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(IDC_ERASEPAGE_DESTCOMBO, OnClickBtnDestCombo)
	ON_NOTIFY(NM_CLICK, IDC_ERASE_LIST, OnClickDestList)
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()



// CErasePage message handlers

void CErasePage::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);

	m_pEraseProcessDlg = NULL;

	if ( bShow == TRUE ) {
		m_lstDest.ShowWindow(SW_HIDE);

		m_bListFlag = FALSE;

		selectDestDevice();
		refreshDestDeviceList();
	}
}


void CErasePage::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	m_btnEraseStart.Invalidate();
}


BOOL CErasePage::OnEraseBkgnd(CDC* pDC)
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

		m_btnBack.SetBkGnd(pDC);
		m_btnEraseStart.SetBkGnd(pDC);
		graphics.DrawImage(*m_imgSelectPhone, 145-(int)(m_imgSelectPhone->GetWidth()/2),170, (int)(m_imgSelectPhone->GetWidth()*1.2), (int)(m_imgSelectPhone->GetHeight()*1.2));
		CString strSource;
		GetDlgItemText(IDC_ERASEPAGE_DESTCOMBO, strSource);
		if ( m_devDest != NULL ) {
			graphics.DrawImage(*m_imgConnected, 120,140, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
		}
	}
	
	DisplayInformation();
	
	return TRUE;
}

int CErasePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKERASEPAGE, _T("PNG"));	
	m_imgSelectPhone = new CGdiPlusBitmapResource;
	m_imgSelectPhone->Load(IDB_MISPHONE, _T("PNG"));
	m_imgConnected = new CGdiPlusBitmapResource;
	m_imgConnected->Load(IDB_IMGCONNECTED, _T("PNG"));
	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();

	rcCtrl.left = rect.left + 40;
	rcCtrl.right = rcCtrl.left + 38;
	rcCtrl.top = rect.top + 40;
	rcCtrl.bottom = rcCtrl.top + 60;
	m_btnBack.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_COPYPAGE_BACKBUTTON);
	m_btnBack.LoadStdImage(IDB_BTNBACK, _T("PNG"));

	m_FailedRect = CRect(90,140,220,160);
	m_txtConnectFail.Create(NULL, WS_CHILD|WS_VISIBLE, m_FailedRect, this);
	m_txtConnectFail.SetFont(18, L"Arial", RGB(255,0,0), TRUE, 1, RGB(0,0,0));
	m_txtConnectFail.SetWindowTextW(L"Failed to Connect");
	m_txtConnectFail.ShowWindow(SW_HIDE);

	rcCtrl.left = rcCtrl.right + 10;
	rcCtrl.right = rcCtrl.left + 300;
	rcCtrl.top = rcCtrl.top + 8;
	rcCtrl.bottom = rcCtrl.top + 25;
	
	m_backBtnRect = rcCtrl;
	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_BACKBUTTON);
	m_txtTitle.SetFont(22, L"Arial", RGB(245,245,255), TRUE, 2, RGB(0,0,0));
	m_txtTitle.SetWindowText(L"Back to homepage");

	rcCtrl.left = (rect.Width() - 273) / 2;
	rcCtrl.right = rcCtrl.left + 273;
	rcCtrl.top = rect.Height() - 70;
	rcCtrl.bottom = rcCtrl.top + 33;

	m_btnEraseStart.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(637,460,824,507), this, IDC_ERASEPAGE_START);
	m_btnEraseStart.LoadStdImage(IDB_BTNERASESTART, _T("PNG"));
	m_btnEraseStart.SetFont(20, L"Arial", RGB(255,255,255));
	m_btnEraseStart.SetButtonText(CString("Erase Now"));

	rt_takelook = CRect(375,415,449,444);
	btakelook_focus = FALSE;

	// user define

	m_btnSkinCombo.Create(_T("Source"),WS_CHILD|WS_VISIBLE, CRect(68,436,250,477), this, IDC_ERASEPAGE_DESTCOMBO);
	m_btnSkinCombo.SetTextColor(RGB(255,255,255));
	m_btnSkinCombo.SetToolTipText(_T("Button1"));
	//m_btnSkinCombo.SetSkin(IDB_B1NORM,IDB_B1DOWN,IDB_B1OVER,IDB_B1GRAY,0,IDB_B1MASK,0,0,0);
	m_btnSkinCombo.SetSkin(IDB_CBONORMAL,IDB_CBONORMAL,IDB_CBOFOCUS,IDB_CBOFOCUS,0,IDB_CBOMASK,0,0,0);
	SetDlgItemText(1,_T("MobileTrans"));

	int nItemCount = 4;
	m_lstDest.Create(WS_CHILD|WS_VISIBLE|LVS_REPORT|LVS_NOCOLUMNHEADER|LVS_NOSCROLL, 
		CRect(40,185,290,285), this, IDC_ERASE_LIST);
	m_lstDest.MoveWindow(70,240,180,nItemCount*48+5);
	
	m_lstDest.Init();
	m_lstDest.SetBkColor(RGB(35,48,55));
	m_lstDest.SetTextColor(RGB(255,255,255));
	m_lstDest.InsertColumn ( 0, _T(""), LVCFMT_LEFT, -1, -1);
	
	m_lstDest.SetFont(&m_fntListCtrl);
	m_lstDest.SetColumnWidth ( 0, LVSCW_AUTOSIZE_USEHEADER);

	ListView_SetExtendedListViewStyle(m_lstDest.m_hWnd, LVS_EX_FULLROWSELECT  | LVS_EX_HEADERDRAGDROP);
	
	// end user define

	return 0;
}


HBRUSH CErasePage::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_COPYPAGE_BACKBUTTON:  
			m_btnBack.SetCtlColor(m_btnBack.GetDC());
			break;  
		case IDC_ERASEPAGE_START:  
			m_btnEraseStart.SetCtlColor(m_btnEraseStart.GetDC());
			break;  
		default:  
			break;  
		}  
	}
	return NULL;
}

void CErasePage::DisplayInformation()
{
	CClientDC dc(this);

	drawBackBitmap(CRect(352,117,842,447));

	dc.SetBkMode(TRANSPARENT);		

	dc.SetTextColor(RGB(255,255,255));

	// draw information part-1

	dc.SelectObject(&m_Textfont[0]);			
	CString  str_tem;
	str_tem.LoadStringW(IDS_ERASE_MAIN_E_1);

	dc.DrawText(
		str_tem,
		&CRect(370,130,654,161),
		DT_LEFT);  //  draw text to current item rect: draw text date

	// end draw information part-1

	// draw information part-1

	dc.SelectObject(&m_Textfont[1]);			
	str_tem.LoadStringW(IDS_ERASE_MAIN_E_2);

	dc.DrawText(
		str_tem,
		&CRect(375,160,810,283),
		DT_LEFT);  //  draw text to current item rect: draw text date

	str_tem.LoadStringW(IDS_ERASE_MAIN_E_3);
	dc.DrawText(
		str_tem,
		&CRect(370,292,819,352),
		DT_LEFT);  //  draw text to current item rect: draw text date

	str_tem.LoadStringW(IDS_ERASE_MAIN_E_4);
	dc.DrawText(
		str_tem,
		&CRect(375,358,816,444),
		DT_LEFT);  //  draw text to current item rect: draw text date

	DrawTakelook(btakelook_focus);
	// end draw information part-1
}




void CErasePage::DrawTakelook(BOOL bfocus)
{
	CClientDC dc(this);

	drawBackBitmap(CRect(364,410,484,450));

	dc.SetBkMode(TRANSPARENT);		
	dc.SelectObject(&m_Textfont[2]);			
	dc.SetTextColor(RGB(25,217,32));

	if (bfocus)
	{
		dc.SetTextColor(RGB(255,0,0));
	}

	CString  str_tem;

	str_tem.LoadStringW(IDS_ERASE_MAIN_E_5);

	dc.DrawText(
		str_tem,
		&rt_takelook,
		DT_LEFT);  //  draw text to current item rect: draw text date

}

void CErasePage::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (rt_takelook.PtInRect(point))
	{
		if (btakelook_focus== FALSE)
		{
			btakelook_focus = TRUE;
			DrawTakelook(TRUE);
		}
	}
	else
	{
		if (btakelook_focus)
		{
			btakelook_focus = FALSE;
			DrawTakelook(FALSE);
		}

	}

	CWnd::OnMouseMove(nFlags, point);
}

void CErasePage::OnClickBtnStart(void)
{
	if ( m_devDest == NULL ) {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("The target device is not selected."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		return;
	}

	CEraseNotice dlgEraseQuestion = new CEraseNotice();
	if ( dlgEraseQuestion.DoModal() == IDOK ) {
		sendEraseRequest();

		m_pEraseProcessDlg = new CEraseProcess(this);
		m_pEraseProcessDlg->DoModal();
// 		m_pEraseProcessDlg = new CEraseProcess(this);
// 		m_pEraseProcessDlg->Create(IDD_ERASEPROCESS, this);
// 		m_pEraseProcessDlg->ShowWindow(SW_SHOW);
// 		m_pEraseProcessDlg->CenterWindow();
	}
}

void CErasePage::OnClickBtnBack(void)
{
	this->ShowWindow(SW_HIDE);
	m_pParent->m_pStartPage->ShowWindow(SW_SHOW);
}

void CErasePage::OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult)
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
			refreshDestDeviceList();
			break;
		}
	}

	// release the lock of devices list
	CGlobal::g_lockDevices.Unlock();
}

void CErasePage::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	
	if (m_bListFlag)
	{
		m_lstDest.ShowWindow(SW_HIDE);
		m_bListFlag = FALSE;

		redrawDestContents();
	}

	
	if (rt_takelook.PtInRect(point))
	{
		CEraseScan  m_scanDlg = new CEraseScan();
		m_scanDlg.DoModal();
	}
	if(m_backBtnRect.PtInRect(point))
	{
		this->ShowWindow(SW_HIDE);
		m_pParent->m_pStartPage->ShowWindow(SW_SHOW);
	}
	CString phoneName;
	GetDlgItemText(IDC_ERASEPAGE_DESTCOMBO, phoneName);
	if ( m_FailedRect.PtInRect(point) && m_devDest==NULL )
	{
		CAlert* alertDlg = new CAlert();
		alertDlg->DoModal();
	}
	CWnd::OnLButtonDown(nFlags, point);
}


void CErasePage::OnClickBtnDestCombo()
{
	if ( !m_bListFlag && m_lstDest.GetItemCount()>0 )
	{
		m_bListFlag =TRUE;
		m_lstDest.ShowWindow(SW_SHOW);
	}
	else
	{
		m_bListFlag =FALSE;
		m_lstDest.ShowWindow(SW_HIDE);

		redrawDestContents();
	}
}
void CErasePage::redrawDestContents(void)
{
	// erase background
	CRect rtDstList;
	m_lstDest.GetWindowRect(&rtDstList);

	ScreenToClient(&rtDstList);

	rtDstList.left = 46;
	rtDstList.top = 140;
	rtDstList.right += 30;
	rtDstList.bottom += 1;

	drawBackBitmap(rtDstList);

	// draw source contents
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);

	// draw phone image
	graphics.DrawImage(*m_imgSelectPhone, 145-(int)(m_imgSelectPhone->GetWidth()/2),170, (int)(m_imgSelectPhone->GetWidth()*1.2), (int)(m_imgSelectPhone->GetHeight()*1.2));

	CString strSource;
	GetDlgItemText(IDC_ERASEPAGE_DESTCOMBO, strSource);
	if ( m_devDest != NULL )
	{
		graphics.DrawImage(*m_imgConnected, 120,140, m_imgConnected->GetWidth(), m_imgConnected->GetHeight());
	}

	if (m_txtConnectFail.IsWindowVisible())
	{
		m_txtConnectFail.Invalidate(TRUE);
	}
}

void CErasePage::SetPhoneImg(int phoneResource)
{
	m_imgSelectPhone->Load(phoneResource, _T("PNG"));
	redrawDestContents();

	//POSITION pos = m_lstDest.GetFirstSelectedItemPosition();
	//int nIndex = m_lstDest.GetNextSelectedItem(pos);/// + m_lstDest.m_SkinVerticleScrollbar.nCurrentPos;
	/*if(!CheckDeviceState(m_pParent->arr_phoneNames[nIndex]))
	{
		COpenUSBDebug *usbDebugDlg = new COpenUSBDebug();
		usbDebugDlg->DoModal();
		m_txtConnectFail.ShowWindow(SW_SHOW);
	}
	else
		m_txtConnectFail.ShowWindow(SW_HIDE);*/
}


void CErasePage::onDeviceAdded(LPCTSTR i_szNewDevID)
{
	selectDestDevice();

	refreshDestDeviceList();
}

void CErasePage::onDeviceRemoved(LPCTSTR i_szDisplayName)
{
	// update devices list
	if ( m_szDstDisplayName.Compare(i_szDisplayName) == 0 ) {
		m_devDest = NULL;
		m_szDstDisplayName = _T("");
	}

	selectDestDevice();

	refreshDestDeviceList();
}

void CErasePage::selectDestDevice()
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

void CErasePage::refreshDestDeviceList()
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

void CErasePage::refreshDeviceImage()
{
	if ( m_devDest != NULL ) {
		UINT resID = m_devDest->getDeviceImageResID();
		SetPhoneImg(resID);
	} else {
		SetPhoneImg(IDB_MISPHONE);
	}
}

void CErasePage::refreshDeviceName()
{
	if ( m_devDest != NULL ) {
		m_btnSkinCombo.SetWindowText( m_devDest->getDisplayName() );
	} else {
		m_btnSkinCombo.SetWindowText( DEFAULT_SOURCE_DEVICE );
	}
}

void CErasePage::onEraseAppsProgress(int i_nRetCode, int i_nProgress)
{
	if ( m_pEraseProcessDlg == NULL ) {
		return;
	}

	if ( i_nRetCode == 0 ) {
		m_pEraseProcessDlg->drawStatus(UI_ERASE_ITEM_APPS, i_nProgress);
	} else {
		m_pEraseProcessDlg->cancel();
	}
}

void CErasePage::onEraseMusicVideosProgress(int i_nRetCode, int i_nProgress)
{
	if ( m_pEraseProcessDlg == NULL ) {
		return;
	}

	if ( i_nRetCode == 0 ) {
		m_pEraseProcessDlg->drawStatus(UI_ERASE_ITEM_MUSICVIDEOS, i_nProgress);
	} else {
		m_pEraseProcessDlg->cancel();
	}
}

void CErasePage::onErasePhotosProgress(int i_nRetCode, int i_nProgress)
{
	if ( m_pEraseProcessDlg == NULL ) {
		return;
	}

	if ( i_nRetCode == 0 ) {
		m_pEraseProcessDlg->drawStatus(UI_ERASE_ITEM_PHOTOS, i_nProgress);
	} else {
		m_pEraseProcessDlg->cancel();
	}
}

void CErasePage::onEraseSystemDataProgress(int i_nRetCode, int i_nProgress)
{
	if ( m_pEraseProcessDlg == NULL ) {
		return;
	}

	if ( i_nRetCode == 0 ) {
		m_pEraseProcessDlg->drawStatus(UI_ERASE_ITEM_SYSTEM_DATA, i_nProgress);
	} else {
		m_pEraseProcessDlg->cancel();
	}
}

void CErasePage::onEraseOthersProgress(int i_nRetCode, int i_nProgress)
{
	if ( m_pEraseProcessDlg == NULL ) {
		return;
	}

	if ( i_nRetCode == 0 ) {
		m_pEraseProcessDlg->drawStatus(UI_ERASE_ITEM_OTHERS, i_nProgress);
	} else {
		m_pEraseProcessDlg->cancel();
	}
}


void CErasePage::exitCurrentJob()
{
	if ( m_pEraseTask != NULL ) {
		m_pEraseTask->ExitInstance();
		WaitForSingleObject(m_pEraseTask->m_hThread, 0);

		delete m_pEraseTask;
		m_pEraseTask = NULL;
	}
}

void CErasePage::sendEraseRequest()
{
	if ( m_pEraseTask == NULL ) {
		m_pEraseTask = (CEraseTask *)AfxBeginThread(RUNTIME_CLASS(CEraseTask), 
			THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);

		if ( m_pEraseTask != NULL ) {
			m_pEraseTask->ResumeThread();
		}
	}

	if ( m_pEraseTask != NULL ) {
		m_pEraseTask->PostThreadMessage ( MSG_ERASE_SET_DEST_DEVICE, (WPARAM)m_devDest, (LPARAM)NULL );
		m_pEraseTask->PostThreadMessage ( MSG_DO_ERASE, (WPARAM)NULL, (LPARAM)NULL );
	}
}

void CErasePage::onEraseProcessDlgReturned ( int i_nRetID )
{
	if ( i_nRetID == IDOK )
	{
		CEraseFactory m_factoryDlg = new CEraseFactory();
		m_factoryDlg.DoModal();
	} else {
		CMessageDlg *dlgMsg = new CMessageDlg(this, MOBILE_TRANS_TITLE, _T("Failed to erase the target device."), MESSAGE_TYPE_ALERT);
		dlgMsg->DoModal();
		delete dlgMsg;
	}

	//delete m_pEraseProcessDlg;
	//m_pEraseProcessDlg = NULL;
}
