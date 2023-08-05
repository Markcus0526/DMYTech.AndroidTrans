#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// COpenUSBDebug dialog

class CUSBDebugDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CUSBDebugDlg)

public:
	CUSBDebugDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CUSBDebugDlg();

// Dialog Data
	enum { IDD = IDD_OPENUSBDEBUG };
	CGdiPlusBitmapResource* m_backImg;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CTransStatic m_description;
	CTransStatic m_txtStep1;
	CTransStatic m_txtStep2;
	CTransStatic m_txtStep3;
	CTransStatic m_txtStep4;

	CGdiPlusButton m_btnForAndroid1;
	CGdiPlusButton m_btnForAndroid2;
	CGdiPlusButton m_btnForAndroid3;
	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnOK;
	CGdiPlusBitmapResource* m_imgDebug1;
	CGdiPlusBitmapResource* m_imgDebug2;
	CGdiPlusBitmapResource* m_imgDebug3;
	CGdiPlusBitmapResource* m_imgDebug4;

	BOOL m_validBackImg;
	CBitmap m_bmpBack;
	int m_selectIndex;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	void SetMainControls();
	void GetAndroidImages(int androidType);
	void OnClickBtnAndroid1();
	void OnClickBtnAndroid2();
	void OnClickBtnAndroid3();
	void prepareBackBitmap(CDC *i_pParentDC);
	void drawBackBitmap(CRect &i_rtDrawingArea);
};
