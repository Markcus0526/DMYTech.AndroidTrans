// D:\ChuanShu_Workshop\Interaction\fromXYZ\20140827\TOXYZ_TORU_20140826\TOXYZ_TORU_20140826\toXYZ_toRu_20140826\MobileTools\MobileTools\MobileTools\Themes\TransStaticButton.cpp : implementation file
//

#include "stdafx.h"
#include "MobileTools.h"
#include "TransStatic.h"


// CTransStatic

IMPLEMENT_DYNAMIC(CTransStatic, CStatic)

CTransStatic::CTransStatic()
:m_Color(RGB(255,255,255)),
m_RealColor(RGB(255,255,255)),
m_SOffset(1),
m_BlinkColor(RGB(255,0,0)),
m_Blink(FALSE),
m_Shadow(FALSE),
m_ShadowColor(RGB(0,0,0))
{

}

CTransStatic::~CTransStatic()
{
}


BEGIN_MESSAGE_MAP(CTransStatic, CStatic)
	//ON_WM_CTLCOLOR_REFLECT()
	ON_WM_PAINT()
	//ON_WM_ERASEBKGND()
	//ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

void CTransStatic::SetWindowText(LPTSTR lpszString)
{
	CStatic::SetWindowText(lpszString);

	CRect Rect;
	GetClientRect(&Rect);
	ClientToScreen(&Rect);
	Rect.InflateRect(1,1,1,1);
	CWnd *Parent = GetParent();
	Parent->ScreenToClient(&Rect);
	Parent->InvalidateRect(&Rect);
	Parent->UpdateWindow();

}

HBRUSH CTransStatic::CtlColor(CDC* pDC, UINT nCtlColor)
{
	pDC->SetTextColor(m_Color);
	pDC->SetBkMode(TRANSPARENT);
	HBRUSH brush = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
	return brush;
}

BOOL CTransStatic::OnEraseBkgnd(CDC* pDC)
{
	//m_Bmp.DeleteObject();
	//m_Bmp = NULL;
	if (m_Bmp.GetSafeHandle() == NULL)
	{
		CRect rect;
		GetWindowRect(&rect);
		CWnd *pParent = GetParent();
		ASSERT(pParent);
		pParent->ScreenToClient(&rect);  //convert our corrdinates to our parents

		//copy what's on the parents at this point
		CDC *pDC = pParent->GetDC();
		CDC memDC;
		memDC.CreateCompatibleDC(pDC);
		m_Bmp.CreateCompatibleBitmap(pDC,rect.Width(),rect.Height());
		CBitmap *pOldBmp = memDC.SelectObject(&m_Bmp);
		memDC.BitBlt(0,0,rect.Width(),rect.Height(),pDC,rect.left,rect.top,SRCCOPY);
		memDC.SelectObject(pOldBmp);
		pParent->ReleaseDC(pDC);
	}
	else //copy what we copied off the parent the first time back onto the parent
	{
		CRect rect;
		GetClientRect(rect);
		CDC memDC;
		memDC.CreateCompatibleDC(pDC);
		CBitmap *pOldBmp = memDC.SelectObject(&m_Bmp);
		pDC->BitBlt(0,0,rect.Width(),rect.Height(),&memDC,0,0,SRCCOPY);
		memDC.SelectObject(pOldBmp);
	}

	return TRUE;
}

void CTransStatic::SetFont(int nPointSize, CString FaceName,COLORREF Color,BOOL Shadow,int SOffset,COLORREF ShadowColor)
{
	m_Font.DeleteObject();

	m_Font.CreateFont(nPointSize,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,ANSI_CHARSET,OUT_CHARACTER_PRECIS,CLIP_CHARACTER_PRECIS,PROOF_QUALITY,DEFAULT_PITCH,FaceName);
	m_RealColor = m_Color = Color;
	m_Shadow = Shadow;
	m_ShadowColor = ShadowColor;
	m_SOffset = SOffset;

	CStatic::SetFont(&m_Font);
}

void CTransStatic::OnPaint()
{
	DWORD style = DT_WORDBREAK;

	DWORD ControlStyle = GetStyle();
	if (ControlStyle & SS_CENTER)
	{
		style |= DT_CENTER;
	}
	else if (ControlStyle & SS_RIGHT)
	{
		style |= DT_RIGHT;
	}
	else
	{
		style |= DT_LEFT;
	}

	if (ControlStyle & DT_VCENTER)
	{
		style |= DT_VCENTER;
	}

	style |= DT_EXPANDTABS;

	CPaintDC dc(this); // device context for painting

	CRect Rect;
	GetClientRect(Rect);

	CString Text;
	GetWindowText(Text);

	CFont *oldFont = dc.SelectObject(&m_Font);

	CWnd *pParent = GetParent();
	if(dc.GetBkMode() == TRANSPARENT && pParent->GetDC() != NULL)
	{
		int xx = 0;
	}

	dc.SetBkMode(TRANSPARENT);

	if (m_Shadow)
	{
		Rect.OffsetRect(m_SOffset,m_SOffset);
		if (IsWindowEnabled())
		{
			dc.SetTextColor(m_ShadowColor);
		}
		else
		{
			dc.SetTextColor(RGB(255,255,255));
		}

		dc.DrawText(Text,Text.GetLength(),Rect,style|DT_NOPREFIX);
		Rect.OffsetRect(-m_SOffset,-m_SOffset);
	}

	if (IsWindowEnabled())
	{
		dc.SetTextColor(m_Color);
	}
	else
	{
		dc.SetTextColor(RGB(120,120,120));
	}
	dc.DrawText(Text,Text.GetLength(),Rect,style|DT_NOPREFIX);
	dc.SelectObject(oldFont);

	if (GetStyle() & WS_BORDER)
	{
		//Create Pen Here
		dc.Rectangle(&Rect);
	}
}


void CTransStatic::Blink(BOOL On,COLORREF Color,int Speed)
{
	m_BlinkColor = Color;
	m_Blink = On;

	KillTimer(100);

	if (m_Blink)
	{
		SetTimer(100,3000/Speed,NULL);
	}

}

void CTransStatic::OnTimer(UINT nIDEvent)
{
	static int Count = 0;
	if (nIDEvent == 100)
	{
		if (Count % 2)
		{
			m_Color = m_RealColor;
		}
		else
		{
			m_Color = m_BlinkColor;
		}
		Count++;
		Invalidate();
		UpdateWindow();
	}

	CStatic::OnTimer(nIDEvent);
}


void CTransStatic::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	CStatic::OnLButtonDown(nFlags, point);
}
