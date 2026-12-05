/*
 * The graphics settings over the game (F1 or holding SELECT): the launcher's own look -- the dark sheet, the red,
 * the gold -- over the picture, which shows through it, blurred. Four groups, each row a value, a badge that says
 * whether it applies at once or at the next start, and a line under it that says what it does. Every change is
 * saved at once; what the picture can take at once is applied (the field of view is read every frame).
 *
 * The panel is laid out in its own units (1000 x 640) and scaled by the work area, so it fits and stays centred in
 * a window and in full screen alike, whatever the display's scaling says.
 */
#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <string.h>

#include "ps3emu/ps3_settings.h"
#include "rsx_d3d12_backend.h"
#include "i18n.h"

#pragma comment(lib, "msimg32.lib")   /* AlphaBlend */
#pragma comment(lib, "winmm.lib")

namespace {

const COLORREF C_BG = RGB(13, 15, 18);
const COLORREF C_PANEL = RGB(0x1A, 0x1E, 0x24);   /* los mismos tokens que el launcher (ui_new.inc) */
const COLORREF C_RED = RGB(0x9E, 0x1B, 0x1E);
const COLORREF C_RED_DARK = RGB(0x6E, 0x12, 0x16);
const COLORREF C_GOLD = RGB(0xD9, 0x77, 0x24);
const COLORREF C_GOLD_HI = RGB(0xF2, 0xA9, 0x3B);
const COLORREF C_TEXT = RGB(0xEA, 0xE6, 0xDF);
const COLORREF C_DIM = RGB(0x8C, 0x92, 0x9A);
const COLORREF C_LINE = RGB(0x2A, 0x30, 0x38);

/* La Cinzel del launcher (recurso 103), cargada en memoria: el panel es parte de la misma identidad. */
const wchar_t* face_display(void)
{
    static const wchar_t* face;
    if (face) return face;
    face = L"Georgia";   /* si el recurso faltara */
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(103), MAKEINTRESOURCEW(10));
    if (!r) return face;
    HGLOBAL g = LoadResource(NULL, r);
    const void* bytes = g ? LockResource(g) : NULL;
    const DWORD n = SizeofResource(NULL, r);
    if (!bytes || !n) return face;
    DWORD count = 0;
    if (AddFontMemResourceEx((void*)bytes, n, NULL, &count) && count) face = L"Cinzel";
    return face;
}

struct Row {
    const char* section;
    const char* key;
    const wchar_t* label;
    const char* const* values;
    int n;
    int restart;
    const wchar_t* desc;
};

const char* const V_RSCALE[] = { "1", "1.5", "2", "3", "native" };
const char* const V_SHADOW[] = { "0.5", "1", "2", "4" };
const char* const V_ONOFF[] = { "off", "on" };
const char* const V_SCALE[] = { "bilinear", "sharp", "fsr1", "fsr3", "fsr4" };   /* v0.1.7: sin XeSS */
/* The launcher's list, value for value and in the same order (launcher.cpp, k_xq): this panel reads the setting
 * as the launcher writes it, so a value missing here (ultra_quality_plus was) came up as the first entry, "auto",
 * and the two panels then disagreed about what the .ini said. */
const char* const V_XQ[] = { "auto", "native", "ultra_quality_plus", "ultra_quality", "quality", "balanced",
                             "performance", "ultra_performance" };
const char* const V_SHARP[] = { "off", "low", "medium", "high", "max" };
const char* const V_ANISO[] = { "game", "2", "4", "8", "16" };
const char* const V_CAP[] = { "off", "20", "30", "120", "144", "unlocked" };
const char* const V_FPS[] = { "off", "overlay" };
const char* const V_GRADE[] = { "off", "low", "medium", "high", "max" };
const char* const V_AO[] = { "off", "on", "high" };
const char* const V_SHF[] = { "game", "smooth" };
const char* const V_FOV[] = { "0.8", "0.9", "1", "1.1", "1.2" };   /* as Ascension-R: 80%, 90%, the game, 110%, 120% */

const Row k_rows[] = {
    { "graphics", "render_scale", L"Resoluci\u00F3n interna", V_RSCALE, 5, 1,
      L"La resoluci\u00F3n a la que se dibuja: m\u00E1s alta, m\u00E1s n\u00EDtida y m\u00E1s lenta. Con XeSS la fija "
      L"el preset de calidad (p. ej. Ultra Quality + = 1970x1108 para 2560x1440) y este valor no se usa." },
    { "graphics", "shadow_resolution", L"Sombras din\u00E1micas", V_SHADOW, 4, 0,
      L"La mitad, el doble o el cu\u00E1druple de la resoluci\u00F3n con que la sombra se dibuja: menos o m\u00E1s detalle. Se aplica al momento." },
    { "display", "hdr", L"HDR", V_ONOFF, 2, 0, L"HDR10 a la pantalla: el color por encima del blanco. Se aplica al momento." },
    { "graphics", "scaling", L"Escalado", V_SCALE, 5, 0,
      L"Cómo se lleva la imagen a la ventana: bilineal, sharp, AMD FSR 1, FSR 3.1 o FSR 4.1." },
    { "graphics", "sharpening", L"Nitidez FSR", V_SHARP, 5, 0,
      L"El paso de nitidez del escalado. En exceso puede verse granular. Se aplica al momento." },
    { "graphics", "anisotropy", L"Filtro anisotr\u00F3pico", V_ANISO, 5, 0,
      L"El filtrado de las texturas en el suelo y en las paredes vistas de lejos. Se aplica al momento." },
    { "display", "frame_cap", L"L\u00EDmite de FPS", V_CAP, 6, 0,
      L"El ritmo al que el juego entrega im\u00E1genes. En vivo se nota al momento." },
    { "display", "vsync", L"VSync", V_ONOFF, 2, 0,
      L"V\u00EDnculo con el refresco del monitor: quita el desgarro, a\u00F1ade latencia." },
    { "display", "low_latency", L"Baja latencia", V_ONOFF, 2, 0,
      L"Un fotograma en vuelo en vez de la cola del swap chain: el mando responde antes. Se aplica al momento." },
    { "display", "show_fps", L"Contador de FPS", V_FPS, 2, 0,
      L"El medidor de fotogramas sobre la imagen (FPS, tiempo de fotograma y carga de CPU, GPU, PPU, SPU y RSX)." },
    { "graphics", "contrast", L"Contraste", V_GRADE, 5, 0,
      L"Una curva en S sobre la imagen final: m\u00E1s profundidad. Se aplica al momento (breve tir\u00F3n)." },
    { "graphics", "vibrance", L"Intensidad del color", V_GRADE, 5, 0,
      L"Sube los colores apagados sin tocar los que ya est\u00E1n saturados. Se aplica al momento (breve tir\u00F3n)." },
    { "graphics", "deband", L"Debanding", V_ONOFF, 2, 0,
      L"Quita las bandas del cielo y de la niebla. Se aplica al momento." },
    { "graphics", "cas", L"CAS (nitidez)", V_GRADE, 5, 0,
      L"El contraste adaptativo de AMD sobre la imagen final. Se aplica al momento." },
    { "graphics", "ambient_occlusion", L"Oclusi\u00F3n ambiental", V_AO, 3, 0,
      L"Una sombra suave donde dos superficies se juntan. Se aplica al momento." },
    { "graphics", "shadow_filter", L"Filtro de sombras", V_SHF, 2, 0,
      L"El borde de las sombras: el del juego o suavizado 3x3. Se aplica al momento (breve tir\u00F3n)." },
    { "graphics", "fov", L"Campo de visi\u00F3n", V_FOV, 5, 0,
      L"El campo de visi\u00F3n. En vivo se ve al mover la c\u00E1mara." },
};

struct Cat { const wchar_t* name; int first, n; };
/* 17 filas sin la de XeSS: Escalado 3..5, Fotogramas 6..9, Imagen 10..16 (el rango de 18 leia k_rows[17] fuera del array) */
  const Cat k_cats[] = { { L"Pantalla", 0, 3 }, { L"Escalado", 3, 3 }, { L"Fotogramas", 6, 4 }, { L"Imagen", 10, 7 } };
enum { NCAT = 4, NROW = (int)(sizeof k_rows / sizeof k_rows[0]) };

/* The panel's own units. */
const int DW = 1000, DH = 640;
const int HEAD_H = 92, SIDE_W = 232, CONTENT_X = 252, ROW_Y = 148, ROW_H = 52, ROW_GAP = 4;
const int BADGE_W = 132, BADGE_H = 24;

HWND s_win;
int s_cat, s_row;
float s_k = 1.0f;
int s_w, s_h;
HBITMAP s_back;
int s_open;
RECT s_cat_rc[NCAT], s_row_rc[NROW];

int S(int v) { return (int)(v * s_k + 0.5f); }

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

RECT monitor_work(void)
{
    HWND game = GetForegroundWindow();
    HMONITOR mon = MonitorFromWindow(game ? game : GetDesktopWindow(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi;
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(mon, &mi)) return mi.rcWork;
    /* Fallback: the primary display's physical size (GetSystemMetrics is DPI-scaled). */
    DEVMODEW dm;
    memset(&dm, 0, sizeof dm);
    dm.dmSize = sizeof dm;
    if (EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &dm)) {
        RECT r = { 0, 0, (LONG)dm.dmPelsWidth, (LONG)dm.dmPelsHeight };
        return r;
    }
    RECT r = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    return r;
}

void save_backdrop(void)
{
    if (s_back) { DeleteObject(s_back); s_back = NULL; }
    RECT r;
    GetWindowRect(s_win, &r);
    HDC screen = GetDC(NULL);
    if (!screen) return;
    HDC dc = CreateCompatibleDC(screen);
    s_back = CreateCompatibleBitmap(screen, s_w, s_h);
    HGDIOBJ old = SelectObject(dc, s_back);
    BitBlt(dc, 0, 0, s_w, s_h, screen, r.left, r.top, SRCCOPY);
    SelectObject(dc, old);
    DeleteDC(dc);
    ReleaseDC(NULL, screen);
    /* Blur it: a box blur, rows then columns, twice. */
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
    HGDIOBJ old2 = SelectObject(dc2, s_back);
    GetDIBits(dc2, s_back, 0, (UINT)s_h, px, &bi, DIB_RGB_COLORS);
    unsigned char* tmp = (unsigned char*)malloc((size_t)s_w * s_h * 4);
    const int rad = s_w > 1000 ? 8 : 5;
    const int span = rad * 2 + 1;
    if (tmp) {
        for (int pass = 0; pass < 2; pass++) {
            for (int y = 0; y < s_h; y++) {
                unsigned char* in = px + (size_t)y * s_w * 4;
                unsigned char* out = tmp + (size_t)y * s_w * 4;
                int sr = 0, sg = 0, sb = 0;
                for (int x = 0; x <= rad && x < s_w; x++) { sr += in[x * 4]; sg += in[x * 4 + 1]; sb += in[x * 4 + 2]; }
                for (int x = 0; x < s_w; x++) {
                    out[x * 4] = (unsigned char)(sr / span);
                    out[x * 4 + 1] = (unsigned char)(sg / span);
                    out[x * 4 + 2] = (unsigned char)(sb / span);
                    out[x * 4 + 3] = 255;
                    const int add = x + rad + 1, sub = x - rad;
                    if (add < s_w) { sr += in[add * 4]; sg += in[add * 4 + 1]; sb += in[add * 4 + 2]; }
                    if (sub >= 0) { sr -= in[sub * 4]; sg -= in[sub * 4 + 1]; sb -= in[sub * 4 + 2]; }
                }
            }
            for (int x = 0; x < s_w; x++) {
                int sr = 0, sg = 0, sb = 0;
                for (int y = 0; y <= rad && y < s_h; y++) {
                    const unsigned char* p = tmp + ((size_t)y * s_w + x) * 4;
                    sr += p[0]; sg += p[1]; sb += p[2];
                }
                for (int y = 0; y < s_h; y++) {
                    unsigned char* o = px + ((size_t)y * s_w + x) * 4;
                    o[0] = (unsigned char)(sr / span);
                    o[1] = (unsigned char)(sg / span);
                    o[2] = (unsigned char)(sb / span);
                    o[3] = 255;
                    const int add = y + rad + 1, sub = y - rad;
                    if (add < s_h) { const unsigned char* p = tmp + ((size_t)add * s_w + x) * 4; sr += p[0]; sg += p[1]; sb += p[2]; }
                    if (sub >= 0) { const unsigned char* p = tmp + ((size_t)sub * s_w + x) * 4; sr -= p[0]; sg -= p[1]; sb -= p[2]; }
                }
            }
        }
        free(tmp);
    }
    SetDIBits(dc2, s_back, 0, (UINT)s_h, px, &bi, DIB_RGB_COLORS);
    free(px);
    SelectObject(dc2, old2);
    DeleteDC(dc2);
}

HBRUSH brush_at(COLORREF c);
HDC solid_at(COLORREF c);

void fill(HDC dc, RECT r, COLORREF c, int alpha)
{
    if (alpha >= 255) {
        FillRect(dc, &r, brush_at(c));
        return;
    }
    HDC solid = solid_at(c);
    if (!solid) return;
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)alpha, 0 };
    AlphaBlend(dc, r.left, r.top, r.right - r.left, r.bottom - r.top, solid, 0, 0, 1, 1, bf);
}

void pill(HDC dc, RECT r, COLORREF fillc, COLORREF border, int radius, int line)
{
    HBRUSH b = CreateSolidBrush(fillc);
    HPEN p = CreatePen(PS_SOLID, line, border);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

/* Fonts and brushes are made once: a repaint that creates them again flickered while the rows changed. */
HFONT font_at(int px, int bold, const wchar_t* face)
{
    struct Key { int px, bold; const wchar_t* face; HFONT f; };
    static Key cache[48];
    static int n;
    face = face ? face : L"Segoe UI";
    for (int i = 0; i < n; i++)
        if (cache[i].px == px && cache[i].bold == bold && !wcscmp(cache[i].face, face)) return cache[i].f;
    HFONT f = CreateFontW(-px, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                          face);
    if (n < 48) {
        cache[n].px = px;
        cache[n].bold = bold;
        cache[n].face = face;
        cache[n].f = f;
        n++;
    }
    return f;
}

HBRUSH brush_at(COLORREF c)
{
    struct Key { COLORREF c; HBRUSH b; };
    static Key cache[24];
    static int n;
    for (int i = 0; i < n; i++) if (cache[i].c == c) return cache[i].b;
    HBRUSH b = CreateSolidBrush(c);
    if (n < 24) { cache[n].c = c; cache[n].b = b; n++; }
    return b;
}

/* A one pixel sheet of one colour, for the alpha fills: AlphaBlend stretches it over the rectangle. */
HDC solid_at(COLORREF c)
{
    struct Key { COLORREF c; HDC dc; HBITMAP bm; void* bits; };
    static Key cache[24];
    static int n;
    for (int i = 0; i < n; i++) if (cache[i].c == c) return cache[i].dc;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = 1;
    bi.bmiHeader.biHeight = 1;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HDC screen = GetDC(NULL);
    HBITMAP bm = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    HDC dc = CreateCompatibleDC(screen);
    if (screen) ReleaseDC(NULL, screen);
    if (!bm || !dc) return NULL;
    HGDIOBJ old = SelectObject(dc, bm);
    (void)old;
    unsigned char* px = (unsigned char*)bits;
    px[0] = GetBValue(c); px[1] = GetGValue(c); px[2] = GetRValue(c); px[3] = 0;
    if (n < 24) { cache[n].c = c; cache[n].dc = dc; cache[n].bm = bm; cache[n].bits = bits; n++; }
    return dc;
}

void text(HDC dc, const wchar_t* s, RECT r, COLORREF c, int px, int bold, UINT align, const wchar_t* face)
{
    HFONT f = font_at(px, bold, face);
    HGDIOBJ old = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, align | DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, old);
}

/* Igual, pero envolviendo: la descripcion de la fila ocupa dos o tres lineas. */
void text_wrap(HDC dc, const wchar_t* s, RECT r, COLORREF c, int px, int bold, UINT align, const wchar_t* face)
{
    HFONT f = font_at(px, bold, face);
    HGDIOBJ old = SelectObject(dc, f);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, align | DT_WORDBREAK);
    SelectObject(dc, old);
}

const wchar_t* row_desc(const Row& r);   /* definida mas abajo, antes de paint_into */

int scaling_state(int row);

/* The line under the rows: with FSR 3 chosen, the two rows that then need a start say so here. */
const wchar_t* desc_for(int row)
{
    if (!strcmp(k_rows[row].key, "scaling") &&
        (ps3_settings_ieq(ps3_settings_str("graphics", "scaling", NULL, "bilinear"), "fsr3") ||
         ps3_settings_ieq(ps3_settings_str("graphics", "scaling", NULL, "bilinear"), "fsr4")))
        return i18n_tr(L"panel.note.fsr3chain",
                       L"FSR 3 o 4 usa su propia cadena: con \u00E9l, HDR y Resoluci\u00F3n interna se aplican al reiniciar. "
                       L"Los dem\u00E1s ajustes siguen en vivo.");
    if ((!strcmp(k_rows[row].key, "hdr") || !strcmp(k_rows[row].key, "render_scale")) &&
        (rsx_d3d12_backend_fsr3_upscaling() || rsx_d3d12_backend_swap_wrapped()))
        return i18n_tr(L"panel.note.fsr3swap",
                       L"Con escalado FSR 3 esto se aplica al reiniciar: su cadena de swap es la del juego. "
                       L"Con FSR 1 o bilinear se aplica al momento.");
    return row_desc(k_rows[row]);
}

/* Los textos del panel salen de los .lang: los mismos opt.<seccion>.<clave> del launcher para las filas, y las
 * claves panel.* para lo que solo existe aqui. Se consultan al dibujar: i18n_tr devuelve punteros al mapa, que
 * i18n_init vacia al cambiar de idioma (cachearlos los dejaba colgando). */
const wchar_t* row_label(const Row& r)
{
    wchar_t k[160];
    swprintf(k, 160, L"opt.%hs.%hs.label", r.section, r.key);
    return i18n_tr(k, r.label);
}

const wchar_t* row_desc(const Row& r)
{
    wchar_t k[160];
    swprintf(k, 160, L"opt.%hs.%hs.desc", r.section, r.key);
    return i18n_tr(k, r.desc);
}

/* El valor como lo escribe el .ini; si tiene nombre propio en el idioma (on, off, fsr3...), ese. */
const wchar_t* value_name(const char* v, wchar_t* out, size_t n)
{
    if (MultiByteToWideChar(CP_UTF8, 0, v, -1, out, (int)n) <= 0) return out;
    wchar_t k[96];
    swprintf(k, 96, L"panel.val.%ls", out);
    return i18n_tr(k, out);
}

const wchar_t* cat_name(int i)
{
    static const wchar_t* const keys[4] = { L"panel.cat.screen", L"panel.cat.scaling", L"panel.cat.frames",
                                            L"panel.cat.image" };
    return i18n_tr(keys[i < 0 || i > 3 ? 0 : i],
                   i == 0 ? L"Pantalla" : i == 1 ? L"Escalado" : i == 2 ? L"Fotogramas" : L"Imagen");
}

void paint_into(HDC dc)
{
    const int W = s_w, H = s_h;
    /* The game behind: blurred, then dimmed. */
    if (s_back) {
        HDC m = CreateCompatibleDC(dc);
        HGDIOBJ old = SelectObject(m, s_back);
        BitBlt(dc, 0, 0, W, H, m, 0, 0, SRCCOPY);
        SelectObject(m, old);
        DeleteDC(m);
    } else {
        fill(dc, (RECT){ 0, 0, W, H }, C_BG, 255);
    }
    /* The sheet: the picture still shows through it, only darker. */
    fill(dc, (RECT){ 0, 0, W, H }, C_BG, 140);   /* the picture shows through the panel */
    pill(dc, (RECT){ 0, 0, W, H }, RGB(10, 12, 15), C_GOLD, S(10), 1);

    /* The header: a red band, the title, the state. */
    HRGN clip = CreateRoundRectRgn(0, 0, W, H, S(10), S(10));
    SelectClipRgn(dc, clip);
    fill(dc, (RECT){ 0, 0, W, S(HEAD_H) }, C_RED_DARK, 235);
    SelectClipRgn(dc, NULL);
    DeleteObject(clip);
    fill(dc, (RECT){ 0, S(HEAD_H) - 1, W, S(HEAD_H) }, C_GOLD, 255);
    text(dc, i18n_tr(L"panel.title", L"AJUSTES"), (RECT){ S(26), S(6), S(360), S(HEAD_H - 8) }, C_GOLD_HI, S(36), 1,
         DT_LEFT, face_display());
    RECT p = { W - S(236), S(20), W - S(24), S(20) + S(30) };
    pill(dc, p, C_RED, C_RED, S(15), 1);
    text(dc, i18n_tr(L"panel.running", L"\u25CF  JUEGO EN MARCHA"),
         (RECT){ p.left + S(8), p.top, p.right - S(4), p.bottom }, C_TEXT, S(12), 1,
         DT_CENTER, NULL);
    text(dc, i18n_tr(L"panel.instant", L"Se guarda al instante"),
         (RECT){ W - S(236), S(52), W - S(24), S(52) + S(22) }, C_DIM, S(11), 0,
         DT_RIGHT, NULL);

    /* The groups. */
    for (int i = 0; i < NCAT; i++) {
        RECT r = { S(16), S(HEAD_H + 24 + i * 56), S(16) + S(SIDE_W - 32), S(HEAD_H + 24 + i * 56) + S(44) };
        s_cat_rc[i] = r;
        if (i == s_cat) {
            pill(dc, r, C_RED, C_RED, S(8), 1);
            fill(dc, (RECT){ r.left, r.top + S(8), r.left + S(4), r.bottom - S(8) }, C_GOLD_HI, 255);
        }
        text(dc, cat_name(i), (RECT){ r.left + S(18), r.top, r.right - S(10), r.bottom },
             i == s_cat ? C_TEXT : C_DIM, S(16), i == s_cat, DT_LEFT, NULL);
    }

    /* The group's rows. */
    const Cat& cat = k_cats[s_cat];
    text(dc, cat_name(s_cat), (RECT){ S(CONTENT_X), S(HEAD_H + 20), W - S(24), S(HEAD_H + 56) }, C_GOLD_HI, S(22), 1,
         DT_LEFT, face_display());
    fill(dc, (RECT){ S(CONTENT_X), S(HEAD_H + 60), W - S(24), S(HEAD_H + 61) }, C_LINE, 255);
    const int row_w = W - S(24) - S(CONTENT_X);
    for (int i = cat.first; i < cat.first + cat.n; i++) {
        const int at = i - cat.first;
        RECT r = { S(CONTENT_X), S(ROW_Y + at * (ROW_H + ROW_GAP)), S(CONTENT_X) + row_w,
                   S(ROW_Y + at * (ROW_H + ROW_GAP)) + S(ROW_H) };
        s_row_rc[i] = r;
        if (i == s_row) {
            pill(dc, r, C_RED, C_RED, S(8), 1);
            fill(dc, (RECT){ r.left, r.top + S(10), r.left + S(4), r.bottom - S(10) }, C_GOLD_HI, 255);
        } else {
            fill(dc, r, C_PANEL, 90);
        }
        text(dc, row_label(k_rows[i]), (RECT){ r.left + S(22), r.top, r.left + S(300), r.bottom },
             C_TEXT, S(16), i == s_row, DT_LEFT, NULL);
        /* The value, its arrows, the badge. */
        const int vx0 = r.left + S(320), vx1 = r.right - S(BADGE_W + 30);
        wchar_t raw[64];
        const wchar_t* val = value_name(k_rows[i].values[row_value(k_rows[i])], raw, 64);
        text(dc, L"\u2039", (RECT){ vx0, r.top, vx0 + S(26), r.bottom }, C_GOLD_HI, S(20), 1, DT_CENTER, NULL);
        text(dc, val, (RECT){ vx0 + S(26), r.top, vx1 - S(26), r.bottom }, C_TEXT, S(16), 0, DT_CENTER, NULL);
        text(dc, L"\u203A", (RECT){ vx1 - S(26), r.top, vx1, r.bottom }, C_GOLD_HI, S(20), 1, DT_CENTER, NULL);
        RECT br = { r.right - S(BADGE_W + 16), r.top + S(14), r.right - S(16), r.top + S(14) + S(BADGE_H) };
        const int st = scaling_state(i);
        const wchar_t* badge = st == 1 ? i18n_tr(L"panel.badge.off", L"SIN EFECTO")
                               : st == 2 ? i18n_tr(L"panel.badge.tremble", L"UI TEMBLA")
                               : (st == 3 || k_rows[i].restart) ? i18n_tr(L"panel.badge.restart", L"AL REINICIAR")
                                                                : i18n_tr(L"panel.badge.live", L"EN VIVO");
        const COLORREF bc = st == 1 ? C_DIM : st == 2 ? C_GOLD_HI : (st == 3 || k_rows[i].restart) ? C_GOLD : C_RED;
        pill(dc, br, C_PANEL, bc, S(12), 1);
        text(dc, badge, br, bc, S(10), 1, DT_CENTER, NULL);
    }

    /* What the selected row does. */
    fill(dc, (RECT){ S(CONTENT_X), S(DH - 96), S(CONTENT_X) + S(3), S(DH - 64) }, C_GOLD, 255);
    text_wrap(dc, desc_for(s_row), (RECT){ S(CONTENT_X) + S(14), S(DH - 112), W - S(24), S(DH - 54) }, C_GOLD_HI,
              S(13), 0, DT_LEFT, NULL);

    /* The keys. */
    fill(dc, (RECT){ S(16), S(DH - 40), W - S(16), S(DH - 39) }, C_LINE, 255);
    text(dc, i18n_tr(L"panel.help", L"\u2191\u2193 move     \u2190\u2192 adjust     Tab group     F1 close     Esc close"),
         (RECT){ S(16), S(DH - 38), W - S(16), S(DH - 10) }, C_DIM, S(11), 0, DT_CENTER, NULL);
}

/* The game's window (the foreground one before the panel opens), or the monitor's work area. The panel is sized
 * to it and centred in it: a window and full screen alike, whatever the display's scaling says. */
RECT game_frame(void)
{
    HWND fg = GetForegroundWindow();
    RECT r = { 0, 0, 0, 0 };
    if (fg && fg != s_win && GetWindowRect(fg, &r) && r.right - r.left > 320 && r.bottom - r.top > 240) return r;
    return monitor_work();
}

void show_panel(int on)
{
    s_open = on;
    if (!s_win) return;
    if (on) {
        /* El idioma elegido en el launcher, leido al abrir: el panel tambien sirve con --no-launcher, donde nadie
         * lo inicializo, y sigue un cambio de idioma sin reiniciar el juego. */
        i18n_init(ps3_settings_str("launcher", "language", "GOWA_LAUNCHER_LANGUAGE", NULL));
        RECT fr = game_frame();
        const int fw = fr.right - fr.left, fh = fr.bottom - fr.top;
        float k = fw / (float)DW;
        const float kh = fh / (float)DH;
        if (kh < k) k = kh;
        k *= 0.78f;                 /* a margin of picture round it */
        if (k > 1.2f) k = 1.2f;
        if (k < 0.5f) k = 0.5f;
        s_k = k;
        s_w = S(DW);
        s_h = S(DH);
        /* Centred in the game's frame, then kept inside the monitor's work area: a frame that reports more than
         * the screen shows leaves the panel where it can be seen. */
        RECT work = monitor_work();
        if (s_w > work.right - work.left - S(40)) { s_k *= (work.right - work.left - S(40)) / (float)s_w; s_w = S(DW); s_h = S(DH); }
        if (s_h > work.bottom - work.top - S(40)) { s_k *= (work.bottom - work.top - S(40)) / (float)s_h; s_w = S(DW); s_h = S(DH); }
        int px = fr.left + (fw - s_w) / 2;
        int py = fr.top + (fh - s_h) / 2;
        if (px + s_w > work.right) px = work.right - s_w - S(16);
        if (py + s_h > work.bottom) py = work.bottom - s_h - S(16);
        if (px < work.left + S(16)) px = work.left + S(16);
        if (py < work.top + S(16)) py = work.top + S(16);
        s_row = k_cats[s_cat].first;
        SetWindowPos(s_win, HWND_TOPMOST, px, py, s_w, s_h, SWP_SHOWWINDOW);
        save_backdrop();
        InvalidateRect(s_win, NULL, FALSE);
        SetForegroundWindow(s_win);
    } else {
        ShowWindow(s_win, SW_HIDE);
    }
}

/* FSR 3 with the render already at the display's size: the upscaler is not made (its jitter shook the menus'
 * text), so the row does nothing as it stands. */
/* 1 when the value does nothing (FSR 3 with the render at the display's size: the upscaler is not made), 2 when it
 * does something that shows (FSR 3 with a smaller render: its jitter shakes the menus' text), 0 otherwise. */
int scaling_state(int row)
{
    if (!strcmp(k_rows[row].key, "sharpening") && !rsx_d3d12_backend_upscaling()) return 1;   /* nothing scales */
    if ((!strcmp(k_rows[row].key, "render_scale") || !strcmp(k_rows[row].key, "hdr")) &&
        (rsx_d3d12_backend_fsr3_upscaling() || rsx_d3d12_backend_swap_wrapped()))
        return 3;   /* FSR 3 owns the swap chain: a start applies it */
    if (strcmp(k_rows[row].key, "scaling")) return 0;
    const char* sc = ps3_settings_str("graphics", "scaling", NULL, "bilinear");
    if (!ps3_settings_ieq(sc, "fsr3") && !ps3_settings_ieq(sc, "fsr4")) return 0;   /* bilinear, sharp and FSR 1 apply at once */
    if (!rsx_d3d12_backend_fsr3_upscaling()) return 3;   /* FSR 3's chain needs a start */
    const char* rs = ps3_settings_str("graphics", "render_scale", NULL, "native");
    return ps3_settings_ieq(rs, "native") ? 1 : 2;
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


/* The XInput button bits (xinput.h's, without its header and its link). */
#define XIP_DPAD_UP        0x0001
#define XIP_DPAD_DOWN      0x0002
#define XIP_DPAD_LEFT      0x0004
#define XIP_DPAD_RIGHT     0x0008
#define XIP_BACK           0x0020
#define XIP_LEFT_SHOULDER  0x0100
#define XIP_RIGHT_SHOULDER 0x0200
#define XIP_A              0x1000
#define XIP_B              0x2000

/* --- the pad ------------------------------------------------------------------------------------------------
 * XInput read here, in the panel's own thread: holding SELECT (Back) opens and closes it, as the other port does,
 * and while it is open the d-pad moves, A changes the value, the shoulders change the group and B closes. The pad
 * powers the game too; the panel only listens. */
typedef struct _XINPUT_GAMEPAD_PAD {
    WORD wButtons;
    BYTE bLeftTrigger, bRightTrigger;
    SHORT sThumbLX, sThumbLY, sThumbRX, sThumbRY;
} XINPUT_GAMEPAD_PAD;
typedef struct _XINPUT_STATE_PAD { DWORD dwPacketNumber; XINPUT_GAMEPAD_PAD Gamepad; } XINPUT_STATE_PAD;
typedef DWORD (WINAPI *xinput_get_state_fn)(DWORD, XINPUT_STATE_PAD*);

xinput_get_state_fn s_xinput;
int s_pad_ready;
int s_pad_seen;
DWORD s_pad_last_buttons;
DWORD s_pad_last_at;

void pad_load(void)
{
    if (s_pad_ready) return;
    s_pad_ready = 1;
    static const char* dlls[] = { "xinput1_4.dll", "xinput9_1_0.dll", "xinput1_3.dll" };
    for (int i = 0; i < 3 && !s_xinput; i++)
        if (HMODULE m = LoadLibraryA(dlls[i]))
            s_xinput = (xinput_get_state_fn)(void*)GetProcAddress(m, "XInputGetState");
}

/* SELECT, from the pad's own reports (cellPad.c's g_pad_report_hook), which is the same data the game reads:
 * held 600 ms it opens or closes the panel, once per hold. The hold only counts after a report with it up, so a
 * pad that reports it down from the start cannot open the panel by itself. */
/* SELECT: the reports come once a frame at most and can drop for a frame or two while the button is held, so the
 * hold is timed by the wall clock and a gap of 150 ms or more is what "released" means. One toggle per hold. */
unsigned long long s_sel_start, s_sel_last, s_sel_up_at = 0;
unsigned s_last_pad_reported;
int s_sel_down, s_sel_latch;

void pad_report(int port, unsigned buttons)
{
    if (port != 0) return;   /* the pad the game uses on its first port */
    s_last_pad_reported = buttons;
    const unsigned long long now = GetTickCount64();
    const int sel = (buttons & 1u) != 0;   /* CELL_PAD_CTRL_SELECT */
    if (!sel) return;
    s_sel_last = now;
    if (!s_sel_down) {
        if (now - s_sel_up_at < 90) return;   /* already down when first seen: not a press */
        s_sel_down = 1;
        s_sel_start = now;
    }
    if (!s_sel_latch && now - s_sel_start >= 500) {
        s_sel_latch = 1;
        fprintf(stderr, "[ajustes] SELECT: %s\n", s_open ? "close" : "open");
        fflush(stderr);
        show_panel(!s_open);
    }
}

/* -1 none, else the buttons of the first pad that answers. */
DWORD pad_buttons(DWORD* packet)
{
    pad_load();
    if (!s_xinput) return 0;
    for (DWORD i = 0; i < 4; i++) {
        XINPUT_STATE_PAD st;
        memset(&st, 0, sizeof st);
        if (s_xinput(i, &st) == 0) {   /* ERROR_SUCCESS: the pad answered; its packet may still be 0 */
            if (packet) *packet = st.dwPacketNumber;
            return st.Gamepad.wButtons;
        }
    }
    return 0;
}

void pad_poll(void)
{
    const DWORD now = GetTickCount();
    DWORD pkt = 0;
    const DWORD b = pad_buttons(&pkt);
    const DWORD pressed = b & ~s_pad_last_buttons;
    if (b && !s_pad_seen) { s_pad_seen = 1; fprintf(stderr, "[ajustes] pad: 0x%04lX\n", (unsigned long)b); fflush(stderr); }
    s_pad_last_buttons = b;
    s_pad_last_at = now;

    /* SELECT is cellPad's report hook (pad_report), not this one: one door per press. A hold that stopped being
     * reported for 150 ms is released. */
    if (s_sel_down && GetTickCount64() - s_sel_last > 150) {
        s_sel_down = 0;
        s_sel_latch = 0;
        s_sel_up_at = GetTickCount64();
    }
    if (!s_open) return;
    if (pressed & XIP_DPAD_UP) {
        const int first = k_cats[s_cat].first, last = first + k_cats[s_cat].n - 1;
        s_row = s_row <= first ? last : s_row - 1;
        InvalidateRect(s_win, NULL, FALSE);
    }
    if (pressed & XIP_DPAD_DOWN) {
        const int first = k_cats[s_cat].first, last = first + k_cats[s_cat].n - 1;
        s_row = s_row >= last ? first : s_row + 1;
        InvalidateRect(s_win, NULL, FALSE);
    }
    if (pressed & XIP_DPAD_LEFT) change_value(-1);
    if (pressed & XIP_DPAD_RIGHT) change_value(1);
    if (pressed & XIP_A) change_value(1);
    if (pressed & XIP_B) show_panel(0);
    if (pressed & XIP_RIGHT_SHOULDER) {
        s_cat = (s_cat + 1) % NCAT;
        s_row = k_cats[s_cat].first;
        InvalidateRect(s_win, NULL, FALSE);
    }
    if (pressed & XIP_LEFT_SHOULDER) {
        s_cat = (s_cat + NCAT - 1) % NCAT;
        s_row = k_cats[s_cat].first;
        InvalidateRect(s_win, NULL, FALSE);
    }
}

/* The window is drawn off screen and put up in one go: while the rows change, a direct paint showed the sheet
 * being wiped. */
void paint(HDC dst)
{
    static HDC off;
    static HBITMAP off_bmp;
    static int off_w, off_h;
    if (!off || off_w != s_w || off_h != s_h) {
        if (off_bmp) DeleteObject(off_bmp);
        if (off) DeleteDC(off);
        HDC screen = GetDC(NULL);
        off = CreateCompatibleDC(screen);
        off_bmp = CreateCompatibleBitmap(screen, s_w, s_h);
        if (screen) ReleaseDC(NULL, screen);
        SelectObject(off, off_bmp);
        off_w = s_w;
        off_h = s_h;
    }
    paint_into(off);
    BitBlt(dst, 0, 0, s_w, s_h, off, 0, 0, SRCCOPY);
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
    /* The panel has the focus, so Alt+F4 arrives here: close the game as the key would have. */
    case WM_SYSKEYDOWN:
        if (w == VK_F4 && (GetKeyState(VK_MENU) & 0x8000)) {
            rsx_d3d12_backend_close_window();
            show_panel(0);
            return 0;
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((w & 0xFFF0) == SC_CLOSE) {
            rsx_d3d12_backend_close_window();
            show_panel(0);
            return 0;
        }
        return 0;
    case WM_KEYDOWN:
        switch (w) {
        case VK_ESCAPE: show_panel(0); return 0;
        /* F1 is the poll's (thread_main): handling it here too made one press close and open the panel again. */
        case VK_F11:   /* the panel has the focus: the game window never sees the key, so do what it does */
            rsx_d3d12_backend_toggle_fullscreen();
            show_panel(0);
            return 0;
        case VK_UP:
        case VK_DOWN: {
            const int d = w == VK_DOWN ? 1 : -1;
            const int first = k_cats[s_cat].first, last = first + k_cats[s_cat].n - 1;
            s_row += d;
            if (s_row < first) s_row = last;
            if (s_row > last) s_row = first;
            InvalidateRect(h, NULL, FALSE);
            return 0;
        }
        case VK_LEFT: change_value(-1); return 0;
        case VK_RIGHT: change_value(1); return 0;
        case VK_TAB: {
            const int dir = (GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1;
            s_cat = (s_cat + dir + NCAT) % NCAT;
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
            if (!(r.right > r.left) || x < r.left || x >= r.right || y < r.top || y >= r.bottom) continue;
            s_row = i;
            if (x < r.left + S(320)) { InvalidateRect(h, NULL, FALSE); return 0; }
            if (x < r.left + S(346)) { change_value(-1); return 0; }
            if (x >= r.right - S(BADGE_W + 30) - S(26) && x < r.right - S(BADGE_W + 30)) { change_value(1); return 0; }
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
    HINSTANCE inst = GetModuleHandleW(NULL);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"GOWASettingsOverlay";
    if (!RegisterClassExW(&wc)) return 0;

    s_k = 1.0f;
    s_w = S(DW);
    s_h = S(DH);
    s_win = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"Ajustes \u00B7 F1", WS_POPUP,
                            0, 0, s_w, s_h, NULL, NULL, inst, NULL);
    if (!s_win) return 0;

    s_cat = 0;
    s_row = 0;
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        static int f1_before, f11_before;
        const int f1 = (GetAsyncKeyState(VK_F1) & 0x8000) != 0;
        const int f11 = (GetAsyncKeyState(VK_F11) & 0x8000) != 0;
        if (!rsx_d3d12_backend_window_alive() && s_open) show_panel(0);
        if (f11 && !f11_before && s_open) show_panel(0);   /* F11 changes the window: the panel closes with it */
        if (f1 && !f1_before) show_panel(!s_open);
        f1_before = f1;
        f11_before = f11;
        pad_poll();
        Sleep(30);
    }
    return 0;
}

}  // namespace

extern "C" void gowa_ingsettings_toggle(void) { show_panel(!s_open); }

extern "C" int (*g_pad_capture_hook)(void);   /* cellPad.c: the pad at rest while the panel is open */
extern "C" void (*g_pad_report_hook)(int port, unsigned buttons);
static int pad_captured(void) { return s_open; }

extern "C" void gowa_ingsettings_start(void)
{
    static int started;
    if (started) return;
    started = 1;
    g_pad_capture_hook = pad_captured;
    g_pad_report_hook = pad_report;
    CreateThread(NULL, 0, thread_main, NULL, 0, NULL);
}

/* --panel-preview <fichero.bmp>: el panel a 1000x640 sin el juego, para revisar la estetica y los idiomas (como
 * --loading-preview). GOWA_LAUNCHER_LANGUAGE elige el idioma. */
extern "C" int gowa_ingsettings_preview(const char* path)
{
    i18n_init(NULL);
    s_k = 1.0f;
    s_w = DW;
    s_h = DH;
    s_back = NULL;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = DW;
    bi.bmiHeader.biHeight = -DH;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP bm = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bm) return 0;
    HDC dc = CreateCompatibleDC(NULL);
    HGDIOBJ old = SelectObject(dc, bm);
    paint_into(dc);
    SelectObject(dc, old);
    int ok = 0;
    FILE* f = fopen(path, "wb");
    if (f) {
        const int row = DW * 3, size = 54 + row * DH;
        unsigned char hd[54] = { 'B', 'M' };
        memcpy(hd + 2, &size, 4);
        const int off = 54, dib = 40, planes = 1, bpp = 24;
        memcpy(hd + 10, &off, 4);
        memcpy(hd + 14, &dib, 4);
        memcpy(hd + 18, &DW, 4);
        memcpy(hd + 22, &DH, 4);
        memcpy(hd + 26, &planes, 2);
        memcpy(hd + 28, &bpp, 2);
        fwrite(hd, 1, 54, f);
        const unsigned char* px = (const unsigned char*)bits;
        unsigned char* line = (unsigned char*)malloc((size_t)row);
        for (int y = line ? DH - 1 : -1; y >= 0; y--) {
            for (int x = 0; x < DW; x++) {
                const size_t o = ((size_t)y * DW + x) * 4;
                line[(size_t)x * 3] = px[o];
                line[(size_t)x * 3 + 1] = px[o + 1];
                line[(size_t)x * 3 + 2] = px[o + 2];
            }
            fwrite(line, 1, (size_t)row, f);
        }
        free(line);
        fclose(f);
        ok = 1;
    }
    DeleteDC(dc);
    DeleteObject(bm);
    return ok;
}

