// ProgressBar.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "ProgressBar.h"


// CProgressBar

IMPLEMENT_DYNAMIC(CProgressBar, CWnd)

CProgressBar::CProgressBar()
{

}

CProgressBar::~CProgressBar()
{
}


BEGIN_MESSAGE_MAP(CProgressBar, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CProgressBar message handlers
BOOL CProgressBar::Create(CWnd* pParentWnd, RECT& rect, UINT nID, DWORD dwStyle)
{
	m_progressImg.LoadBitmapW(IDB_PROGRESS);
	return CWnd::Create(PROGRESSBAR_WINDOWCLASS, _T(""), dwStyle, rect, pParentWnd, nID);
}



void CProgressBar::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	CRect rt_back;
	GetClientRect(&rt_back);
	CDC memdc;
	memdc.CreateCompatibleDC(&dc);
	memdc.SelectObject(&m_progressImg);
	dc.BitBlt(0, 0, rt_back.Width(), rt_back.Height(), &memdc, 0, 0, SRCCOPY);
}
