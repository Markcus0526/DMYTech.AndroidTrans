#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// COfflineDlg dialog

class COfflineDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(COfflineDlg)

public:
	COfflineDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~COfflineDlg();

// Dialog Data
	enum { IDD = IDD_CONFIRMDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	CGdiPlusBitmapResource* m_backImg;

	CGdiPlusButton m_btnClose;
	BOOL m_validBackImg;

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void SetMainControls();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);	
};
