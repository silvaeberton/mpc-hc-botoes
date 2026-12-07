#pragma once
#include <afxwin.h>
#include <gdiplus.h>

class CNavOverlayBtn : public CWnd
{
public:
    CNavOverlayBtn();
    virtual ~CNavOverlayBtn();

    BOOL Create(CWnd* pOwner, BOOL bIsNext, UINT nCommandID);
    void ShowOverlay(BOOL bShow);

protected:
    BOOL m_bIsNext;
    BOOL m_bHover;
    UINT m_nCommandID;
    CWnd* m_pOwner;

    void DrawButton(CDC* pDC, const CRect& rc);

    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnMouseLeave();

    DECLARE_MESSAGE_MAP()
};