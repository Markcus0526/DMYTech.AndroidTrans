#pragma once

// CProgressBar

#define PROGRESSBAR_WINDOWCLASS				_T("CustomProgressBar")

class CProgressBar : public CWnd
{
	DECLARE_DYNAMIC(CProgressBar)

public:
	CProgressBar();
	virtual ~CProgressBar();
	BOOL Create(CWnd* pParentWnd, RECT& rect, UINT nID, DWORD dwStyle);
	CBitmap m_progressImg;

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnPaint();
};