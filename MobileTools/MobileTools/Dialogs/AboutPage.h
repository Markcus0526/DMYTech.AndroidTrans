#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"
// CAboutPage dialog

class CAboutPage : public CImgDialogBase
{
	DECLARE_DYNAMIC(CAboutPage)

public:
	CAboutPage(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAboutPage();

// Dialog Data
	enum { IDD = IDD_ABOUTPAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

private:
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgIcon;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CTransStatic m_version;
	CTransStatic m_content;

	CTransStatic m_linkDescription;
	CTransStatic m_link;

	CTransStatic m_copyright;

	CGdiPlusButton m_btnClose;
	BOOL m_validBackImg;

public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	void SetMainControls(void);
	void DrawContents(void);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};
