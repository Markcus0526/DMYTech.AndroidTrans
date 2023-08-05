// MobileToolsDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "MobileTools.h"
#include "MobileToolsDlg.h"
#include "afxdialogex.h"
#include "AboutPage.h"
#include "RegisterDlg.h"
#include "ConfirmDlg.h"
#include "MiscUtils.h"

// Android engine header
#include "ADBWrapper.h"
#include "DriverInstallerWrapper.h"

#include "MyBackupPackageManager.h"

// iOS engine header
#include "DllsWrapper.h"

#include "Global.h"

#include <afxsock.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMobileToolsDlg 对话框




CMobileToolsDlg::CMobileToolsDlg(CWnd* pParent /*=NULL*/)
	//	: CDialog(CMobileToolsDlg::IDD, pParent)
	: CImgDialogBase(CMobileToolsDlg::IDD
	, IDB_BACKMAIN
	, _T("PNG")
	, AfxGetResourceHandle()
	, pParent
	)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	CGlobal::g_bExit = FALSE;

	// prepareAndroidEngine adb working environment.
 	//prepareAndroidEngine();
 	//prepareIOSEngine();

	//CGlobal::g_pMyBackupPackageManager = new CMyBackupPackageManager;
}

CMobileToolsDlg::~CMobileToolsDlg(void)
{
	delete m_backImg;
}

void CMobileToolsDlg::DoDataExchange(CDataExchange* pDX)
{
	CImgDialogBase::DoDataExchange(pDX);

	//DDX_Control(pDX, IDC_STARTPAGE, m_startPage);
}

BEGIN_MESSAGE_MAP(CMobileToolsDlg, CImgDialogBase)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_COMMAND(IDC_MAINPAGE_MENUBUTTON, OnClickBtnAbout)
	ON_COMMAND(IDC_MAINPAGE_MINBUTTON, OnClickBtnMini)
	ON_COMMAND(IDC_MAINPAGE_CLOSEBUTTON, OnClickBtnClose)
	ON_COMMAND(IDC_MAINPAGE_PURCHBUTTON, OnClickBtnPurchase)

	ON_MESSAGE(MSG_DEVICE_ADDED, &CMobileToolsDlg::onDeviceAdded)
	ON_MESSAGE(MSG_DEVICE_REMOVED, &CMobileToolsDlg::onDeviceRemoved)

	ON_MESSAGE(MSG_CONTACT_COUNT, &CMobileToolsDlg::onContactCount)
	ON_MESSAGE(MSG_SMS_COUNT, &CMobileToolsDlg::onSmsCount)
	ON_MESSAGE(MSG_CALLLOG_COUNT, &CMobileToolsDlg::onCalllogCount)
	ON_MESSAGE(MSG_PHOTO_COUNT, &CMobileToolsDlg::onPhotoCount)
	ON_MESSAGE(MSG_MUSIC_COUNT, &CMobileToolsDlg::onMusicCount)
	ON_MESSAGE(MSG_VIDEO_COUNT, &CMobileToolsDlg::onVideoCount)
	ON_MESSAGE(MSG_APP_COUNT, &CMobileToolsDlg::onAppCount)

	ON_MESSAGE(MSG_CONNECT_SUCCESS, &CMobileToolsDlg::onConnectSuccess)
	ON_MESSAGE(MSG_CONNECT_FAIL, &CMobileToolsDlg::onConnectFail)

	ON_MESSAGE(MSG_BACKUP_PROGRESS, &CMobileToolsDlg::onBackupProgress)
	ON_MESSAGE(MSG_RESTORE_PROGRESS, &CMobileToolsDlg::onRestoreProgress)
	ON_MESSAGE(MSG_SCAN_DELETED_FILES_PROGRESS, &CMobileToolsDlg::onScanDeletedFilesProgress)
	ON_MESSAGE(MSG_ERASE_APPS_PROGRESS, &CMobileToolsDlg::onEraseAppsProgress)
	ON_MESSAGE(MSG_ERASE_MUSIC_VIDEOS_PROGRESS, &CMobileToolsDlg::onEraseMusicVideosProgress)
	ON_MESSAGE(MSG_ERASE_PHOTOS_PROGRESS, &CMobileToolsDlg::onErasePhotosProgress)
	ON_MESSAGE(MSG_ERASE_OTHERS_PROGRESS, &CMobileToolsDlg::onEraseOthersProgress)
	ON_MESSAGE(MSG_ERASE_SYSTEM_DATA_PROGRESS, &CMobileToolsDlg::onEraseSystemDataProgress)

	ON_MESSAGE(MSG_ERASE_PHOTOS_PROGRESS, &CMobileToolsDlg::onErasePhotosProgress)
	ON_MESSAGE(MSG_ERASE_MUSIC_VIDEOS_PROGRESS, &CMobileToolsDlg::onEraseMusicVideosProgress)
	ON_MESSAGE(MSG_ERASE_APPS_PROGRESS, &CMobileToolsDlg::onEraseAppsProgress)
	ON_MESSAGE(MSG_ERASE_SYSTEM_DATA_PROGRESS, &CMobileToolsDlg::onEraseSystemDataProgress)
	ON_MESSAGE(MSG_ERASE_OTHERS_PROGRESS, &CMobileToolsDlg::onEraseOthersProgress)

	ON_MESSAGE(MSG_ANDROID_USBMODE, &CMobileToolsDlg::onAndroidUSBMode)
	ON_MESSAGE(MSG_ANDROID_OFFLINE, &CMobileToolsDlg::onAndroidOffline)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CMobileToolsDlg 消息处理程序

BOOL CMobileToolsDlg::OnInitDialog()
{
	CImgDialogBase::OnInitDialog();

	// 设置此对话框的图标。当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	prepareAndroidEngine();
	prepareIOSEngine();

	CGlobal::g_pMyBackupPackageManager = new CMyBackupPackageManager;

	// TODO: 在此添加额外的初始化代码
	m_backImg = new CGdiPlusBitmapResource;
	m_backImg->Load(IDB_BACKMAIN, _T("PNG"));

	HRGN hRegion = CreateRoundRectRgn(0, 0, m_backImg->GetWidth(), m_backImg->GetHeight(), 5, 5);
	SetWindowRgn(hRegion,true); // set window rgn;

	SetMainControls();

	m_validBackImg = FALSE;

	// user define
	//m_titleBackup.Create(NULL, WS_CHILD|WS_VISIBLE, CRect(370,420,540,440), this);
	//m_titleBackup.SetFont(18, L"Arial", RGB(255,203,28), TRUE, 2, RGB(0,0,0));
	//m_titleBackup.SetWindowText(L"Back Up Your Phone");
	
	
	// end user define
	
	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CMobileToolsDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CImgDialogBase::OnPaint();
	}

	//m_btnClose.Invalidate();
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CMobileToolsDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

// Make Bitmap Buttons in Background
void CMobileToolsDlg::SetMainControls(void)
{
	//Make Common Title Button
	CRect rect;
	GetClientRect(&rect);

	CRect rcCtrl = new CRect();
	rcCtrl.left = CLIENT_MARGIN + TITLE_MARGIN*3;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH*15;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN*2;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;

	m_txtTitle.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this);
	m_txtTitle.SetFont(16, L"Arial", RGB(220,220,220), TRUE, 1, RGB(0,0,0));
	m_txtTitle.SetWindowText(MOBILE_TRANS_TITLE);

	rcCtrl.left = rect.right - CLIENT_MARGIN - TITLE_MARGIN*2 - CLOSE_BUTTON_WIDTH;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + CLOSE_BUTTON_WIDTH;
	m_btnClose.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_CLOSEBUTTON);
	m_btnClose.LoadStdImage(IDB_BTNCLOSE, _T("PNG"));

	rcCtrl.left = rcCtrl.left - CLOSE_BUTTON_WIDTH - CONTROL_MARGIN;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	m_btnMin.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_MINBUTTON);
	m_btnMin.LoadStdImage(IDB_BTNMIN, _T("PNG"));

	rcCtrl.left = rcCtrl.left - CLOSE_BUTTON_WIDTH - CONTROL_MARGIN;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH;
	m_btnMenu.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_MENUBUTTON);
	m_btnMenu.LoadStdImage(IDB_BTNMENU, _T("PNG"));

	rcCtrl.left = rcCtrl.left - CLOSE_BUTTON_WIDTH - CONTROL_MARGIN-80;
	rcCtrl.right = rcCtrl.left + CLOSE_BUTTON_WIDTH + 80;
	m_btnPur.Create(NULL, WS_CHILD|WS_VISIBLE, rcCtrl, this, IDC_MAINPAGE_PURCHBUTTON);
	m_btnPur.LoadStdImage(IDB_BTNPURCHASE, _T("PNG"));

	rcCtrl.left = CLIENT_MARGIN;
	rcCtrl.right = rcCtrl.left + PAGE_WIDTH;
	rcCtrl.top = CLIENT_MARGIN + TITLE_BAR + TITLE_MARGIN;
	rcCtrl.bottom = rcCtrl.top + PAGE_HEIGHT;

	m_pStartPage = new CStartPage(this);
	m_pStartPage->create(this, rcCtrl, IDC_STARTPAGE, WS_VISIBLE|WS_CHILD);
	m_pCurPage = m_pStartPage;

	m_pCopyPage = new CCopyPage(this);
	m_pCopyPage->create(this, rcCtrl, IDC_STARTPAGE, WS_CHILD);

	m_pBackupPage = new CBackupPage(this);
	m_pBackupPage->create(this, rcCtrl, IDC_STARTPAGE, WS_CHILD);

	m_pErasePage = new CErasePage(this);
	m_pErasePage->create(this, rcCtrl, IDC_STARTPAGE, WS_CHILD);

	m_pRestorePage = new CRestorePage(this);
	m_pRestorePage->create(this, rcCtrl, IDC_STARTPAGE, WS_CHILD);
}


BOOL CMobileToolsDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	Graphics graphics(pDC->m_hDC);
	graphics.DrawImage(*m_backImg, 0, 0, m_backImg->GetWidth(), m_backImg->GetHeight());

	if (m_validBackImg == FALSE)
	{
		m_btnMenu.SetBkGnd(pDC);
		m_btnMin.SetBkGnd(pDC);
		m_btnClose.SetBkGnd(pDC);
		m_btnPur.SetBkGnd(pDC);
		m_validBackImg = TRUE;
	}

	return TRUE;
}


HBRUSH CMobileToolsDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	if (nCtlColor == CTLCOLOR_BTN)  
	{
		switch (pWnd->GetDlgCtrlID())  
		{  
		case IDC_MAINPAGE_MENUBUTTON:  
			m_btnMenu.SetCtlColor(m_btnMenu.GetDC());
			break;
		case IDC_MAINPAGE_MINBUTTON:  
			m_btnMin.SetCtlColor(m_btnMin.GetDC());
			break;
		case IDC_MAINPAGE_CLOSEBUTTON:  
			m_btnClose.SetCtlColor(m_btnClose.GetDC());
			break;
		case IDC_MAINPAGE_PURCHBUTTON:  
			m_btnPur.SetCtlColor(m_btnPur.GetDC());
			break;
		default:  
			break;  
		}  
	}
	return NULL;
}

// Call After Click Close Bitmap Button
void CMobileToolsDlg::OnClickBtnClose(void)
{
	OnOK();
}



void CMobileToolsDlg::OnClickBtnMini(void)
{
	ShowWindow(SW_MINIMIZE);
}


void CMobileToolsDlg::OnClickBtnAbout(void)
{
	CAboutPage *aboutPage = new CAboutPage();
	aboutPage->DoModal();
}

void CMobileToolsDlg::OnClickBtnPurchase(void)
{
	CRegisterDlg *registerDlg = new CRegisterDlg();
	registerDlg->DoModal();
}


void CMobileToolsDlg::ReDrawBackGround(CRect rt_start)
{
	CRect rt_MainDlg;
	GetClientRect(&rt_MainDlg);

	CGdiPlusBitmapResource *m_mainMask;
	m_mainMask = new CGdiPlusBitmapResource;
	m_mainMask->Load(IDB_BACKMAINMASK1, _T("PNG"));

	rt_start = CRect(50,433,500,512);
	CClientDC dc(this);
	Graphics graphics(dc.m_hDC);
	graphics.DrawImage(*m_backImg,rt_start.left, rt_start.top,rt_start.left, rt_start.top,rt_start.Width(),rt_start.Height(),UnitPixel);
	graphics.DrawImage(*m_mainMask,rt_start.left, rt_start.top,rt_start.left, rt_start.top,rt_start.Width(),rt_start.Height(),UnitPixel);

	delete m_mainMask;
}


void CMobileToolsDlg::prepareAndroidEngine(void)
{
	if( AfxSocketInit() == FALSE)
	{ 
		AfxMessageBox(_T("Sockets Could Not Be Initialized"));
		exit(1);
	}

	// load 3rd-party libraries
	CADBWrapper::loadADBWrapper();
	CDriverInstallerWrapper::loadDriverInstaller();

	// install driver for android devices
	m_pUSBDebugDlg = NULL;
	m_pOfflineDlg = NULL;

	CDriverInstallerWrapper::installMain(this->m_hWnd);

	// start the thread monitoring android devices
#if 0
	m_pAdbPollThread = (CAdbPollThread*) CAdbPollThread::CreateObject();
	m_pAdbPollThread->setUiThread(this);
	m_pAdbPollThread->CreateThread();
#else
	bool bRet = false;
	DWORD nPid = 0;
	CString szProcName;

	// check if adb port is in use
	nPid = CMiscUtils::getPidFromTcpPort(ADB_PORT);
	if ( nPid != 0 ) {
		szProcName = CMiscUtils::getProcessNameFromID(nPid);
		if ( szProcName.CompareNoCase(OUR_ADB_PROCESS_NAME) != 0 ) {
			CConfirmDlg *dlg = new CConfirmDlg(this, L"Warning", L"Another program is now using port 5037. Do you want exchange with this program?");
			if (dlg->DoModal() == 1)
			{
				CMiscUtils::killProcess(nPid);
				Sleep(500);
			}
		} else {
			// or is using by our process, save the id and the path of that process.
			CMiscUtils::killProcess(nPid);
			Sleep(500);
		}
	}

	m_pAdbPollThread = (CAdbPollThread*)AfxBeginThread(RUNTIME_CLASS(CAdbPollThread), THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);
	m_pAdbPollThread->ResumeThread();
#endif
}


int CMobileToolsDlg::finalizeAndroidEngine(void)
{
	//m_pAdbPollThread->ExitInstance();

	WaitForSingleObject(m_pAdbPollThread->m_hThread, 0);

	// unload 3rd-party libraries
	CDriverInstallerWrapper::freeDriverInstaller();
	CADBWrapper::freeADBWrapper();

	return 0;
}

void CMobileToolsDlg::prepareIOSEngine(void)
{
	if ( CGlobal::g_pKDeviceDlls != NULL ) {
		return;
	}

	CGlobal::g_pKDeviceDlls = CDllsWrapper::getDllsWrapper();
	if (CGlobal::g_pKDeviceDlls->isSuccessLoad != DLL_LOAD_OK)
	{
		CConfirmDlg *dlg = new CConfirmDlg(this, L"Warning", L"Failed to load iTunes library, Do you want to install iTunes(v10+) on your computer?");
		if (dlg->DoModal() == 1)
		{
			ShellExecuteA(m_hWnd, "open", "http://www.apple.com/itunes/", NULL, NULL, SW_SHOW);
		}
		SAFE_DELETE(CGlobal::g_pKDeviceDlls);
		return;
	}

	// start the thread monitoring ios devices
	m_piTunesPollThread = (CiTunesPollThread *)AfxBeginThread(RUNTIME_CLASS(CiTunesPollThread), THREAD_PRIORITY_LOWEST, 0, CREATE_SUSPENDED);
	m_piTunesPollThread->ResumeThread();
}

int CMobileToolsDlg::finalizeIOSEngine(void)
{
	// m_piTunesPollThread->ExitInstance();

	WaitForSingleObject(m_piTunesPollThread->m_hThread, 0);

	SAFE_DELETE(CGlobal::g_pKDeviceDlls);
	
	return 0;
}



LRESULT CMobileToolsDlg::onDeviceAdded(WPARAM i_wParam, LPARAM i_lParam)
{
	LPCTSTR szNewDevID = (LPCTSTR)i_wParam;
	if ( m_pCurPage != NULL ) {
		m_pCurPage->onDeviceAdded(szNewDevID);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onDeviceRemoved(WPARAM i_wParam, LPARAM i_lParam)
{
	LPCTSTR szDisplayName = (LPCTSTR)i_wParam;
	if ( m_pCurPage != NULL ) {
		m_pCurPage->onDeviceRemoved(szDisplayName);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onContactCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onContactsCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onSmsCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onSmsCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onCalllogCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onCallLogsCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onPhotoCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onPhotosCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onMusicCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onMusicCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onVideoCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onVideosCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onAppCount(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nCount = (int)i_lParam;

	if ( m_pCurPage != NULL ) {
		m_pCurPage->onAppsCountChanged(nCount);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onConnectSuccess(WPARAM i_wParam, LPARAM i_lParam)
{
	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onConnectFail(WPARAM i_wParam, LPARAM i_lParam)
{
	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onBackupProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	BOOL bCompleteness = (BOOL)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onBackupProgress(bCompleteness, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onRestoreProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	BOOL bCompleteness = (BOOL)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onRestoreProgress(bCompleteness, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onScanDeletedFilesProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onEraseAppsProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onEraseAppsProgress(nRetCode, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onEraseMusicVideosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onEraseMusicVideosProgress(nRetCode, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onErasePhotosProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onErasePhotosProgress(nRetCode, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onEraseSystemDataProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onEraseSystemDataProgress(nRetCode, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onEraseOthersProgress(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if ( m_pCurPage!=NULL ) {
		m_pCurPage->onEraseOthersProgress(nRetCode, nProgress);
	}

	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onAndroidUSBMode(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if (m_pUSBDebugDlg == NULL)
	{
		m_pUSBDebugDlg = new CUSBDebugDlg(this);
		m_pUSBDebugDlg->DoModal();
		m_pUSBDebugDlg = NULL;
	}
	return LRESULT(0);
}

LRESULT CMobileToolsDlg::onAndroidOffline(WPARAM i_wParam, LPARAM i_lParam)
{
	int nRetCode = (int)i_wParam;
	int nProgress = (int)i_lParam;

	if (m_pOfflineDlg == NULL)
	{
		m_pOfflineDlg = new COfflineDlg(this);
		m_pOfflineDlg->DoModal();
		m_pOfflineDlg = NULL;
	}
	return LRESULT(0);
}

void CMobileToolsDlg::OnDestroy()
{
	CGlobal::g_bExit = TRUE;

	finalizeIOSEngine();
	finalizeAndroidEngine();

	CImgDialogBase::OnDestroy();

	// TODO: Add your message handler code here
}


void CMobileToolsDlg::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	//AfxMessageBox(_T("OK"), MB_OK);

	CImgDialogBase::OnOK();
}


void CMobileToolsDlg::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class
	//AfxMessageBox(_T("Cancel"), MB_OK);

	CImgDialogBase::OnCancel();
}


BOOL CMobileToolsDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	//if ( pMsg->message == WM_CLOSE ) {
	//	AfxMessageBox(_T("C"), MB_OK);
	//}

	return CImgDialogBase::PreTranslateMessage(pMsg);
}
