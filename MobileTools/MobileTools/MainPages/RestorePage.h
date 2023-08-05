#pragma once
#include "MobileToolsDlg.h"
#include "TransStatic.h"
#include "GdiPlusButton.h"
#include "GdiPlusBitmap.h"
#include "SkinListCtrl.h"
#include "xSkinButton.h"
#include "RestoreTask.h"
#include "PageBase.h"
#include "DeviceTempl.h"

class CMobileToolsDlg;
class CMyBackupPackage;
class CProgressDlg;

// CRestorePage

#define RESTOREPAGE_WINDOWCLASS		_T("RestorePage")

class CRestorePage : public CPageBase
{
	DECLARE_DYNAMIC(CRestorePage)

	// CPageBase functions
public:
	void onDeviceAdded(LPCTSTR i_szNewDevID);
	void onDeviceRemoved(LPCTSTR i_szDisplayName);

	void onRestoreProgress(BOOL i_bCompleteness, int i_nProgress);

	void exitCurrentJob();

	// CRestorePage functions
public:
	CRestorePage(CMobileToolsDlg *pParent);
	virtual ~CRestorePage();

protected:
	DECLARE_MESSAGE_MAP()

private:
	CMyBackupPackage *m_pBackupPackage;
	CRestoreTask *m_pRestoreTask;
	CDeviceTempl *m_devDest;
	CString m_szDstDisplayName;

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

	CGdiPlusBitmapResource* m_imgDestPhone;
	CGdiPlusBitmapResource* m_imgConnected;
	CGdiPlusBitmapResource* m_backCbo;

	CRect* m_rtCheckBtn[CHKBOXIDS_COUNT];
	CRect* m_rtChkClearTarget;
	CRect m_backBtnRect;
	CRect m_FailedRect;
	UINT m_nCheckedStates;
	UINT m_nDisableStates;
	BOOL m_bChkClearTarget;

	CProgressDlg *m_pProgDlg;


	CBitmap m_backParentBmp;
	CTransStatic m_txtTitle;
	CTransStatic m_txtContacts;
	CTransStatic m_txtMusics;
	CTransStatic m_txtMsgs;
	CTransStatic m_txtPhotos;
	CTransStatic m_txtApps;
	CTransStatic m_txtCallLogs;
	CTransStatic m_txtVideos;
	CTransStatic m_txtClearChk;
	CTransStatic m_txtFailedDest;
	CTransStatic m_txtNoFiles;

	CGdiPlusButton m_btnBack;
	CGdiPlusButton m_btnStart;
	CGdiPlusButton m_imgArrow;
	CGdiPlusButton m_btnAdd;

	CString m_strContact;
	CString m_strMusics;
	CString m_strMsgs;
	CString m_strPhotos;
	CString m_strApps;
	CString m_strCallLogs;
	CString m_strVideos;

public:
	BOOL m_bDestFlag;
	BOOL m_bMainListFlag;
	BOOL m_bListContentFlag;
	CSkinListCtrl m_lstDest;
	CxSkinButton m_btnDestCombo;
	CxSkinButton m_btnMainCombo;
	CSkinListCtrl m_lstBackupType;
	CSkinListCtrl m_lstBackupFiles;
	CSkinListCtrl m_ListNoContent;
	CString *arrBackupTypes;

	int ntem;

public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	
	void OnClickBtnBackupType();
	void OnClickBtnDestDev(void);
	void OnClickBtnStart(void);
	void OnClickBtnBack();

	void OnClickBackupTypeList(NMHDR* pNMHDR, LRESULT* pResult);
	void OnClickBackupFileList(NMHDR* pNMHDR, LRESULT* pResult);
	void OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult);

	void redrawDestContents(void);
	void redrawContactsCount();
	void redrawSmsCount();
	void redrawCallLogsCount();
	void redrawPhotosCount();
	void redrawMusicCount();
	void redrawVideosCount();
	void redrawAppsCount();
	void clearContentCounts();

	void SetDestPhoneImg(int phoneResource);
	bool CheckDeviceState(CString deviceName);
	void drawBackupTypeList();

	void selectDestDevice();
	void refreshDestDeviceList();

	void refreshDeviceImage();
	void refreshDeviceName();
	
	void EraseBackupTypeList();
	void showBackupFileList();

	void refreshBackupFileList();

	// to agent
	void sendRestoreRequest();
};
