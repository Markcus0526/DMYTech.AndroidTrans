#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"
#include "EraseProcess.h"

// CEraseFactory dialog

class CEraseFactory : public CImgDialogBase
{
	DECLARE_DYNAMIC(CEraseFactory)

public:
	CEraseFactory(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEraseFactory();

// Dialog Data
	enum { IDD = IDD_ERASEFACTORY };
	CTransStatic m_txtTitle;
	CGdiPlusButton m_btnClose;


	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusButton m_btnEraseStart;

	CFont m_textfont;

	CFont m_stringfont;
	CFont m_string_bigfont;


	// user define function

	void OnClickBtnStart();
	void DisplayInformation();
	void SetMainControls(void);
	void OnClickBtnClose(void);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};
