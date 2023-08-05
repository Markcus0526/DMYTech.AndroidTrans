#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// CConfirmDlg dialog

class CConfirmDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CConfirmDlg)

public:
	CConfirmDlg(CWnd* pParent, CString title, CString content);   // standard constructor
	virtual ~CConfirmDlg();

// Dialog Data
	enum { IDD = IDD_CONFIRMDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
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
	CGdiPlusButton m_btnCancel;
	CGdiPlusButton m_btnConfirm;
	BOOL m_validBackImg;
	CString m_strTitle;
	CString m_strContent;

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void SetMainControls();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);	
};
