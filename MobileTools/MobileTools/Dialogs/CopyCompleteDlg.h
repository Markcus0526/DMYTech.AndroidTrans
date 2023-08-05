#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// CCopyCompleteDlg dialog

class CCopyCompleteDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CCopyCompleteDlg)

public:
	CCopyCompleteDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCopyCompleteDlg();

// Dialog Data
	enum { IDD = IDD_COPYCOMPLETEDLG };
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgIcon;
	CTransStatic m_txtTitle;
	CTransStatic m_title;

	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnLearn;
	CGdiPlusButton m_btnNotNow;
	BOOL m_validBackImg;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual BOOL OnInitDialog();
	void SetMainControls();
	afx_msg void OnPaint();
	void OnClickBtnLearnMore(void);
	void OnClickBtnNotNow(void);
};
