#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// CEraseNotice dialog

class CEraseNotice : public CImgDialogBase
{
	DECLARE_DYNAMIC(CEraseNotice)

public:
	CEraseNotice(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEraseNotice();

// Dialog Data
	enum { IDD = IDD_ERASENOTICE };
	CTransStatic m_txtTitle;
	CGdiPlusButton m_btnClose;

	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusButton m_btnEraseStart;

	CFont m_textfont;

	CFont m_stringfont;
	CFont m_string_bigfont;
	CEdit m_confirmdelete;
	CString m_strDel;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	void OnClickBtnStart();
	void DisplayInformation();

	void SetMainControls(void);
	afx_msg void OnBnClickedOk();
};
