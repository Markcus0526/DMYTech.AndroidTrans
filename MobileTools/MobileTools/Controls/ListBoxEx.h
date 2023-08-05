#pragma once


// CListBoxEx
#include <afxtempl.h>
#include "../stdafx.h"
#include "../resource.h"
#include "../MobileTools.h"
//#include "ListBoxEx.h"


class CListBoxEx : public CListBox
{
	DECLARE_DYNAMIC(CListBoxEx)

public:
	CListBoxEx();
	virtual ~CListBoxEx();


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListBoxCH)
	public:
		virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);
		virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMIS);
		virtual int CompareItem( LPCOMPAREITEMSTRUCT lpCompareItemStruct );

	//************** member define*************//;
	
		CBitmap m_btcheck;

		CFont m_Textfont;
		CFont m_Datefont;
		
		//CString *str_name;
		//CString *str_date;

		CString *str_name;
		CString *str_date;

		int nItem_Index;
		int bListStyle;
		bool bSource;	//true: source list; false: destination list
		
		// list bitmap uint
		UINT IDB_BG;
		UINT IDB_ITEM_SELECT;
		UINT IDB_ITEM_FOCUS;
		UINT IDB_ITEM_NORMAL;
		UINT IDB_ITEM_CHECK;
	//	UINT IDB_CHECK;
		// end list bitmap index

	//************** end member define***********//

	//************** function define**************//

		void AddItemString(CString str_tem_name, CString str_tem_date,BOOL bend_flag);  // add index string
		void DisplayEnd();  // display  function_additemstring_use_end status
		void AddBitmap(UINT bt_background, UINT item_normal, UINT item_focus, UINT item_select); //set bitmap source 
		void AddCheck(UINT bt_check);
		void AllItemCount(int nCount, int bmain, bool bSource=true);
		
	//************* end function define***************//

protected:

	afx_msg void OnSelchange();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk( UINT nFlags, CPoint point );

	DECLARE_MESSAGE_MAP()
};




