#pragma once
#include "afxwin.h"
#include "atltypes.h"
#include "afxext.h"
#include "ImgDialogBase.h"
#include "TransStatic.h"
#include "resource.h"
#include "Gdiplusbitmap.h"
#include "GdiPlusButton.h"

// CEraseScan dialog

class CEraseScan : public CImgDialogBase
{
	DECLARE_DYNAMIC(CEraseScan)

public:
	CEraseScan(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEraseScan();

// Dialog Data
	enum { IDD = IDD_ERASESCAN };
	CWinThread* m_pProcessThread;
	BOOL bstopthread; // cwinthread flag member

	//***********  define animation control*************//
	CAnimateCtrl	m_AnimateCtrl[8]; // creat animation control
	CRect rt_animation[8];
	CAnimateCtrl	m_progressCtrl;

	//***********  end define animation control*************//

	CTransStatic m_txtItem[8];
	CRect rt_recordcount[8];   // init  setbackground control

	CTransStatic m_txtTitle;
	CTransStatic m_txtPercent;

	CGdiPlusButton m_btnClose;

	CGdiPlusBitmapResource* m_checkImg;

	CFont m_percentfont;
	CRect rt_percent;// init  setbackground control
	CRect rt_status[5];   // init  setbackground control

	// user define function 
	void ProgressStatus();  // virtual function
	void EraserStart();
	void Drawpercent(CString str_percent);
	void DrawStatus(int nIndex,int nStatuspercent);

	void SetMainControls(void);
	void DrawProgressBar(int npercent);

	// user define member and function
	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusButton m_btnEraseCancel;

	CFont m_textfont;
	CFont m_stringfont;
	CFont m_string_bigfont;

	// user define function

	void OnClickBtnStart();
	void DisplayInformation();
	// end
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
};
