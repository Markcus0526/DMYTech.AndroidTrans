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

class CErasePage;

// CEraseProcess dialog

typedef enum {
	UI_ERASE_ITEM_APPS, 
	UI_ERASE_ITEM_MUSICVIDEOS,
	UI_ERASE_ITEM_PHOTOS,
	UI_ERASE_ITEM_SYSTEM_DATA,
	UI_ERASE_ITEM_OTHERS,

	UI_ERASE_ITEMS_COUNT
};

class CEraseProcess : public CImgDialogBase
{
	DECLARE_DYNAMIC(CEraseProcess)

public:
	CEraseProcess(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEraseProcess();

// Dialog Data
	enum { IDD = IDD_ERASEPROCESS };

	void drawStatus (int i_nItem, int i_nProgress);
	void ok ();
	void cancel ();

private:
	//CWinThread* m_pProcessThread;
	// BOOL bstopthread; // cwinthread flag member

	CErasePage *m_pParent;

	CTransStatic m_txtTitle;
	CTransStatic m_txtPercent;

	//CTransStatic m_txtEraseStatus[UI_ERASE_ITEMS_COUNT];

	CGdiPlusButton m_btnClose;

	CGdiPlusBitmapResource* m_checkImg;

	CFont m_percentfont;
	CRect rt_percent;// init  setbackground control
	CRect rt_status[UI_ERASE_ITEMS_COUNT];   // init  setbackground control

	//* animation control
	CAnimateCtrl	m_progressCtrl;


	// end animation control

	
	// user define function 
	//void ProgressStatus();  // virtual function
	//void EraserStart();
	//void Drawpercent(CString str_percent);
	void DrawProgressBar(int npercent);// npercent: max:100 min=0; frame count = 50;

	void SetMainControls(void);

	void DrawCheckBitmap(int nIndex);
	BOOL bcheck_bitmap[UI_ERASE_ITEMS_COUNT];

private:
	CBitmap m_backBitmap;
	BOOL m_validBackImg;

	CGdiPlusBitmapResource* m_backImg;
	CGdiPlusButton m_btnEraseCancel;

	CFont m_textfont;
	CFont m_fnItem;
	CFont m_fnDesc;
	CFont m_string_bigfont;

	// user define function

	void OnClickBtnStart();
	void DisplayInformation();

	void displayText(CString &i_szText, CRect &i_rect);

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
