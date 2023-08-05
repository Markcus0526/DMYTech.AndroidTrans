// PageBase.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "PageBase.h"


// CPageBase

IMPLEMENT_DYNAMIC(CPageBase, CWnd)

CPageBase::CPageBase(CMobileToolsDlg *i_pParent, LPCTSTR i_szPageClassName)
{
	m_pParent = i_pParent;
	m_szWindowClassName = i_szPageClassName;

	registerWindowClass(i_szPageClassName);

	//m_fntListCtrl.CreatePointFont(LISTCTRL_FONT_SIZE, LISTCTRL_FONT_NAME);
	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));
	lf.lfHeight = 14;
	wcscpy(lf.lfFaceName, _T("Verdana"));
	m_fntListCtrl.CreateFontIndirect(&lf);

	m_fntText.CreateFontW(
		18,                        // nHeight
		0,                         // nWidth
		0,                         // nEscapement
		0,                         // nOrientation
		FW_BOLD,	  //FW_NORMAL,                 // nWeight
		FALSE,                     // bItalic
		FALSE,                     // bUnderline
		0,                         // cStrikeOut
		ANSI_CHARSET,              // nCharSet
		OUT_DEFAULT_PRECIS,        // nOutPrecision
		CLIP_DEFAULT_PRECIS,       // nClipPrecision
		DEFAULT_QUALITY,           // nQuality
		DEFAULT_PITCH | FF_SWISS,  // nPitchAndFamily
		_T("Arial"));                 // lpszFacename
}

CPageBase::~CPageBase()
{
}


BEGIN_MESSAGE_MAP(CPageBase, CWnd)
END_MESSAGE_MAP()



// CPageBase message handlers

BOOL CPageBase::registerWindowClass(LPCTSTR i_szClassName)
{
	WNDCLASS wndcls;
	HINSTANCE hInst = AfxGetInstanceHandle();

	if (!(::GetClassInfo(hInst, i_szClassName, &wndcls)))
	{
		// otherwise we need to register a new class
		wndcls.style            = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
		wndcls.lpfnWndProc      = ::DefWindowProc;
		wndcls.cbClsExtra       = wndcls.cbWndExtra = 0;
		wndcls.hInstance        = hInst;
		wndcls.hIcon            = NULL;
		wndcls.hCursor          = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
		wndcls.hbrBackground    = (HBRUSH) (COLOR_3DFACE + 1);
		wndcls.lpszMenuName     = NULL;
		wndcls.lpszClassName    = i_szClassName;

		if (!AfxRegisterClass(&wndcls))
		{
			AfxThrowResourceException();
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CPageBase::create(CWnd *i_pParent, RECT &i_rect, UINT i_nID, DWORD i_dwStyle)
{
	return CWnd::Create(m_szWindowClassName, _T(""), i_dwStyle, i_rect, i_pParent, i_nID);
}

void CPageBase::prepareBackBitmap(CDC *i_pParentDC)
{
	if ( i_pParentDC == NULL ) {
		return;
	}

	CRect rtBack;
	GetWindowRect(&rtBack);

	CDC memdc;
	memdc.CreateCompatibleDC(i_pParentDC);

	if ( m_bmpBack.GetSafeHandle() == NULL ) {
		
		m_bmpBack.CreateCompatibleBitmap(i_pParentDC, rtBack.Width(), rtBack.Height());
		memdc.SelectObject(&m_bmpBack);
		memdc.BitBlt(0, 0, rtBack.Width(), rtBack.Height(), i_pParentDC, 0, 0, SRCCOPY);
	} else {
		memdc.SelectObject(&m_bmpBack);
		i_pParentDC->BitBlt(0, 0, rtBack.Width(), rtBack.Height(), &memdc, 0, 0, SRCCOPY);
	}
}

void CPageBase::drawBackBitmap(CRect &i_rtDrawingArea)
{
	if ( m_bmpBack.GetSafeHandle() != NULL ) {
		CClientDC dc(this);
		CDC memdc;
		memdc.CreateCompatibleDC(&dc);
		memdc.SelectObject(&m_bmpBack);
		dc.BitBlt(i_rtDrawingArea.left, i_rtDrawingArea.top, 
			i_rtDrawingArea.Width(), i_rtDrawingArea.Height(), &memdc, 
			i_rtDrawingArea.left, i_rtDrawingArea.top, SRCCOPY);
	}
}

void CPageBase::drawText(LPCTSTR i_szText, CRect &i_rtDrawingArea, COLORREF i_clrText, COLORREF i_clrShadow)
{
	int nXoffset= 3;
	int nYoffset= 4;

	CClientDC dc(this);

	dc.SetBkMode(TRANSPARENT);

	dc.SelectObject(&m_fntText);

	// draw shadow
	if ( i_clrShadow != 0xffffffff ) {
		CRect rtShadow = i_rtDrawingArea;
		rtShadow.OffsetRect(nXoffset, nYoffset);

		dc.SetTextColor( i_clrShadow );
		dc.DrawText(i_szText, rtShadow, DT_CENTER|DT_NOPREFIX);
	}

	// draw text
	dc.SetTextColor( i_clrText );
	dc.DrawText(i_szText, i_rtDrawingArea, DT_CENTER);
}
