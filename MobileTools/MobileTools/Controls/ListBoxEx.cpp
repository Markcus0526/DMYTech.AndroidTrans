// ListBoxEx.cpp : implementation file
//

#include "stdafx.h"
//#include "../RestorePhone.h"
#include "ListBoxEx.h"
#include <string.h>
//#include "../MobileToolsDlg.h"
#include <math.h>
#include "../MainPages/CopyPage.h"
#include "../MainPages/MobileToolsDlg.h"
//#include "../BackupPhone.h"
//#include "../PhoneTransferDlg.h"
// CListBoxEx

IMPLEMENT_DYNAMIC(CListBoxEx, CListBox)

CListBoxEx::CListBoxEx()
{
	nItem_Index = 0;

	m_Textfont.CreateFontW(
		16,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		NULL);                 // lpszFacename

	m_Datefont.CreateFontW(
		12,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		NULL);                 // lpszFacename

}

CListBoxEx::~CListBoxEx()
{
	delete str_date;
	delete str_name;

}


BEGIN_MESSAGE_MAP(CListBoxEx, CListBox)

	ON_CONTROL_REFLECT(LBN_SELCHANGE, OnSelchange)
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()

END_MESSAGE_MAP()



// CListBoxEx message handlers



void CListBoxEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{

	int nIndex = lpDrawItemStruct->itemID;
	CRect rectFull(lpDrawItemStruct->rcItem);
	CRect rc_name(rectFull);
	CRect rc_date(rectFull);
	rc_name.left = rectFull.left + 38;
	rc_name.top = rectFull.top + 9;


	rc_date.left = rectFull.left + 38;
	rc_date.top = rectFull.top + 31;
	
	ASSERT(lpDrawItemStruct->CtlType == ODT_LISTBOX);
	LPCTSTR lpszText = (LPCTSTR) lpDrawItemStruct->itemData;// get current item's text
	ASSERT(lpszText != NULL);
	CDC dc;

	dc.Attach(lpDrawItemStruct->hDC);    //    get dc current item

	// Save these value to restore them when done drawing.
	COLORREF crOldTextColor = dc.GetTextColor();   // get current text color
	COLORREF crOldBkColor = dc.GetBkColor();    // get current background

	// If this item is selected, set the background color 
	// and the text color to appropriate values. Also, erase
	// rect by filling it with the background color.

	/*
	if ((lpDrawItemStruct->itemAction & ODA_DRAWENTIRE))
	{
		dc.FillSolidRect(&lpDrawItemStruct->rcItem,RGB(255,0,0));
	}

	if ( (lpDrawItemStruct->itemAction & ODA_DRAWENTIRE) ||
		((!(lpDrawItemStruct->itemState & ODS_SELECTED) && (lpDrawItemStruct->itemAction & ODA_SELECT)))
		)
	{
		dc.FillSolidRect(&lpDrawItemStruct->rcItem,RGB(255,0,0));

	}
	*/


	if ((lpDrawItemStruct->itemAction | ODA_SELECT) &&
		(lpDrawItemStruct->itemState & ODS_SELECTED))
	{
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));   // the text color to appropriate values
		dc.SetBkColor(::GetSysColor(COLOR_HIGHLIGHT)); // set the background color

		//dc.SetBkColor(RGB(133,143,160)); // set the background color

//		dc.FillSolidRect(&lpDrawItemStruct->rcItem,   // rec by filling itwith the background color
//			RGB(133,153,160));
		if (bListStyle == 0)
		{
			dc.FillSolidRect(&lpDrawItemStruct->rcItem,   // rec by filling itwith the background color
				RGB(35,48,55));
		}
		else
		{
			dc.FillSolidRect(&lpDrawItemStruct->rcItem,   // rec by filling itwith the background color
				RGB(17,60,80));

		}
		/********  Draw check bitmap*********/
		if (bListStyle == 0)
		{
			CDC memdc;
			memdc.CreateCompatibleDC(&dc);
			memdc.SelectObject(&m_btcheck);
			dc.BitBlt(rectFull.left+13, rectFull.top+5, 20, 20, &memdc, 0, 0, SRCCOPY);
		}
		/********  end Draw check bitmap*********/
		//dc.FillSolidRect(&lpDrawItemStruct->rcItem,   // rec by filling itwith the background color
		//::GetSysColor(COLOR_HIGHLIGHT));
	}
	else
	{
		double dmodValue;
		dmodValue = fmod((double)nIndex,2);

		if (dmodValue ==1)
		{
			if (bListStyle == 0)
			{
				dc.FillSolidRect(&lpDrawItemStruct->rcItem, RGB(101,128,138));
			}
			else
			{
				dc.FillSolidRect(&lpDrawItemStruct->rcItem, RGB(133,153,160));
			}
		}
		else
		{
			if (bListStyle == 0)
			{
				dc.FillSolidRect(&lpDrawItemStruct->rcItem, RGB(133,153,160));
			}
			else
			{
				dc.FillSolidRect(&lpDrawItemStruct->rcItem, RGB(101,128,138));
			}
		}
		
	}
	//dc.FillSolidRect(&lpDrawItemStruct->rcItem, crOldBkColor);

	// If this item has the focus, draw a red frame around the
	// item's rect.
	if ((lpDrawItemStruct->itemAction | ODA_FOCUS) &&  // draw border
		(lpDrawItemStruct->itemState & ODS_FOCUS))
	{

		CBrush br(RGB(55, 48, 79));
		dc.FrameRect(&lpDrawItemStruct->rcItem, &br);// draw a border
	}
	// Draw the text.
	
	dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
	if (bListStyle == 0)
	{
		dc.SelectObject(&m_Textfont);
		dc.DrawText(
			str_name[nIndex],
			&rc_name,
			DT_LEFT);  //  draw text to current item rect: draw text name 

		dc.SelectObject(&m_Datefont);
		dc.DrawText(
			str_date[nIndex],
			&rc_date,
			DT_LEFT);  //  draw text to current item rect: draw text date
	}
	else
	{
		dc.SelectObject(&m_Textfont);
		dc.DrawText(
			str_name[nIndex],
			&rectFull,
			DT_CENTER|DT_VCENTER|DT_SINGLELINE);  //  draw text to current item rect: draw text name 
	}
	// Reset the background color and the text color back to their
	// original values.
	dc.SetTextColor(crOldTextColor);
	dc.SetBkColor(crOldBkColor);
	//dc.SetBkColor(RGB(133,154,160));
	dc.Detach();
}


void CListBoxEx::MeasureItem(LPMEASUREITEMSTRUCT lpMIS) 
{
	lpMIS->itemWidth   = 183;
	lpMIS->itemHeight  = 48;
}

void CListBoxEx::OnSelchange() 
{
	/*
	static int oldSel = m_curSel;

	if( oldSel != m_curSel )
	{	// refresh two rectangle,one is old item and another is new.
		CRect rect;					
		GetItemRect(oldSel,rect);
		InvalidateRect(rect,TRUE);

		GetItemRect(m_curSel,rect);
		InvalidateRect(rect,TRUE);
		oldSel = m_curSel;
	}
	*/
}

void CListBoxEx::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if (bListStyle == 1)
	{
		CCopyPage* pParent = (CCopyPage*)this->GetParent();
		ShowWindow(SW_HIDE);
		pParent->EraseSourceListBack();
		pParent->m_bSourceFlag = FALSE;
		
		int nIndex;
		nIndex = pParent->m_SourceList.GetCurSel();
		CMobileToolsDlg *mobileDlg = new CMobileToolsDlg();
		pParent->SetDlgItemTextW(IDC_COPYPAGE_SOURCECOMBO,mobileDlg->arr_phoneNames[nIndex]);
		pParent->SetPhoneImg(mobileDlg->arr_phoneResources[nIndex]);
	}
	else if(bListStyle == 2)
	{
		CCopyPage* pParent = (CCopyPage*)this->GetParent();
		ShowWindow(SW_HIDE);
		pParent->EraseDestListBack();
		pParent->m_bDestFlag = FALSE;

		int nIndex;
		nIndex = pParent->m_DestList.GetCurSel();
		CMobileToolsDlg *mobileDlg = new CMobileToolsDlg();
		pParent->SetDlgItemTextW(IDC_COPYPAGE_DESTCOMBO,mobileDlg->arr_phoneNames[nIndex]);
		pParent->SetDestPhoneImg(mobileDlg->arr_phoneResources[nIndex]);
	}
	else if(bListStyle == 3)
	{
		CBackupPage* pParent = (CBackupPage*)this->GetParent();
		ShowWindow(SW_HIDE);
		pParent->EraseListBack();
		pParent->m_bListFlag = FALSE;
		int nIndex;
		nIndex = pParent->m_List.GetCurSel();
		CMobileToolsDlg *mobileDlg = new CMobileToolsDlg();
		pParent->SetDlgItemTextW(IDC_COPYPAGE_SOURCECOMBO,mobileDlg->arr_phoneNames[nIndex]);
		pParent->SetPhoneImg(mobileDlg->arr_phoneResources[nIndex]);
	}
	CListBox::OnLButtonUp(nFlags, point);
}

void CListBoxEx::OnLButtonDblClk( UINT nFlags, CPoint point )
{	
	CListBox::OnLButtonDblClk(nFlags, point);
}



int CListBoxEx::CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct) 
{
	ASSERT(lpCompareItemStruct->CtlType == ODT_LISTBOX);
	LPCTSTR lpszText1 = (LPCTSTR) lpCompareItemStruct->itemData1;
	ASSERT(lpszText1 != NULL);
	LPCTSTR lpszText2 = (LPCTSTR) lpCompareItemStruct->itemData2;
	ASSERT(lpszText2 != NULL);

	return strcmp((const char *)lpszText2, (const char *)lpszText1);
}

void CListBoxEx::AddCheck(UINT bt_check)
{
	IDB_ITEM_CHECK = bt_check;
	m_btcheck.LoadBitmapW(IDB_ITEM_CHECK);
}


void CListBoxEx::AddItemString(CString str_tem_name, CString str_tem_date,BOOL bend_flag)
{
	AddString(str_tem_name);

	str_name[nItem_Index] = str_tem_name;
	str_date[nItem_Index] = str_tem_date;
	nItem_Index++;
}

void CListBoxEx::AllItemCount(int nCount,int mListStyle, bool bFlag)
{
	str_name = new CString[nCount];
	str_date = new CString[nCount];
	bListStyle = mListStyle;
	bSource = bFlag;
}
