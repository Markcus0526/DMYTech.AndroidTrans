#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// CRegisterDlg dialog

class CRegisterDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CRegisterDlg)

public:
	CRegisterDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRegisterDlg();

// Dialog Data
	enum { IDD = IDD_REGISTERDLG };
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgIcon;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CTransStatic m_eMail;
	CTransStatic m_code;
	CEdit m_txtEmail;
	CEdit m_txtCode;

	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnRegister;
	CGdiPlusButton m_btnContinue;
	CGdiPlusButton m_btnBuy;
	BOOL m_validBackImg;
	CFont m_Textfont;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	void SetMainControls(void);
	void DrawContents(void);
	void OnClickBtnContinue(void);
	void OnClickBtnRegister(void);
	void OnClickBtnBuyNow(void);
};
