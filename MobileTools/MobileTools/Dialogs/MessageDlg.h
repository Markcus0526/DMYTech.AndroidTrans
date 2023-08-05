#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

#define MESSAGE_TYPE_INFORMATION			0
#define MESSAGE_TYPE_ALERT					1
#define MESSAGE_TYPE_QUESTION				2

// CMessageDlg dialog

class CMessageDlg : public CImgDialogBase
{
	DECLARE_DYNAMIC(CMessageDlg)

public:
	CMessageDlg(CWnd* pParent, CString title, CString content, int nType);   // standard constructor
	virtual ~CMessageDlg();

	// Dialog Data
	enum { IDD = IDD_MESSAGEDLG };

private:
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusBitmapResource* m_imgInformation;
	CGdiPlusBitmapResource* m_imgAlert;
	CGdiPlusBitmapResource* m_imgQuestion;
	CTransStatic m_txtTitle;
	CTransStatic m_title;
	CGdiPlusButton m_btnClose;
	CGdiPlusButton m_btnOK;
	CGdiPlusButton m_btnYes;
	CGdiPlusButton m_btnNo;
	BOOL m_validBackImg;
	CString m_strTitle;
	CString m_strContent;
	int m_nType;		//0:information; 1:alert; 2:question

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	void SetMainControls(void);
	void DrawContents(void);
};
