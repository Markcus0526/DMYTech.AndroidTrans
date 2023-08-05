#pragma once

#include "MobileToolsDlg.h"
#include "TransStatic.h"
#include "GdiPlusButton.h"
#include "GdiPlusBitmap.h"
#include "SkinListCtrl.h"
#include "xSkinButton.h"

#include "PageBase.h"
#include "DeviceTempl.h"
#include "GetCountsInfoTask.h"
#include "BackupTask.h"

class CMobileToolsDlg;
class CProgressDlg;

// CBackupPage

#define BACKUPPAGE_WINDOWCLASS    _T("BackupPage")

class CBackupPage : public CPageBase
{
	DECLARE_DYNAMIC(CBackupPage)

	// CPageBase functions
public:
	void onDeviceAdded(LPCTSTR i_szNewDevID);
	void onDeviceRemoved(LPCTSTR i_szDisplayName);

	void onContactsCountChanged(int i_nContactsCount);
	void onSmsCountChanged(int i_nSmsCount);
	void onCallLogsCountChanged(int i_nCallLogsCount);
	void onPhotosCountChanged(int i_nPhotosCount);
	void onMusicCountChanged(int i_nMusicCount);
	void onVideosCountChanged(int i_nVideosCount);
	void onAppsCountChanged(int i_nAppsCount);

	void onBackupProgress(BOOL i_bCompleteness, int i_nProgress);

	void exitCurrentJob();

	// CBackupPage functions
public:
	CBackupPage(CMobileToolsDlg* pParent);
	virtual ~CBackupPage();

	CGetCountsInfoTask *m_pGetCountsInfoTask;
	CBackupTask *m_pBackupTask;
	CDeviceTempl *m_devSource;
	CString m_szSrcDisplayName;

	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgContacts;
	CGdiPlusBitmapResource* m_imgMusics;
	CGdiPlusBitmapResource* m_imgMsgs;
	CGdiPlusBitmapResource* m_imgPhotos;
	CGdiPlusBitmapResource* m_imgApps;
	CGdiPlusBitmapResource* m_imgCallLogs;
	CGdiPlusBitmapResource* m_imgVideos;
	CGdiPlusBitmapResource* m_chkBtn[CHKBOXIDS_COUNT];

	CAnimateCtrl* m_anmItems[CHKBOXIDS_COUNT];

	CGdiPlusBitmapResource* m_imgSourcePhone;
	CGdiPlusBitmapResource* m_imgConnected;

	CRect* m_rtCheckBtn[CHKBOXIDS_COUNT];
	BOOL m_countItems[CHKBOXIDS_COUNT];
	CRect m_backBtnRect;
	CRect m_FailedRect;
	UINT m_nCheckedStates;
	UINT m_nDisableStates;

	CBitmap m_backParentBmp;
	CTransStatic m_txtTitle;
	CTransStatic m_txtContacts;
	CTransStatic m_txtMusics;
	CTransStatic m_txtMsgs;
	CTransStatic m_txtPhotos;
	CTransStatic m_txtApps;
	CTransStatic m_txtCallLogs;
	CTransStatic m_txtVideos;
	CTransStatic m_txtFailedSource;

	CGdiPlusButton m_btnBack;
	CGdiPlusButton m_btnStart;

	CString m_strContact;
	CString m_strMusics;
	CString m_strMsgs;
	CString m_strPhotos;
	CString m_strApps;
	CString m_strCallLogs;
	CString m_strVideos;

public:
	BOOL m_bListFlag;
	CSkinListCtrl m_lstSource;
	CxSkinButton m_btnCombo;

	CProgressDlg *m_pProgDlg;

private:
	void selectSourceDevice();
	void refreshSourceDeviceList();

	void redrawSourceContents();

	void redrawContactsCount();
	void redrawSmsCount();
	void redrawCallLogsCount();
	void redrawPhotosCount();
	void redrawMusicCount();
	void redrawVideosCount();
	void redrawAppsCount();

	void SetPhoneImg(int phoneResource);

	void OnClickBtnSourceCombo(void);
	void OnClickBtnStart(void);
	void OnClickBtnBack(void);
	void OnClickSourceList(NMHDR* pNMHDR, LRESULT* pResult);

	void clearContentCounts();

	void refreshDeviceImage();
	void refreshDeviceName();

	// Fold the opened lists.
	void rollupDeviceLists();

	// to agent
	void sendCountInfosRequest();
	void sendBackupRequest();

	void ResetSourceCounts();
	// animate loading avi
	void SetAnimationVisible(int index, BOOL show);

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};


