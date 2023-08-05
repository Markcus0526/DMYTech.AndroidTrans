#pragma once
#include "MobileToolsDlg.h"
#include "TransStatic.h"
#include "GdiPlusButton.h"
#include "GdiPlusBitmap.h"
#include "xSkinButton.h"
#include "SkinListCtrl.h"

#include "PageBase.h"

class CMobileToolsDlg;
class CEraseTask;
class CEraseProcess;

// CErasePage


#define ERASEPAGE_WINDOWCLASS		_T("ErasePage")

class CErasePage : public CPageBase
{
	DECLARE_DYNAMIC(CErasePage)

	// CPageBase functions
public:
	void onDeviceAdded(LPCTSTR i_szNewDevID);
	void onDeviceRemoved(LPCTSTR i_szDisplayName);

	void onEraseAppsProgress(int i_nRetCode, int i_nProgress);
	void onEraseMusicVideosProgress(int i_nRetCode, int i_nProgress);
	void onErasePhotosProgress(int i_nRetCode, int i_nProgress);
	void onEraseSystemDataProgress(int i_nRetCode, int i_nProgress);
	void onEraseOthersProgress(int i_nRetCode, int i_nProgress);

	void exitCurrentJob();

	void sendEraseRequest();

	// CErasePage functions
public:
	CErasePage(CMobileToolsDlg* pParent);
	virtual ~CErasePage();

	// user define
		CxSkinButton m_btnSkinCombo;
		BOOL bcombo_flag;
		CSkinListCtrl m_lstDest;
		BOOL m_bListFlag;
	// end user define


protected:
	DECLARE_MESSAGE_MAP()
	
private:
	void DisplayInformation();  // draw text - main information: ex: Why Need This Tool?
	void DrawTakelook(BOOL bfocus); // display string_take a look 

private:
	CEraseProcess *m_pEraseProcessDlg;

	CEraseTask *m_pEraseTask;
	CDeviceTempl *m_devDest;
	CString m_szDstDisplayName;

	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgSelectPhone;
	CGdiPlusBitmapResource* m_imgConnected;
	CBitmap m_backParentBmp;
	CTransStatic m_txtTitle;
	CTransStatic m_txtConnectFail;
	CGdiPlusButton m_btnBack;
	CGdiPlusButton m_btnEraseStart;
	CFont m_Textfont[4];    // string_take a look  font: init when creat class member init 

	CRect rt_takelook;    // string_take a look_ crect
	CRect m_backBtnRect;
	CRect m_FailedRect;

	BOOL btakelook_focus;  // display current focus status

	void OnClickBtnStart(void);
	void OnClickBtnBack(void);
	void OnClickBtnDestCombo();
	void OnClickDestList(NMHDR* pNMHDR, LRESULT* pResult);

	void SetPhoneImg(int phoneResource);

	void redrawDestContents(void);

	void selectDestDevice();
	void refreshDestDeviceList();

	void refreshDeviceImage();
	void refreshDeviceName();

public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

public:
	void onEraseProcessDlgReturned ( int i_nRetID );
};