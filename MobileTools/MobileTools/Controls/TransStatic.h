#pragma once


// CTransStatic

class CTransStatic : public CStatic
{
	DECLARE_DYNAMIC(CTransStatic)

public:
	CTransStatic();
	virtual ~CTransStatic();

	// Attributes
public:

	// Operations
public:
	void SetFont(int nPointSize, CString FaceName,COLORREF Color,BOOL
		Shadow=TRUE,int SOffset = 2,COLORREF ShadowColor = RGB(0,0,0));
	void SetWindowText(LPTSTR lpszString);
	void Blink(BOOL On,COLORREF Color = 0,int Speed = 1);

protected:
	CFont    m_Font;
	COLORREF m_Color;
	COLORREF m_RealColor;
	COLORREF m_BlinkColor;
	BOOL     m_Blink;
	BOOL     m_Shadow;
	int      m_SOffset;
	COLORREF m_ShadowColor;

	DECLARE_MESSAGE_MAP()
	//afx_msg LRESULT OnSetText(WPARAM wParam,LPARAM lParam);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	
public:
	void SetText(CString pText, COLORREF color);

private:
	CBitmap m_Bmp;
	COLORREF m_textColor;
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


