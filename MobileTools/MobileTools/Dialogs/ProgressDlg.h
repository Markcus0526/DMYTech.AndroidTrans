#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"
#include "ProgressBar.h"
// CProgressDlg dialog

class CProgressDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CProgressDlg)

public:
	CProgressDlg(LPTSTR title, LPTSTR smallTitle, CWnd* pParent = NULL);   // standard constructor
	virtual ~CProgressDlg();

// Dialog Data
	enum { IDD = IDD_PROGRESSDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgIcon;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CTransStatic m_description;

	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnCancel;
	
	BOOL m_validBackImg;
	
	LPTSTR m_FirstTitle;
	LPTSTR m_smallTitle;
	CProgressBar *m_progress;
	CBitmap m_backBitmap;
	DECLARE_MESSAGE_MAP()

public:
	CWinThread* m_pProcessThread;
	BOOL bstopthread; // cwinthread flag member
public:
	int m_nPercent;
	int m_nMaxProgressValue;
	int m_nCurrentValue;
	BOOL m_bHalfPercent;
	CAnimateCtrl m_progressCtrl;

	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	void SetMainControls();
	void DrawContents();
//	afx_msg void OnTimer(UINT_PTR nIDEvent);
	void SetProgressMaxValue(int value);
	void SetProgressValue(int value);
	void DrawPercent(int i_nValue);
	void SetProgressStart();
	void OnExitDlg();
	afx_msg void OnDestroy();
};
