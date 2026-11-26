/*
 * The graphics settings over the game (F1): the same values the launcher's Graphics page writes, changed while
 * playing and kept in the settings file. A window of its own, in the launcher's look (dark, gold frame, the red
 * header), opened and closed with F1 (or Esc), the key read from the physical state so it works whatever has the
 * focus. What the picture can take at once is applied (the field of view is read each frame); the rest carries an
 * asterisk and applies at the next start, as in the launcher.
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "ps3emu/ps3_settings.h"
#include "rsx_d3d12_backend.h"

namespace {

/* The launcher's palette (ui_new.inc). */
const COLORREF C_BG = RGB(13, 15, 18);
const COLORREF C_PANEL = RGB(15, 21, 25);
const COLORREF C_RED = RGB(0x9E, 0x1B, 0x1E);
const COLORREF C_GOLD = RGB(0xD9, 0x9A, 0x2B);
const COLORREF C_GOLD_HI = RGB(0xF2, 0xC1, 0x5A);
const COLORREF C_TEXT = RGB(0xE6, 0xE9, 0xEA);
const COLORREF C_DIM = RGB(0x8C, 0x8F, 0x92);

struct Row {
    const char* section;
    const char* key;
    const wchar_t* label;
    const char* const* values;
    int n;
    int restart;   /* applies at the next start */
};

const char* const k_scale[] = { "bilinear", "sharp", "fsr1", "fsr3" };
const char* const k_rscale[] = { "1", "1.5", "2", "native" };
const char* const k_aa[] = { "off", "smaa" };
const char* const k_sharp[] = { "off", "low", "medium", "high", "max" };
const char* const k_aniso[] = { "game", "2", "4", "8", "16" };
const char* const k_shres[] = { "1", "2", "4" };
const char* const k_ao[] = { "off", "on", "high" };
const char* const k_onoff[] = { "off", "on" };
const char* const k_cas[] = { "off", "low", "medium", "high", "max" };
const char* const k_shf[] = { "game", "smooth" };
const char* const k_cap[] = { "off", "20", "30", "120", "144", "unlocked" };
const char* const k_fov[] = { "0.9", "1", "1.1", "1.2", "1.3" };

const Row k_rows[] = {
    { "graphics", "scaling", L"ESCALADO", k_scale, 4, 1 },
    { "graphics", "render_scale", L"RESOLUCI\u00D3N INTERNA", k_rscale, 4, 1 },
    { "graphics", "antialiasing", L"ANTI-ALIASING (SMAA)", k_aa, 2, 1 },
    { "graphics", "sharpening", L"NITIDEZ FSR", k_sharp, 5, 1 },
    { "graphics", "anisotropy", L"FILTRADO ANISOTR\u00D3PICO", k_aniso, 5, 1 },
    { "graphics", "shadow_resolution", L"RESOLUCI\u00D3N DE SOMBRAS", k_shres, 3, 1 },
    { "graphics", "ambient_occlusion", L"OCLUSI\u00D3N AMBIENTAL", k_ao, 3, 1 },
    { "graphics", "deband", L"DEBANDING", k_onoff, 2, 1 },
    { "graphics", "cas", L"CAS (NITIDEZ)", k_cas, 5, 1 },
    { "graphics", "shadow_filter", L"FILTRO DE SOMBRAS", k_shf, 2, 1 },
    { "display", "hdr", L"HDR", k_onoff, 2, 1 },
    { "display", "frame_cap", L"L\u00CDMITE DE FPS", k_cap, 6, 1 },
    { "graphics", "fov", L"CAMPO DE VISI\u00D3N (EN VIVO)", k_fov, 5, 0 },
};
enum { NR = (int)(sizeof k_rows / sizeof k_rows[0]) };
const int ROW_H = 34, HEAD = 46, PAD = 16, W_WIN = 560;

HWND s_win;
HWND s_combos[NR];
HFONT s_font, s_font_cap;
HBRUSH s_bg, s_panel, s_red, s_dark;
int s_open;

int value_index(const Row& r)
{
    const char* cur = ps3_settings_str(r.section, r.key, NULL, r.values[0]);
    for (int i = 0; i < r.n; i++)
        if (cur && ps3_settings_ieq(cur, r.values[i])) return i;
    return 0;
}

void apply_row(int i)
{
    const Row& r = k_rows[i];
    const int sel = (int)SendMessageW(s_combos[i], CB_GETCURSEL, 0, 0);
    if (sel < 0 || sel >= r.n) return;
    ps3_settings_set(r.section, r.key, r.values[sel]);
    ps3_settings_save(NULL);
    wchar_t msg[160];
    swprintf(msg, 160, L"Ajustes de imagen \u00B7 %ls: %hs%s", r.label, r.values[sel],
             r.restart ? L" (al reiniciar)" : L" (en vivo)");
    SetWindowTextW(s_win, msg);
}

void show_panel(int on)
{
    s_open = on;
    if (!s_win) return;
    if (on) {
        SetWindowPos(s_win, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        SetForegroundWindow(s_win);
    } else {
        ShowWindow(s_win, SW_HIDE);
    }
}

void paint_chrome(HWND h)
{
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    RECT r;
    GetClientRect(h, &r);
    FillRect(dc, &r, s_bg);
    /* The red header, the gold line under it and the title, as the launcher's pages. */
    RECT head = { 0, 0, r.right, HEAD };
    FillRect(dc, &head, s_red);
    RECT line = { 0, HEAD - 2, r.right, HEAD };
    FillRect(dc, &line, s_panel);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    HGDIOBJ old = SelectObject(dc, s_font_cap);
    RECT t = { PAD, 8, r.right - PAD, HEAD - 8 };
    DrawTextW(dc, L"AJUSTES DE IMAGEN  \u00B7  F1", -1, &t, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(dc, C_GOLD);
    RECT hint = { r.right - PAD - 120, 8, r.right - PAD, HEAD - 8 };
    DrawTextW(dc, L"F1 / ESC", -1, &hint, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, old);
    /* The footer note. */
    RECT foot = { PAD, r.bottom - 44, r.right - PAD, r.bottom - 10 };
    SetTextColor(dc, C_DIM);
    SelectObject(dc, s_font);
    DrawTextW(dc, L"Los cambios se guardan al momento.  * = al reiniciar", -1, &foot,
              DT_LEFT | DT_TOP | DT_SINGLELINE);
    EndPaint(h, &ps);
}

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        paint_chrome(h);
        return 0;
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)w;
        SetTextColor(dc, C_GOLD_HI);
        SetBkColor(dc, C_BG);
        return (LRESULT)s_bg;
    }
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX: {
        HDC dc = (HDC)w;
        SetTextColor(dc, C_TEXT);
        SetBkColor(dc, C_PANEL);
        return (LRESULT)s_panel;
    }
    case WM_KEYDOWN:
        if (w == VK_ESCAPE) { show_panel(0); return 0; }
        return 0;
    case WM_CLOSE:
        show_panel(0);
        return 0;
    case WM_COMMAND:
        if (HIWORD(w) == CBN_SELCHANGE) {
            for (int i = 0; i < NR; i++)
                if ((HWND)l == s_combos[i]) { apply_row(i); return 0; }
        }
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

DWORD WINAPI thread_main(LPVOID)
{
    /* The metrics below are physical pixels: without this the window lands where the 150% scaling puts it. */
    typedef DPI_AWARENESS_CONTEXT (WINAPI *set_ctx_fn)(DPI_AWARENESS_CONTEXT);
    if (HMODULE u = GetModuleHandleA("user32.dll"))
        if (set_ctx_fn f = (set_ctx_fn)(void*)GetProcAddress(u, "SetThreadDpiAwarenessContext"))
            f((DPI_AWARENESS_CONTEXT)-4);   /* PER_MONITOR_AWARE_V2 */
    HINSTANCE inst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"GOWASettingsOverlay";
    if (!RegisterClassExW(&wc)) return 0;

    s_bg = CreateSolidBrush(C_BG);
    s_panel = CreateSolidBrush(C_PANEL);
    s_red = CreateSolidBrush(C_RED);
    s_dark = CreateSolidBrush(C_PANEL);
    HDC sdc = GetDC(NULL);
    const int dpi_sys = sdc ? GetDeviceCaps(sdc, LOGPIXELSY) : 96;
    if (sdc) ReleaseDC(NULL, sdc);
    float k = dpi_sys / 96.0f;
    if (k > 1.5f) k = 1.5f;
    const int row_h = (int)(ROW_H * k), head = (int)(HEAD * k), pad = (int)(PAD * k);
    const int win_w = (int)(W_WIN * k);
    s_font = CreateFontW((int)(-15 * k), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    s_font_cap = CreateFontW((int)(-16 * k), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

    const int h = head + pad + NR * row_h + (int)(72 * k);   /* the footer note fits under the last row */
    /* At the right of the work area, as the launcher's own panel, not over the middle of the picture. */
    RECT work = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    const int px = work.left + (work.right - work.left - win_w) / 2;
    int py = work.top + (work.bottom - work.top - h) / 2;
    if (py < work.top + 24) py = work.top + 24;
    s_win = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"Ajustes de imagen \u00B7 F1",
                            WS_POPUP, px, py, win_w, h, NULL, NULL, inst, NULL);
    if (!s_win) return 0;
    int y = head + pad;
    for (int i = 0; i < NR; i++) {
        wchar_t lab[96];
        swprintf(lab, 96, L"%ls%s", k_rows[i].label, k_rows[i].restart ? L"  *" : L"");
        CreateWindowExW(0, L"STATIC", lab, WS_CHILD | WS_VISIBLE | SS_LEFT, pad, y + (int)(6 * k),
                        (int)(300 * k), (int)(20 * k), s_win, NULL, inst, NULL);
        s_combos[i] = CreateWindowExW(0, L"COMBOBOX", NULL,
                                      WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
                                      pad + (int)(300 * k), y, (int)(200 * k), (int)(220 * k),
                                      s_win, (HMENU)(INT_PTR)(100 + i), inst, NULL);
        for (int k = 0; k < k_rows[i].n; k++) {
            wchar_t wv[96];
            MultiByteToWideChar(CP_UTF8, 0, k_rows[i].values[k], -1, wv, 96);
            SendMessageW(s_combos[i], CB_ADDSTRING, 0, (LPARAM)wv);
        }
        SendMessageW(s_combos[i], CB_SETCURSEL, value_index(k_rows[i]), 0);
        SendMessageW(s_combos[i], WM_SETFONT, (WPARAM)s_font, TRUE);
        y += row_h;
    }
    for (HWND c = GetWindow(s_win, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        SendMessageW(c, WM_SETFONT, (WPARAM)s_font, TRUE);

    /* F1 by its physical state: the game's window has the focus, so no message reaches this one. */
    int down_before = 0;
    MSG msg;
    for (;;) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        const int down = (GetAsyncKeyState(VK_F1) & 0x8000) != 0;
        if (down && !down_before) show_panel(!s_open);
        down_before = down;
        Sleep(35);
    }
    return 0;
}

}  // namespace

extern "C" void gowa_ingsettings_toggle(void) { show_panel(!s_open); }

static int key_hook(int vk)
{
    if (vk != VK_F1) return 0;
    gowa_ingsettings_toggle();
    return 1;
}

/* Called once, after the game is up: the window stays hidden until F1. */
extern "C" void gowa_ingsettings_start(void)
{
    static int started;
    if (started) return;
    started = 1;
    CreateThread(NULL, 0, thread_main, NULL, 0, NULL);
    /* No key hook: the game's window forwards F1 here too, and two toggles for one press cancel out. The thread
     * reads the key's physical state instead, which works whatever window has the focus. */
}
