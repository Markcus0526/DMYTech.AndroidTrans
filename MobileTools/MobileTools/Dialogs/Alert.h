#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"


// CAlert dialog

class CAlert : public CImgDialogBase
{
	DECLARE_DYNAMIC(CAlert)

public:
	CAlert(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAlert();

// Dialog Data
	enum { IDD = IDD_ALERT };
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgIcon;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CTransStatic m_link;

	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnOK;
	BOOL m_validBackImg;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	void SetMainControls();
};
