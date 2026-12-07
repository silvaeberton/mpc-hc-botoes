#include "stdafx.h"
#include "NavOverlayBtn.h"

BEGIN_MESSAGE_MAP(CNavOverlayBtn, CWnd)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_MOUSELEAVE()
END_MESSAGE_MAP()

CNavOverlayBtn::CNavOverlayBtn()
    : m_bIsNext(FALSE), m_bHover(FALSE), m_nCommandID(0), m_pOwner(nullptr) {}

CNavOverlayBtn::~CNavOverlayBtn() {}

BOOL CNavOverlayBtn::Create(CWnd* pOwner, BOOL bIsNext, UINT nCommandID)
{
    m_pOwner = pOwner;
    m_bIsNext = bIsNext;
    m_nCommandID = nCommandID;

    CString cls = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, ::LoadCursor(nullptr, IDC_HAND));

    // WS_EX_NOACTIVATE evita roubar o foco do player ao clicar
    BOOL bCreated = CreateEx(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        cls, _T(""), WS_POPUP,
        0, 0, 44, 88, // Largura 44px, Altura 88px (proporção estilo Windows Fotos)
        pOwner->GetSafeHwnd(), nullptr);

    if (bCreated) {
        // Recorta a janela com cantos arredondados (raio 16px)
        CRgn rgn;
        rgn.CreateRoundRectRgn(0, 0, 45, 89, 16, 16);
        SetWindowRgn(rgn, FALSE);

        // Transparência padrão (~75% opaco)
        SetLayeredWindowAttributes(0, 190, LWA_ALPHA);
    }
    return bCreated;
}

void CNavOverlayBtn::ShowOverlay(BOOL bShow)
{
    if (!GetSafeHwnd()) return;
    if (bShow && !IsWindowVisible()) {
        ShowWindow(SW_SHOWNOACTIVATE);
    } else if (!bShow && IsWindowVisible() && !m_bHover) {
        ShowWindow(SW_HIDE);
    }
}

BOOL CNavOverlayBtn::OnEraseBkgnd(CDC* /*pDC*/) { return TRUE; }

void CNavOverlayBtn::OnPaint()
{
    CPaintDC dc(this);
    CRect rc;
    GetClientRect(&rc);
    DrawButton(&dc, rc);
}

void CNavOverlayBtn::DrawButton(CDC* pDC, const CRect& rc)
{
    Gdiplus::Graphics g(pDC->GetSafeHdc());
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

    // Fundo cinza escuro (clareia levemente quando o mouse está em cima)
    Gdiplus::SolidBrush bgBrush(m_bHover ? Gdiplus::Color(255, 65, 65, 68)
                                         : Gdiplus::Color(255, 45, 45, 48));
    g.FillRectangle(&bgBrush, 0, 0, rc.Width(), rc.Height());

    // Desenho do triângulo central (seta)
    Gdiplus::SolidBrush arrowBrush(Gdiplus::Color(255, 220, 220, 220));
    float cx = rc.Width() / 2.0f;
    float cy = rc.Height() / 2.0f;

    Gdiplus::PointF pts[3];
    if (m_bIsNext) {
        pts[0] = Gdiplus::PointF(cx - 5.0f, cy - 10.0f);
        pts[1] = Gdiplus::PointF(cx + 7.0f, cy);
        pts[2] = Gdiplus::PointF(cx - 5.0f, cy + 10.0f);
    } else {
        pts[0] = Gdiplus::PointF(cx + 5.0f, cy - 10.0f);
        pts[1] = Gdiplus::PointF(cx - 7.0f, cy);
        pts[2] = Gdiplus::PointF(cx + 5.0f, cy + 10.0f);
    }
    g.FillPolygon(&arrowBrush, pts, 3);
}

void CNavOverlayBtn::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_pOwner && m_pOwner->GetSafeHwnd()) {
        m_pOwner->PostMessage(WM_COMMAND, m_nCommandID, 0);
    }
    CWnd::OnLButtonUp(nFlags, point);
}

void CNavOverlayBtn::OnMouseMove(UINT nFlags, CPoint point)
{
    if (!m_bHover) {
        m_bHover = TRUE;
        SetLayeredWindowAttributes(0, 235, LWA_ALPHA);
        Invalidate();

        TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, GetSafeHwnd(), 0 };
        TrackMouseEvent(&tme);
    }
    CWnd::OnMouseMove(nFlags, point);
}

void CNavOverlayBtn::OnMouseLeave()
{
    m_bHover = FALSE;
    SetLayeredWindowAttributes(0, 190, LWA_ALPHA);
    Invalidate();
    ShowWindow(SW_HIDE);
}