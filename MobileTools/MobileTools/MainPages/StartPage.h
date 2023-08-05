#pragma once

#include "MobileToolsDlg.h"
#include "TransStatic.h"
#include "GdiPlusButton.h"
#include "GdiPlusBitmap.h"

#include "PageBase.h"

class CMobileToolsDlg;

// CStartPage

#define STARTPAGE_WINDOWCLASS    _T("StartPage")  // Window class name

class CStartPage : public CPageBase
{
	DECLARE_DYNAMIC(CStartPage)

	// CPageBase functions
public:
	void onDeviceAdded(LPCTSTR i_szNewDevID);
	void onDeviceRemoved(LPCTSTR i_szDevID);

	void onContactsCountChanged(int i_nContactsCount);
	void onSmsCountChanged(int i_nSmsCount);
	void onCallLogsCountChanged(int i_nCallLogsCount);
	void onPhotosCountChanged(int i_nPhotosCount);
	void onMusicCountChanged(int i_nMusicCount);
	void onVideosCountChanged(int i_nVideosCount);
	void onAppsCountChanged(int i_nAppsCount);

	void exitCurrentJob();

public:
	CStartPage(CMobileToolsDlg* pParent);
	virtual ~CStartPage();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual void PreSubclassWindow();

private:
	CGdiPlusBitmapResource* m_backImg;
	CBitmap m_backParentBmp;
	CTransStatic m_txtTitle;

	CTransStatic m_titleCopy;
	CTransStatic m_titleBackup;
	CTransStatic m_titleRestore;
	CTransStatic m_titleErase;
	CTransStatic m_msgCopy;
	CTransStatic m_msgBackup;
	CTransStatic m_msgRestore;
	CTransStatic m_msgErase;
	

	CGdiPlusButton m_btnCopy;
	CGdiPlusButton m_btnBackup;
	CGdiPlusButton m_btnRestore;
	CGdiPlusButton m_btnErase;
	CGdiPlusButton m_btnStart;

	int m_selMethod;

private:
	void OnClickBtnCopy(void);
	void OnClickBtnBackup(void);
	void OnClickBtnRestore(void);
	void OnClickBtnErase(void);
	void OnClickBtnStart(void);

	void showCurrentMethodText();

	void ReDrawBackGround(CRect rt_start);

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
};


