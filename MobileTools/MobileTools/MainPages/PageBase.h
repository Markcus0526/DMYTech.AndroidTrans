#pragma once

class CMobileToolsDlg;

// CPageBase

#define LISTCTRL_FONT_NAME			_T("MS Serif")
#define LISTCTRL_FONT_SIZE			50

enum {
	CHKBOXID_CONTACTS, 
	CHKBOXID_SMS,
	CHKBOXID_CALLLOGS,
	CHKBOXID_PHOTOS,
	CHKBOXID_MUSIC,
	CHKBOXID_VIDEOS,
	CHKBOXID_APPS,

	CHKBOXIDS_COUNT
};

class CPageBase : public CWnd
{
	DECLARE_DYNAMIC(CPageBase)

public:
	CPageBase(CMobileToolsDlg *i_pParent, LPCTSTR i_szPageClassName);
	virtual ~CPageBase();

	virtual void onDeviceAdded(LPCTSTR i_szNewDevID) = 0;
	virtual void onDeviceRemoved(LPCTSTR i_szDisplayName) = 0;

	virtual void onContactsCountChanged(int i_nContactsCount) {}
	virtual void onSmsCountChanged(int i_nSmsCount) {}
	virtual void onCallLogsCountChanged(int i_nCallLogsCount) {}
	virtual void onPhotosCountChanged(int i_nPhotosCount) {}
	virtual void onMusicCountChanged(int i_nMusicCount) {}
	virtual void onVideosCountChanged(int i_nVideosCount) {}
	virtual void onAppsCountChanged(int i_nAppsCount) {}

	virtual void onBackupProgress(BOOL i_bCompleteness, int i_nProgress) {}
	virtual void onRestoreProgress(BOOL i_bCompleteness, int i_nProgress) {}

	virtual void onEraseAppsProgress(int i_nRetCode, int i_nProgress) {}
	virtual void onEraseMusicVideosProgress(int i_nRetCode, int i_nProgress) {}
	virtual void onErasePhotosProgress(int i_nRetCode, int i_nProgress) {}
	virtual void onEraseSystemDataProgress(int i_nRetCode, int i_nProgress) {}
	virtual void onEraseOthersProgress(int i_nRetCode, int i_nProgress) {}

	virtual void exitCurrentJob() = 0;

	BOOL create(CWnd *i_pParent, RECT &i_rect, UINT i_nID, DWORD i_dwStyle);
	BOOL registerWindowClass(LPCTSTR i_szClassName);

	void prepareBackBitmap(CDC *i_pParentDC);
	void drawBackBitmap(CRect &i_rtDrawingArea);
	void drawText(LPCTSTR i_szText, CRect &i_rtDrawingArea, COLORREF i_clrText=RGB(0,0,0), COLORREF i_clrShadow=0xffffffff);

protected:
	DECLARE_MESSAGE_MAP()

protected:
	CFont m_fntListCtrl;
	CFont m_fntText;

	CString m_szWindowClassName;
	CMobileToolsDlg *m_pParent;

	CBitmap m_bmpBack;
};


