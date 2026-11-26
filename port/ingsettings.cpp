/*
 * The graphics settings over the game (F1): the same values the launcher's Graphics page writes, changed while
 * playing and kept in the settings file. A small window of its own, topmost, with one list a value: what the
 * picture can take at once is applied (the field of view reads the setting each frame); the rest is marked with an
 * asterisk and applies at the next start, as in the launcher.
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "ps3emu/ps3_settings.h"

namespace {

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
    { "graphics", "scaling", L"Escalado", k_scale, 4, 1 },
    { "graphics", "render_scale", L"Resoluci\u00F3n interna", k_rscale, 4, 1 },
    { "graphics", "antialiasing", L"Anti-aliasing (SMAA)", k_aa, 2, 1 },
    { "graphics", "sharpening", L"Nitidez FSR", k_sharp, 5, 1 },
    { "graphics", "anisotropy", L"Filtrado anisotr\u00F3pico", k_aniso, 5, 1 },
    { "graphics", "shadow_resolution", L"Resoluci\u00F3n de sombras", k_shres, 3, 1 },
    { "graphics", "ambient_occlusion", L"Oclusi\u00F3n ambiental", k_ao, 3, 1 },
    { "graphics", "deband", L"Debanding", k_onoff, 2, 1 },
    { "graphics", "cas", L"CAS (nitidez)", k_cas, 5, 1 },
    { "graphics", "shadow_filter", L"Filtro de sombras", k_shf, 2, 1 },
    { "display", "hdr", L"HDR", k_onoff, 2, 1 },
    { "display", "frame_cap", L"L\u00EDmite de FPS", k_cap, 6, 1 },
    { "graphics", "fov", L"Campo de visi\u00F3n (en vivo)", k_fov, 5, 0 },
};
enum { NR = (int)(sizeof k_rows / sizeof k_rows[0]) };

HWND s_win, s_combos[NR];
WNDPROC s_edit_old;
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
    swprintf(msg, 160, L"%ls: %hs%s", r.label, r.values[sel], r.restart ? L" (al reiniciar)" : L"");
    SetWindowTextW(s_win, msg);
}

LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_HOTKEY:
        if (w == 1) {
            s_open = !s_open;
            ShowWindow(h, s_open ? SW_SHOW : SW_HIDE);
            if (s_open) SetForegroundWindow(h);
        }
        return 0;
    case WM_CLOSE:
        s_open = 0;
        ShowWindow(h, SW_HIDE);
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
    HINSTANCE inst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(18, 20, 24));
    wc.lpszClassName = L"GOWASettingsOverlay";
    if (!RegisterClassExW(&wc)) return 0;

    const int row_h = 34, w = 470, h = 92 + NR * row_h + 56;
    const int px = (GetSystemMetrics(SM_CXSCREEN) - w) / 2, py = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
    s_win = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"Ajustes de imagen (F1)",
                            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, px, py < 40 ? 40 : py, w, h,
                            NULL, NULL, inst, NULL);
    if (!s_win) return 0;
    HFONT font = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    int y = 10;
    for (int i = 0; i < NR; i++) {
        CreateWindowExW(0, L"STATIC", k_rows[i].label, WS_CHILD | WS_VISIBLE | SS_LEFT, 14, y + 5, 200, 22,
                        s_win, NULL, inst, NULL);
        s_combos[i] = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", NULL,
                                      WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 220, y, 230, 200,
                                      s_win, (HMENU)(INT_PTR)(100 + i), inst, NULL);
        for (int k = 0; k < k_rows[i].n; k++) {
            wchar_t wv[96];
            MultiByteToWideChar(CP_UTF8, 0, k_rows[i].values[k], -1, wv, 96);
            SendMessageW(s_combos[i], CB_ADDSTRING, 0, (LPARAM)wv);
        }
        SendMessageW(s_combos[i], CB_SETCURSEL, value_index(k_rows[i]), 0);
        SendMessageW(s_combos[i], WM_SETFONT, (WPARAM)font, TRUE);
        y += row_h;
    }
    CreateWindowExW(0, L"STATIC", L"Los cambios se guardan al momento. Con * se aplican al reiniciar.", WS_CHILD | WS_VISIBLE,
                    14, y + 8, w - 28, 20, s_win, NULL, inst, NULL);
    CreateWindowExW(0, L"STATIC", L"F1 abre y cierra esta ventana.", WS_CHILD | WS_VISIBLE,
                    14, y + 30, w - 28, 20, s_win, NULL, inst, NULL);
    for (HWND c = GetWindow(s_win, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        SendMessageW(c, WM_SETFONT, (WPARAM)font, TRUE);

    RegisterHotKey(NULL, 1, 0, VK_F1);   /* the thread's queue gets WM_HOTKEY */
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

}  // namespace

#include "rsx_d3d12_backend.h"

/* F1 toggles it, from the game's window (the backend's hook) or the system hotkey. */
extern "C" void gowa_ingsettings_toggle(void)
{
    if (s_win) PostMessageW(s_win, WM_HOTKEY, 1, 0);
}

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
    rsx_d3d12_backend_set_key_hook(key_hook);
}
