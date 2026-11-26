/*
 * The graphics settings over the game (F1 or holding SELECT): the launcher's own look -- the dark panel, the red,
 * the gold -- drawn over the picture blurred, so no setting is changed without seeing what it does. Four groups,
 * each row a value, a badge that says whether it applies at once or at the next start, and a line under it that
 * says what it does. What the picture can take at once is applied (the field of view is read every frame, and the
 * runtime's own switches are read when they change); the rest is saved for the next start, as in the launcher.
 */
#include <windows.h>
#include <windowsx.h>
#pragma comment(lib, "msimg32.lib")   /* AlphaBlend */
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "ps3emu/ps3_settings.h"
#include "rsx_d3d12_backend.h"

namespace {

const COLORREF C_BG = RGB(13, 15, 18);
const COLORREF C_PANEL = RGB(15, 21, 25);
const COLORREF C_RED = RGB(0x9E, 0x1B, 0x1E);
const COLORREF C_RED_DARK = RGB(0x6E, 0x12, 0x16);
const COLORREF C_GOLD = RGB(0xD9, 0x9A, 0x2B);
const COLORREF C_GOLD_HI = RGB(0xF2, 0xC1, 0x5A);
const COLORREF C_TEXT = RGB(0xE6, 0xE9, 0xEA);
const COLORREF C_DIM = RGB(0x8C, 0x8F, 0x92);
const COLORREF C_LINE = RGB(0x2E, 0x38, 0x42);

struct Row {
    const char* section;
    const char* key;
    const wchar_t* label;
    const char* const* values;
    int n;
    int restart;              /* the badge: AL REINICIAR, or EN VIVO */
    const wchar_t* desc;
};

const char* const V_RSCALE[] = { "1", "1.5", "2", "3", "native" };
const char* const V_SHADOW[] = { "1", "2", "4" };
const char* const V_ONOFF[] = { "off", "on" };
const char* const V_SCALE[] = { "bilinear", "sharp", "fsr1", "fsr3" };
const char* const V_SHARP[] = { "off", "low", "medium", "high", "max" };
const char* const V_ANISO[] = { "game", "2", "4", "8", "16" };
const char* const V_CAP[] = { "off", "20", "30", "120", "144", "unlocked" };
const char* const V_FPS[] = { "off", "title", "overlay" };
const char* const V_GRADE[] = { "off", "low", "medium", "high", "max" };
const char* const V_AO[] = { "off", "on", "high" };
const char* const V_SHF[] = { "game", "smooth" };
const char* const V_FOV[] = { "0.9", "1", "1.1", "1.2", "1.3" };

struct Cat {
    const wchar_t* name;
    int first, n;
};

const Row k_rows[] = {
    /* PANTALLA */
    { "graphics", "render_scale", L"Resoluci\u00F3n interna", V_RSCALE, 5, 1,
      L"La resoluci\u00F3n a la que se dibuja: m\u00E1s alta es m\u00E1s n\u00EDtida y m\u00E1s lenta." },
    { "graphics", "shadow_resolution", L"Sombras din\u00E1micas", V_SHADOW, 3, 1,
      L"El doble o el cu\u00E1druple de la resoluci\u00F3n con que la sombra del juego se dibuja." },
    { "display", "hdr", L"HDR", V_ONOFF, 2, 1,
      L"HDR10 a la pantalla: el color de la escena por encima del blanco." },
    /* ESCALADO */
    { "graphics", "scaling", L"Escalado", V_SCALE, 4, 1,
      L"C\u00F3mo se lleva la imagen a la ventana: bilineal, sharp, AMD FSR 1 o FSR 3.1." },
    { "graphics", "sharpening", L"Nitidez FSR", V_SHARP, 5, 1,
      L"El paso de nitidez del escalado. En exceso puede verse granular." },
    { "graphics", "anisotropy", L"Filtro anisotr\u00F3pico", V_ANISO, 5, 1,
      L"El filtrado de las texturas en el suelo y en las paredes vistas de lejos." },
    /* FOTOGRAMAS */
    { "display", "frame_cap", L"L\u00EDmite de FPS", V_CAP, 6, 0,
      L"El ritmo al que el juego entrega im\u00E1genes. En vivo se nota al momento." },
    { "display", "vsync", L"VSync", V_ONOFF, 2, 0,
      L"V\u00EDnculo con el refresco del monitor: quita el desgarro, a\u00F1ade algo de latencia." },
    { "display", "show_fps", L"Contador de FPS", V_FPS, 3, 0,
      L"El medidor de fotogramas, en la barra del t\u00EDtulo o sobre la imagen." },
    /* IMAGEN */
    { "graphics", "contrast", L"Contraste", V_GRADE, 5, 1,
      L"Una curva en S sobre la imagen final: m\u00E1s profundidad en las luces y las sombras." },
    { "graphics", "vibrance", L"Intensidad del color", V_GRADE, 5, 1,
      L"Sube los colores apagados sin tocar los que ya est\u00E1n saturados." },
    { "graphics", "deband", L"Debanding", V_ONOFF, 2, 1,
      L"Quita las bandas del degradado del cielo y de la niebla." },
    { "graphics", "cas", L"CAS (nitidez)", V_GRADE, 5, 1,
      L"El contraste adaptativo de AMD sobre la imagen final." },
    { "graphics", "ambient_occlusion", L"Oclusi\u00F3n ambiental", V_AO, 3, 1,
      L"Una sombra suave donde dos superficies se juntan." },
    { "graphics", "shadow_filter", L"Filtro de sombras", V_SHF, 2, 1,
      L"El borde de las sombras din\u00E1micas: el del juego o suavizado 3x3." },
    { "graphics", "fov", L"Campo de visi\u00F3n", V_FOV, 5, 0,
      L"El campo de visi\u00F3n. En vivo se ve al mover la c\u00E1mara." },
};
const Cat k_cats[] = { { L"Pantalla", 0, 3 }, { L"Escalado", 3, 3 }, { L"Fotogramas", 6, 3 }, { L"Imagen", 9, 7 } };
enum { NCAT = 4, NROW = (int)(sizeof k_rows / sizeof k_rows[0]) };

/* Layout in 96-dpi units; drawn scaled by k. */
const int PANEL_W = 960, PANEL_H = 600;
const int HEAD_H = 96, SIDE_W = 236, CONTENT_X = 280, ROW_H = 56, ROW_GAP = 6;

HWND s_win;
int s_cat, s_row;
int s_dpi_k1000 = 1000;
RECT s_cat_rc[NCAT], s_row_rc[NROW];
HDC s_mem;
HBITMAP s_mem_bmp, s_blur_bmp;
int s_w, s_h;
int s_open;

/* The work area of the monitor the game is on, in physical pixels. */
RECT monitor_work(void)
{
    HWND game = GetForegroundWindow();
    HMONITOR mon = MonitorFromWindow(game ? game : GetDesktopWindow(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi;
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(mon, &mi)) return mi.rcWork;
    RECT r = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    return r;
}

int K(int v) { return v * s_dpi_k1000 / 1000; }
float KF(float v) { return v * s_dpi_k1000 / 1000.0f; }

int row_value(const Row& r)
{
    const char* cur = ps3_settings_str(r.section, r.key, NULL, r.values[0]);
    for (int i = 0; i < r.n; i++)
        if (cur && ps3_settings_ieq(cur, r.values[i])) return i;
    return 0;
}

void apply_value(int row, int v)
{
    const Row& r = k_rows[row];
    if (v < 0) v = 0;
    if (v >= r.n) v = r.n - 1;
    ps3_settings_set(r.section, r.key, r.values[v]);
    ps3_settings_save(NULL);
}

/* The picture behind the panel, kept and blurred once when it opens. */
void grab_backdrop(void)
{
    if (s_blur_bmp) { DeleteObject(s_blur_bmp); s_blur_bmp = NULL; }
    RECT r;
    GetWindowRect(s_win, &r);
    HDC screen = GetDC(NULL);
    if (!screen) return;
    HDC dc = CreateCompatibleDC(screen);
    s_blur_bmp = CreateCompatibleBitmap(screen, s_w, s_h);
    HGDIOBJ old = SelectObject(dc, s_blur_bmp);
    BitBlt(dc, 0, 0, s_w, s_h, screen, r.left, r.top, SRCCOPY);
    SelectObject(dc, old);
    DeleteDC(dc);
    ReleaseDC(NULL, screen);
    /* A box blur, three passes of a running sum: wide enough that the panel does not show what it hides. */
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = s_w;
    bi.bmiHeader.biHeight = -s_h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    unsigned char* px = (unsigned char*)malloc((size_t)s_w * s_h * 4);
    if (!px) return;
    HDC dc2 = CreateCompatibleDC(NULL);
    HGDIOBJ old2 = SelectObject(dc2, s_blur_bmp);
    GetDIBits(dc2, s_blur_bmp, 0, (UINT)s_h, px, &bi, DIB_RGB_COLORS);
    const int radius = 6;
    unsigned char* tmp = (unsigned char*)malloc((size_t)s_w * s_h * 4);
    if (tmp) {
        for (int pass = 0; pass < 2; pass++) {
            /* rows */
            for (int y = 0; y < s_h; y++) {
                unsigned char* in = px + (size_t)y * s_w * 4;
                unsigned char* out = tmp + (size_t)y * s_w * 4;
                int sr = 0, sg = 0, sb = 0;
                for (int x = -radius; x <= radius && x < s_w; x++) {
                    if (x < 0) continue;
                    sr += in[x * 4]; sg += in[x * 4 + 1]; sb += in[x * 4 + 2];
                }
                const int span = radius * 2 + 1;
                for (int x = 0; x < s_w; x++) {
                    out[x * 4] = (unsigned char)(sr / span);
                    out[x * 4 + 1] = (unsigned char)(sg / span);
                    out[x * 4 + 2] = (unsigned char)(sb / span);
                    out[x * 4 + 3] = 255;
                    const int add = x + radius + 1, sub = x - radius;
                    if (add < s_w) { sr += in[add * 4]; sg += in[add * 4 + 1]; sb += in[add * 4 + 2]; }
                    if (sub >= 0) { sr -= in[sub * 4]; sg -= in[sub * 4 + 1]; sb -= in[sub * 4 + 2]; }
                }
            }
            /* columns */
            for (int x = 0; x < s_w; x++) {
                int sr = 0, sg = 0, sb = 0;
                for (int y = 0; y <= radius && y < s_h; y++) {
                    const unsigned char* p = tmp + ((size_t)y * s_w + x) * 4;
                    sr += p[0]; sg += p[1]; sb += p[2];
                }
                const int span = radius * 2 + 1;
                for (int y = 0; y < s_h; y++) {
                    unsigned char* o = px + ((size_t)y * s_w + x) * 4;
                    o[0] = (unsigned char)(sr / span);
                    o[1] = (unsigned char)(sg / span);
                    o[2] = (unsigned char)(sb / span);
                    o[3] = 255;
                    const int add = y + radius + 1, sub = y - radius;
                    if (add < s_h) { const unsigned char* p = tmp + ((size_t)add * s_w + x) * 4; sr += p[0]; sg += p[1]; sb += p[2]; }
                    if (sub >= 0) { const unsigned char* p = tmp + ((size_t)sub * s_w + x) * 4; sr -= p[0]; sg -= p[1]; sb -= p[2]; }
                }
            }
        }
        free(tmp);
    }
    SetDIBits(dc2, s_blur_bmp, 0, (UINT)s_h, px, &bi, DIB_RGB_COLORS);
    free(px);
    SelectObject(dc2, old2);
    DeleteDC(dc2);
}

/* GDI pieces. */
void fill_rect(HDC dc, RECT r, COLORREF c, int alpha)
{
    HBRUSH b = CreateSolidBrush(c);
    if (alpha >= 255) {
        FillRect(dc, &r, b);
    } else {
        /* A memory DC the size of r, filled and blended over: GDI's own fills take no alpha. */
        HDC m = CreateCompatibleDC(dc);
        HBITMAP bm = CreateCompatibleBitmap(dc, r.right - r.left, r.bottom - r.top);
        HGDIOBJ old = SelectObject(m, bm);
        RECT mr = { 0, 0, r.right - r.left, r.bottom - r.top };
        FillRect(m, &mr, b);
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)alpha, 0 };
        AlphaBlend(dc, r.left, r.top, r.right - r.left, r.bottom - r.top, m, 0, 0, r.right - r.left,
                   r.bottom - r.top, bf);
        SelectObject(m, old);
        DeleteObject(bm);
        DeleteDC(m);
    }
    DeleteObject(b);
}

void round_rect(HDC dc, RECT r, COLORREF fill, COLORREF border, int radius)
{
    HBRUSH b = CreateSolidBrush(fill);
    HPEN p = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

void label(HDC dc, const wchar_t* s, RECT r, COLORREF c, int size, int bold, UINT align)
{
    HFONT f = CreateFontW(-K(size), 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                          L"Segoe UI");
    HGDIOBJ old = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, align | DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, old);
    DeleteObject(f);
}

void title(HDC dc, const wchar_t* s, RECT r, COLORREF c, int size)
{
    HFONT f = CreateFontW(-K(size), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                          CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Georgia");
    HGDIOBJ old = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, old);
    DeleteObject(f);
}

void paint(HDC dc)
{
    const int W = s_w, H = s_h;
    /* The picture, blurred and dimmed. */
    if (s_blur_bmp) {
        HDC m = CreateCompatibleDC(dc);
        HGDIOBJ old = SelectObject(m, s_blur_bmp);
        BitBlt(dc, 0, 0, W, H, m, 0, 0, SRCCOPY);
        SelectObject(m, old);
        DeleteDC(m);
    } else {
        fill_rect(dc, (RECT){ 0, 0, W, H }, C_BG, 255);
    }
    fill_rect(dc, (RECT){ 0, 0, W, H }, C_BG, 150);

    /* The panel: a dark sheet with a gold edge, its header a red band. */
    RECT panel = { 0, 0, W, H };
    round_rect(dc, panel, RGB(10, 12, 15), C_GOLD, K(10));
    RECT head = { K(2), K(2), W - K(2), K(HEAD_H) };
    HBRUSH red = CreateSolidBrush(C_RED_DARK);
    HGDIOBJ ob = SelectObject(dc, red);
    HRGN hr = CreateRoundRectRgn(head.left, head.top, head.right, head.bottom, K(10), K(10));
    SelectClipRgn(dc, hr);
    FillRect(dc, &head, red);
    SelectClipRgn(dc, NULL);
    DeleteObject(hr);
    SelectObject(dc, ob);
    DeleteObject(red);
    fill_rect(dc, (RECT){ K(2), K(HEAD_H) - 2, W - K(2), K(HEAD_H) }, C_GOLD, 255);

    title(dc, L"AJUSTES", (RECT){ K(30), K(10), K(400), K(HEAD_H) - 8 }, C_GOLD, 40);
    /* The status: a red pill and the note. */
    RECT pill = { W - K(250), K(26), W - K(34), K(56) };
    round_rect(dc, pill, C_RED, C_RED, K(15));
    label(dc, L"\u25CF  JUEGO EN MARCHA", (RECT){ pill.left + K(10), pill.top, pill.right - K(6), pill.bottom }, C_TEXT, 13, 1,
          DT_CENTER);
    label(dc, L"Se guarda al instante", (RECT){ W - K(250), K(58), W - K(34), K(82) }, C_DIM, 13, 0, DT_RIGHT);

    /* The groups at the left. */
    for (int i = 0; i < NCAT; i++) {
        RECT r = { K(20), K(HEAD_H + 26 + i * 62), K(SIDE_W) - K(14), K(HEAD_H + 26 + i * 62 + 50) };
        s_cat_rc[i] = r;
        if (i == s_cat) {
            round_rect(dc, r, C_RED, C_RED, K(8));
            RECT bar = { r.left, r.top + K(8), r.left + K(4), r.bottom - K(8) };
            fill_rect(dc, bar, C_GOLD_HI, 255);
        }
        label(dc, k_cats[i].name, (RECT){ r.left + K(24), r.top, r.right - K(12), r.bottom },
              i == s_cat ? C_TEXT : C_DIM, 18, i == s_cat, DT_LEFT);
    }

    /* The group's title and rows at the right. */
    const Cat& cat = k_cats[s_cat];
    RECT ct = { K(CONTENT_X), K(HEAD_H + 24), W - K(30), K(HEAD_H + 62) };
    title(dc, cat.name, ct, C_GOLD, 24);
    fill_rect(dc, (RECT){ K(CONTENT_X), K(HEAD_H + 68), W - K(30), K(HEAD_H + 69) }, C_LINE, 255);

    int y = K(HEAD_H + 84);
    const int row_w = W - K(30) - K(CONTENT_X);
    for (int i = cat.first; i < cat.first + cat.n; i++) {
        RECT r = { K(CONTENT_X), y, K(CONTENT_X) + row_w, y + K(ROW_H) };
        s_row_rc[i] = r;
        if (i == s_row) {
            round_rect(dc, r, C_RED, C_RED, K(8));
            RECT bar = { r.left, r.top + K(10), r.left + K(4), r.bottom - K(10) };
            fill_rect(dc, bar, C_GOLD_HI, 255);
        } else {
            fill_rect(dc, r, C_PANEL, 110);
        }
        label(dc, k_rows[i].label, (RECT){ r.left + K(26), r.top, r.left + K(300), r.bottom },
              i == s_row ? C_TEXT : C_TEXT, 18, i == s_row, DT_LEFT);
        /* The value, arrows either side. */
        wchar_t val[64];
        MultiByteToWideChar(CP_UTF8, 0, k_rows[i].values[row_value(k_rows[i])], -1, val, 64);
        label(dc, L"\u2039", (RECT){ r.left + K(300), r.top, r.left + K(330), r.bottom }, C_GOLD, 22, 1, DT_CENTER);
        label(dc, val, (RECT){ r.left + K(330), r.top, r.left + K(520), r.bottom }, C_TEXT, 18, 0, DT_CENTER);
        label(dc, L"\u203A", (RECT){ r.left + K(520), r.top, r.left + K(550), r.bottom }, C_GOLD, 22, 1, DT_CENTER);
        /* The badge. */
        const wchar_t* badge = k_rows[i].restart ? L"AL REINICIAR" : L"EN VIVO";
        RECT br = { r.right - K(160), r.top + K(14), r.right - K(20), r.bottom - K(14) };
        round_rect(dc, br, C_PANEL, k_rows[i].restart ? C_GOLD : C_RED, K(14));
        label(dc, badge, br, k_rows[i].restart ? C_GOLD_HI : C_TEXT, 11, 1, DT_CENTER);
        y += K(ROW_H + ROW_GAP);
    }

    /* What the selected row does, with the gold bar the launcher puts before a line. */
    RECT dbar = { K(CONTENT_X), H - K(96), K(CONTENT_X) + K(3), H - K(66) };
    fill_rect(dc, dbar, C_GOLD, 255);
    label(dc, k_rows[s_row].desc, (RECT){ K(CONTENT_X) + K(16), H - K(100), W - K(40), H - K(50) }, C_GOLD_HI, 15, 0,
          DT_LEFT);

    /* The keys. */
    fill_rect(dc, (RECT){ K(20), H - K(44), W - K(20), H - K(43) }, C_LINE, 255);
    label(dc, L"\u2191\u2193  mover      \u2190\u2192  ajustar      Tab  grupo      F1 / SELECT  abrir y cerrar      Esc  cerrar",
          (RECT){ K(20), H - K(42), W - K(20), H - K(10) }, C_DIM, 13, 0, DT_CENTER);
}

void show_panel(int on)
{
    s_open = on;
    if (!s_win) return;
    if (on) {
        RECT work = monitor_work();
        /* Near the top left of the work area: whatever the scaling reports, it is inside the screen. */
        int px = work.left + K(80), py = work.top + K(60);
        if (px + s_w > work.right) px = work.right - s_w - K(20);
        if (py + s_h > work.bottom) py = work.bottom - s_h - K(20);
        if (px < work.left + K(20)) px = work.left + K(20);
        if (py < work.top + K(20)) py = work.top + K(20);
        SetWindowPos(s_win, HWND_TOPMOST, px, py, s_w, s_h, SWP_SHOWWINDOW);
        s_row = k_cats[s_cat].first;
        grab_backdrop();
        InvalidateRect(s_win, NULL, FALSE);
        SetForegroundWindow(s_win);
    } else {
        ShowWindow(s_win, SW_HIDE);
    }
}

void change_value(int delta)
{
    const Row& r = k_rows[s_row];
    int v = row_value(r) + delta;
    if (v < 0) v = 0;
    if (v >= r.n) v = r.n - 1;
    apply_value(s_row, v);
    InvalidateRect(s_win, NULL, FALSE);
}

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        paint(dc);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_KEYDOWN:
        switch (w) {
        case VK_ESCAPE: show_panel(0); return 0;
        case VK_UP:
            if (s_row > k_cats[s_cat].first) s_row--;
            else s_row = k_cats[s_cat].first + k_cats[s_cat].n - 1;
            InvalidateRect(h, NULL, FALSE);
            return 0;
        case VK_DOWN:
            if (s_row < k_cats[s_cat].first + k_cats[s_cat].n - 1) s_row++;
            else s_row = k_cats[s_cat].first;
            InvalidateRect(h, NULL, FALSE);
            return 0;
        case VK_LEFT: change_value(-1); return 0;
        case VK_RIGHT: change_value(1); return 0;
        case VK_TAB: {
            const int dir = (GetKeyState(VK_SHIFT) & 0x8000) ? NCAT - 1 : 1;
            s_cat = (s_cat + dir) % NCAT;
            s_row = k_cats[s_cat].first;
            InvalidateRect(h, NULL, FALSE);
            return 0;
        }
        }
        return 0;
    case WM_LBUTTONDOWN: {
        const int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
        for (int i = 0; i < NCAT; i++)
            if (x >= s_cat_rc[i].left && x < s_cat_rc[i].right && y >= s_cat_rc[i].top && y < s_cat_rc[i].bottom) {
                s_cat = i;
                s_row = k_cats[i].first;
                InvalidateRect(h, NULL, FALSE);
                return 0;
            }
        for (int i = 0; i < NROW; i++) {
            const RECT& r = s_row_rc[i];
            if (x < r.left || x >= r.right || y < r.top || y >= r.bottom) continue;
            const int rel = x - r.left;
            if (rel < K(300)) { s_row = i; InvalidateRect(h, NULL, FALSE); return 0; }
            if (rel < K(330)) { s_row = i; change_value(-1); return 0; }
            if (rel < K(520)) { s_row = i; InvalidateRect(h, NULL, FALSE); return 0; }
            if (rel < K(550)) { s_row = i; change_value(1); return 0; }
            s_row = i;
            InvalidateRect(h, NULL, FALSE);
            return 0;
        }
        return 0;
    }
    case WM_CLOSE:
        show_panel(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI thread_main(LPVOID)
{
    typedef DPI_AWARENESS_CONTEXT (WINAPI *set_ctx_fn)(DPI_AWARENESS_CONTEXT);
    if (HMODULE u = GetModuleHandleA("user32.dll"))
        if (set_ctx_fn f = (set_ctx_fn)(void*)GetProcAddress(u, "SetThreadDpiAwarenessContext"))
            f((DPI_AWARENESS_CONTEXT)-4);
    HINSTANCE inst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"GOWASettingsOverlay";
    if (!RegisterClassExW(&wc)) return 0;

    HDC screen = GetDC(NULL);
    const int dpi = screen ? GetDeviceCaps(screen, LOGPIXELSY) : 96;
    if (screen) ReleaseDC(NULL, screen);
    float k = dpi / 96.0f;
    if (k > 1.5f) k = 1.5f;
    s_dpi_k1000 = (int)(k * 1000.0f);
    s_w = K(PANEL_W);
    s_h = K(PANEL_H);

    RECT work = monitor_work();
    s_win = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"Ajustes \u00B7 F1",
                            WS_POPUP, work.left + K(80), work.top + K(60), s_w, s_h, NULL, NULL, inst, NULL);
    if (!s_win) return 0;

    s_cat = 0;
    s_row = 0;
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        static int down_before;
        const int down = (GetAsyncKeyState(VK_F1) & 0x8000) != 0;
        if (down && !down_before) show_panel(!s_open);
        down_before = down;
        Sleep(30);
    }
    return 0;
}

}  // namespace

extern "C" void gowa_ingsettings_toggle(void) { show_panel(!s_open); }

/* Called once, after the game is up: the panel stays hidden until F1. */
extern "C" void gowa_ingsettings_start(void)
{
    static int started;
    if (started) return;
    started = 1;
    CreateThread(NULL, 0, thread_main, NULL, 0, NULL);
}
