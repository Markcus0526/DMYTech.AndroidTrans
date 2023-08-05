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

class CMobileToolsDlg;
class CMyBackupPackage;
class CProgressDlg;

// CCopyPage

#define COPYPAGE_WINDOWCLASS    _T("CopyPage")  // Window class name

#define DEFAULT_SOURCE_DEVICE		_T("Source")
#define SOURCE_DEVICE_TOOLTIP		_T("Please select the source device.")
#define DEFAULT_DEST_DEVICE			_T("Destination")
#define DEST_DEVICE_TOOLTIP			_T("Please select the destination device.")

class CCopyPage : public CPageBase
{
	DECLARE_DYNAMIC(CCopyPage)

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
	void onRestoreProgress(BOOL i_bCompleteness, int i_nProgress);

	void exitCurrentJob();

	// CCopyPage functions
public:
	CCopyPage(CMobileToolsDlg* pParent);
	virtual ~CCopyPage();

protected:
	DECLARE_MESSAGE_MAP()

public:
	// Window Event Handlers
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual void PreSubclassWindow();

private:
	CMyBackupPackage *m_pBackupPackage;

	// Devices
	CDeviceTempl *m_devSource;
	CDeviceTempl *m_devDest;
	CString m_szSrcDisplayName;
	CString m_szDstDisplayName;
	CGetCountsInfoTask *m_pGetCountsInfoTask;
	CBackupTask *m_pBackupTask;
	CRestoreTask *m_pRestoreTask;

	// UI controls
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgContacts;
	CGdiPlusBitmapResource* m_imgMusics;
	CGdiPlusBitmapResource* m_imgMsgs;
	CGdiPlusBitmapResource* m_imgPhotos;
	CGdiPlusBitmapResource* m_imgApps;
	CGdiPlusBitmapResource* m_imgCallLogs;
	CGdiPlusBitmapResource* m_imgVideos;
	CGdiPlusBitmapResource* m_chkBtn[CHKBOXIDS_COUNT];
	CGdiPlusBitmapResource* m_chkClearTarget;
	
	CGdiPlusBitmapResource* m_imgSourcePhone;
	CGdiPlusBitmapResource* m_imgDestPhone;
	CGdiPlusBitmapResource* m_imgConnected;

	CAnimateCtrl* m_anmItems[CHKBOXIDS_COUNT];

	CRect* m_rtCheckBtn[CHKBOXIDS_COUNT];
	BOOL m_countItems[CHKBOXIDS_COUNT];
	CRect* m_rtChkClearTarget;
	CRect m_backBtnRect;
	CRect m_FailedRect[2];
	UINT m_nCheckedStates;
	UINT m_nDisableStates;
	BOOL m_bChkClearTarget;

	CProgressDlg *m_pProgDlg;
	

	CBitmap m_backParentBmp;
	CTransStatic m_txtTitle;
	CTransStatic m_txtClearChk;
	CTransStatic m_txtFailedSource;
	CTransStatic m_txtFailedDest;

	CGdiPlusButton m_btnBack;
	CGdiPlusButton m_btnStart;
	CGdiPlusButton m_btnFlip;

	CString m_strContact;
	CString m_strMusics;
	CString m_strMsgs;
	CString m_strPhotos;
	CString m_strApps;
	CString m_strCallLogs;
	CString m_strVideos;

	BOOL m_bSourceFlag;
	BOOL m_bDestFlag;

	CSkinListCtrl m_lstSource;
	CSkinListCtrl m_lstDest;
	CxSkinButton m_btnSourceCombo;
	CxSkinButton m_btnDestCombo;	
	
private:
	void OnClickBtnBack(void);
	void OnClickBtnFlip(void);
	void OnClickBtnStart(void);
	void OnClickSourceList(NMHDR* pNMHDR, LRESULT* pResult);
	void OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult);
	void OnClickBtnSourceCombo(void);
	void OnClickBtnDestCombo(void);

	void SetPhoneImg(int phoneResource);
	void SetDestPhoneImg(int phoneResource);
	bool CheckDeviceState(CString deviceName);
	
private:
	void redrawSourceContents();
	void redrawDestContents();

	void redrawContactsCount();
	void redrawSmsCount();
	void redrawCallLogsCount();
	void redrawPhotosCount();
	void redrawMusicCount();
	void redrawVideosCount();
	void redrawAppsCount();

	void selectSourceDevice();
	void refreshSourceDeviceList();
	void selectDestDevice();
	void refreshDestDeviceList();

	void clearContentCounts();

	// Update names of source/destination devices.
	void refreshSourceDeviceName();
	void refreshDestDeviceName();

	// Update images of source/destination devices.
	void refreshSourceDeviceImage();
	void refreshDestDeviceImage();

	// Fold the opened lists.
	void rollupDeviceLists();

	void sendCountInfosRequest();
	void sendBackupRequest();
	void sendRestoreRequest();

	void ResetSourceCounts();
	// animate loading avi
	void SetAnimationVisible(int index, BOOL show);
	// check device type: android, iphone etc.
	BOOL CheckDeivceKind(int index);
};
