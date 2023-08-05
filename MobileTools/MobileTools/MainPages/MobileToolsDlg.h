// MobileToolsDlg.h : 头文件
//

#pragma once

#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "../Controls/ImgDialogBase.h"
#include "../Controls/TransStatic.h"
#include "resource.h"
#include "../Controls/Gdiplusbitmap.h"
#include "StartPage.h"
#include "CopyPage.h"
#include "BackupPage.h"
#include "ErasePage.h"
#include "RestorePage.h"
#include "USBDebugDlg.h"
#include "OfflineDlg.h"
#include "PageBase.h"

class CStartPage;
class CCopyPage;
class CBackupPage;
class CErasePage;
class CRestorePage;

#include "AdbPollThread.h"
#include "iTunesPollThread.h"

class CSocket;

// CMobileToolsDlg 对话框
class CMobileToolsDlg : public CImgDialogBase
{
// 构造
public:
	CMobileToolsDlg(CWnd* pParent = NULL);	// 标准构造函数
	~CMobileToolsDlg();

// 对话框数据
	enum { IDD = IDD_MOBILETOOLS };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	// Task event handlers
	LRESULT onDeviceAdded(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onDeviceRemoved(WPARAM i_wParam, LPARAM i_lParam);

	LRESULT onContactCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onSmsCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onCalllogCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onPhotoCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onMusicCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onVideoCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onAppCount(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onConnectSuccess(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onConnectFail(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onBackupProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onRestoreProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onScanDeletedFilesProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onEraseAppsProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onEraseMusicVideosProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onErasePhotosProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onEraseOthersProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onEraseSystemDataProgress(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onAndroidUSBMode(WPARAM i_wParam, LPARAM i_lParam);
	LRESULT onAndroidOffline(WPARAM i_wParam, LPARAM i_lParam);
	
	DECLARE_MESSAGE_MAP()

private:
	CTransStatic m_txtTitle;

private:
	void SetMainControls(void);
	
private:	
	CGdiPlusButton m_btnClose;
	BOOL m_validBackImg;
	CGdiPlusButton m_btnMenu;
	CGdiPlusButton m_btnMin;
	CGdiPlusButton m_btnPur;
	
public:
	CGdiPlusBitmapResource* m_backImg;



public:
	CPageBase *m_pCurPage;

	CStartPage* m_pStartPage;
	CCopyPage* m_pCopyPage;
	CBackupPage* m_pBackupPage;
	CErasePage* m_pErasePage;
	CRestorePage* m_pRestorePage;
	CUSBDebugDlg* m_pUSBDebugDlg;
	COfflineDlg* m_pOfflineDlg;

	void OnClickBtnClose(void);
	void OnClickBtnMini(void);
	void OnClickBtnAbout(void);
	void OnClickBtnPurchase(void);

	void ReDrawBackGround(CRect rt_start);


private:
	void prepareAndroidEngine(void);
	int finalizeAndroidEngine(void);
	CAdbPollThread *m_pAdbPollThread;
	CiTunesPollThread *m_piTunesPollThread;

	void prepareIOSEngine(void);
	int finalizeIOSEngine(void);

public:
	afx_msg void OnDestroy();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
