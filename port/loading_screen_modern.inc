/* ---------------------------------------------------------------------------
 * The modern frame (F7): the precompile gate with the launcher's own look.
 * Charcoal gradient (or the player's cover art, when assets\launcher-bg.jpg is
 * there), Cinzel from the exe's resources, the Ascension palette, Spanish text.
 * Drawn at the window's resolution with GDI, so the serif is smooth instead of
 * the old 640x360 pixel canvas.
 * -----------------------------------------------------------------------*/

#include <objbase.h>
#include <wincodec.h>

static unsigned ls_rgb(unsigned c) { return RGB((c >> 16) & 255, (c >> 8) & 255, c & 255); }

/* --- fonts, Cinzel from app.rc (103) --------------------------------------- */
static wchar_t s_ls_fam[64] = L"Cinzel";
static int s_ls_fam_loaded;
static HFONT s_ls_xl, s_ls_l, s_ls_m, s_ls_b, s_ls_s, s_ls_sb;
static int s_ls_k;

static void ls_load_cinzel(void)
{
    if (s_ls_fam_loaded) return;
    s_ls_fam_loaded = 1;
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(103), MAKEINTRESOURCEW(10));
    if (!r) { wcscpy(s_ls_fam, L"Georgia"); return; }
    HGLOBAL g = LoadResource(NULL, r);
    const void* p = g ? LockResource(g) : NULL;
    const DWORD n = SizeofResource(NULL, r);
    DWORD count = 0;
    if (!p || !n || !AddFontMemResourceEx((PVOID)p, n, NULL, &count) || !count) wcscpy(s_ls_fam, L"Georgia");
}

static HFONT ls_mkfont(int px, int weight, const wchar_t* fam)
{
    return CreateFontW(-px, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, fam);
}

/* La fuente del texto corrido: la del launcher (Bahnschrift si esta); si no, Segoe UI. */
static const wchar_t* ls_body_font(void)
{
    static const wchar_t* fam;
    if (fam) return fam;
    fam = L"Segoe UI";
    HDC dc = GetDC(NULL);
    if (dc) {
        LOGFONTW lf = { 0 };
        lf.lfCharSet = DEFAULT_CHARSET;
        wcscpy(lf.lfFaceName, L"Bahnschrift");
        HFONT f = CreateFontIndirectW(&lf);
        if (f) {
            HGDIOBJ old = SelectObject(dc, f);
            wchar_t got[LF_FACESIZE] = { 0 };
            if (GetTextFaceW(dc, LF_FACESIZE, got) > 0 && _wcsicmp(got, L"Bahnschrift") == 0) fam = L"Bahnschrift";
            SelectObject(dc, old);
            DeleteObject(f);
        }
        ReleaseDC(NULL, dc);
    }
    return fam;
}

static void ls_fonts(float k)
{
    const int kk = (int)(k * 1000.0f + 0.5f);
    if (kk == s_ls_k && s_ls_xl) return;
    s_ls_k = kk;
    if (s_ls_xl) DeleteObject(s_ls_xl);
    if (s_ls_l) DeleteObject(s_ls_l);
    if (s_ls_m) DeleteObject(s_ls_m);
    if (s_ls_b) DeleteObject(s_ls_b);
    if (s_ls_s) DeleteObject(s_ls_s);
    if (s_ls_sb) DeleteObject(s_ls_sb);
    ls_load_cinzel();
    s_ls_xl = ls_mkfont((int)(60.0f * k), FW_BOLD, s_ls_fam);
    s_ls_l = ls_mkfont((int)(26.0f * k), FW_BOLD, s_ls_fam);
    s_ls_m = ls_mkfont((int)(20.0f * k), FW_SEMIBOLD, s_ls_fam);
    s_ls_b = ls_mkfont((int)(15.0f * k), FW_NORMAL, ls_body_font());
    s_ls_sb = ls_mkfont((int)(15.0f * k), FW_SEMIBOLD, ls_body_font());
    s_ls_s = ls_mkfont((int)(12.5f * k), FW_NORMAL, ls_body_font());
}

/* --- the cover art, if the player put it beside the package ---------------- */
static std::vector<unsigned char> s_ls_art;   /* 32bpp PBGRA, top-down */
static int s_ls_aw, s_ls_ah, s_ls_art_tried;

static void ls_art_load(void)
{
    if (s_ls_art_tried) return;
    s_ls_art_tried = 1;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    wchar_t dir[MAX_PATH];
    if (!GetModuleFileNameW(NULL, dir, MAX_PATH)) return;
    if (wchar_t* e = wcsrchr(dir, L'\\')) *e = 0;
    static const wchar_t* stems[3] = { L"\\assets\\", L"\\..\\..\\..\\assets\\", L"\\..\\assets\\" };
    static const wchar_t* files[2] = { L"launcher-bg.jpg", L"launcher-bg.png" };
    IWICImagingFactory* factory = NULL;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) || !factory)
        return;
    for (int b = 0; b < 3 && s_ls_art.empty(); b++)
        for (int i = 0; i < 2 && s_ls_art.empty(); i++) {
            wchar_t path[MAX_PATH];
            swprintf(path, MAX_PATH, L"%ls%ls%ls", dir, stems[b], files[i]);
            if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) continue;
            IWICBitmapDecoder* dec = NULL;
            IWICBitmapFrameDecode* fr = NULL;
            IWICFormatConverter* cv = NULL;
            if (SUCCEEDED(factory->CreateDecoderFromFilename(path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) &&
                SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(factory->CreateFormatConverter(&cv)) &&
                SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.0,
                                         WICBitmapPaletteTypeMedianCut))) {
                UINT w = 0, h = 0;
                if (SUCCEEDED(cv->GetSize(&w, &h)) && w && h && w < 8192 && h < 8192) {
                    std::vector<unsigned char> buf((size_t)w * h * 4);
                    const UINT stride = w * 4;
                    if (SUCCEEDED(cv->CopyPixels(NULL, stride, (UINT)buf.size(), buf.data()))) {
                        s_ls_art.swap(buf);
                        s_ls_aw = (int)w;
                        s_ls_ah = (int)h;
                    }
                }
            }
            if (cv) cv->Release();
            if (fr) fr->Release();
            if (dec) dec->Release();
        }
    factory->Release();
    if (s_ls_art.empty()) s_ls_aw = s_ls_ah = 0;
}

/* --- el wordmark del launcher (recurso 303), como el de la HOME ------------ */
static HDC s_ls_logodc;
static HBITMAP s_ls_logobm;
static int s_ls_lw, s_ls_lh, s_ls_logo_tried;

static void ls_logo_load(void)
{
    if (s_ls_logo_tried) return;
    s_ls_logo_tried = 1;
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(303), MAKEINTRESOURCEW(10));
    if (!r) return;
    HGLOBAL g = LoadResource(NULL, r);
    const void* bytes = g ? LockResource(g) : NULL;
    const DWORD n = SizeofResource(NULL, r);
    if (!bytes || !n) return;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, n);
    if (!mem) return;
    void* dst = GlobalLock(mem);
    if (!dst) { GlobalFree(mem); return; }
    memcpy(dst, bytes, n);
    GlobalUnlock(mem);
    IStream* st = NULL;
    IWICImagingFactory* factory = NULL;
    if (SUCCEEDED(CreateStreamOnHGlobal(mem, TRUE, &st)) && st &&
        SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) && factory) {
        IWICBitmapDecoder* dec = NULL;
        IWICBitmapFrameDecode* fr = NULL;
        IWICFormatConverter* cv = NULL;
        if (SUCCEEDED(factory->CreateDecoderFromStream(st, NULL, WICDecodeMetadataCacheOnDemand, &dec)) &&
            SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(factory->CreateFormatConverter(&cv)) &&
            SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.0,
                                     WICBitmapPaletteTypeMedianCut))) {
            UINT w = 0, h = 0;
            if (SUCCEEDED(cv->GetSize(&w, &h)) && w && h && w < 8192 && h < 8192) {
                std::vector<unsigned char> buf((size_t)w * h * 4);
                if (SUCCEEDED(cv->CopyPixels(NULL, w * 4, (UINT)buf.size(), buf.data()))) {
                    BITMAPINFO bi = {};
                    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
                    bi.bmiHeader.biWidth = (LONG)w;
                    bi.bmiHeader.biHeight = -(LONG)h;   /* top down */
                    bi.bmiHeader.biPlanes = 1;
                    bi.bmiHeader.biBitCount = 32;
                    bi.bmiHeader.biCompression = BI_RGB;
                    void* bits = NULL;
                    HBITMAP bm = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
                    if (bm && bits) {
                        memcpy(bits, buf.data(), buf.size());
                        s_ls_logobm = bm;
                        s_ls_lw = (int)w;
                        s_ls_lh = (int)h;
                        s_ls_logodc = CreateCompatibleDC(NULL);
                        if (s_ls_logodc) SelectObject(s_ls_logodc, bm);
                    } else if (bm) {
                        DeleteObject(bm);
                    }
                }
            }
        }
        if (cv) cv->Release();
        if (fr) fr->Release();
        if (dec) dec->Release();
        factory->Release();
    }
    if (st) st->Release();
}

/* --- the background, baked once per window size ---------------------------- */
static HDC s_ls_bgdc;
static HBITMAP s_ls_bgbm;
static void* s_ls_bgbits;
static int s_ls_bgw, s_ls_bgh;

static void ls_bg_release(void)
{
    if (s_ls_bgdc) { DeleteDC(s_ls_bgdc); s_ls_bgdc = NULL; }
    if (s_ls_bgbm) { DeleteObject(s_ls_bgbm); s_ls_bgbm = NULL; }
    s_ls_bgbits = NULL;
    s_ls_bgw = s_ls_bgh = 0;
}

static float ls_clamp01(float v) { return v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v; }

static void ls_bg_build(int w, int h)
{
    if (s_ls_bgdc && w == s_ls_bgw && h == s_ls_bgh) return;
    ls_bg_release();
    ls_art_load();
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;   /* top down */
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    s_ls_bgbm = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &s_ls_bgbits, NULL, 0);
    if (!s_ls_bgbm) return;
    s_ls_bgdc = CreateCompatibleDC(NULL);
    SelectObject(s_ls_bgdc, s_ls_bgbm);
    s_ls_bgw = w;
    s_ls_bgh = h;
    unsigned char* px = (unsigned char*)s_ls_bgbits;

    const int have_art = !s_ls_art.empty();
    for (int y = 0; y < h; y++) {
        const float u = (float)y / (float)(h > 1 ? h - 1 : 1);
        for (int x = 0; x < w; x++) {
            float r, g, b;
            if (have_art) {
                /* cover: fill the window, crop the spill */
                const float scale = std::max((float)w / (float)s_ls_aw, (float)h / (float)s_ls_ah);
                const float sw = (float)s_ls_aw * scale, sh = (float)s_ls_ah * scale;
                const float sx = ((float)x + 0.5f - ((float)w - sw) * 0.5f) / scale;
                const float sy = ((float)y + 0.5f - ((float)h - sh) * 0.5f) / scale;
                float fx = sx < 0.0f ? 0.0f : sx > (float)(s_ls_aw - 1) ? (float)(s_ls_aw - 1) : sx;
                float fy = sy < 0.0f ? 0.0f : sy > (float)(s_ls_ah - 1) ? (float)(s_ls_ah - 1) : sy;
                const int x0 = (int)fx, y0 = (int)fy;
                const int x1 = x0 + 1 < s_ls_aw ? x0 + 1 : x0, y1 = y0 + 1 < s_ls_ah ? y0 + 1 : y0;
                const float tx = fx - x0, ty = fy - y0;
                const unsigned char* p00 = s_ls_art.data() + ((size_t)y0 * s_ls_aw + x0) * 4;
                const unsigned char* p10 = s_ls_art.data() + ((size_t)y0 * s_ls_aw + x1) * 4;
                const unsigned char* p01 = s_ls_art.data() + ((size_t)y1 * s_ls_aw + x0) * 4;
                const unsigned char* p11 = s_ls_art.data() + ((size_t)y1 * s_ls_aw + x1) * 4;
                const float a = ((1 - tx) * (1 - ty) * p00[3] + tx * (1 - ty) * p10[3] + (1 - tx) * ty * p01[3] +
                                 tx * ty * p11[3]) / 255.0f;
                b = ((1 - tx) * (1 - ty) * p00[0] + tx * (1 - ty) * p10[0] + (1 - tx) * ty * p01[0] + tx * ty * p11[0]);
                g = ((1 - tx) * (1 - ty) * p00[1] + tx * (1 - ty) * p10[1] + (1 - tx) * ty * p01[1] + tx * ty * p11[1]);
                r = ((1 - tx) * (1 - ty) * p00[2] + tx * (1 - ty) * p10[2] + (1 - tx) * ty * p01[2] + tx * ty * p11[2]);
                /* the art is premultiplied: put it over the charcoal */
                r += 13.0f * (1 - a);
                g += 15.0f * (1 - a);
                b += 18.0f * (1 - a);
                /* wash, top fade, right fade, bottom scrim: the UI reads over any art */
                float mult = 1.0f - 0.16f;
                mult *= 1.0f - 0.35f * ls_clamp01((170.0f - (float)y) / 170.0f);
                mult *= 1.0f - 0.40f * ls_clamp01(((float)x - ((float)w - 720.0f)) / 720.0f);
                const float scrim = 0.85f * ls_clamp01((u - 0.42f) / 0.58f);
                r *= mult * (1 - scrim);
                g *= mult * (1 - scrim);
                b *= mult * (1 - scrim);
                /* el calor del launcher (P5), en el arte que queda a la vista: la tarjeta tapa la franja baja */
                {
                    const float gx1 = ((float)x / (float)w - 0.86f) / 0.40f;
                    const float gy1 = ((float)y / (float)h - 0.40f) / 0.40f;
                    const float g1 = ls_clamp01(1.0f - (gx1 * gx1 + gy1 * gy1));
                    const float gx2 = ((float)x / (float)w - 0.95f) / 0.22f;
                    const float gy2 = ((float)y / (float)h - 0.56f) / 0.22f;
                    const float g2 = ls_clamp01(1.0f - (gx2 * gx2 + gy2 * gy2));
                    r += 235.0f * 0.30f * g1 + 242.0f * 0.16f * g2;
                    g += 83.0f * 0.30f * g1 + 169.0f * 0.16f * g2;
                    b += 30.0f * 0.30f * g1 + 59.0f * 0.16f * g2;
                }
            } else {
                /* charcoal to deep crimson, a soft warm glow low on the right */
                const float t = u;
                if (t < 0.55f) {
                    const float v = t / 0.55f;
                    r = 13 + (20 - 13) * v; g = 15 + 16 * v; b = 18 + 20 * v;
                } else {
                    const float v = (t - 0.55f) / 0.45f;
                    r = 20 + (58 - 20) * v; g = 16 + 2 * v; b = 20 - 4 * v;
                }
                const float dx = ((float)x / w - 0.78f) * 1.4f, dy = ((float)y / h - 0.86f);
                const float glow = ls_clamp01(1.0f - (dx * dx + dy * dy) * 2.2f);
                r += 70.0f * glow; g += 34.0f * glow; b += 18.0f * glow;
            }
            const size_t o = ((size_t)y * w + x) * 4;
            px[o + 0] = (unsigned char)(b < 0 ? 0 : b > 255 ? 255 : b);
            px[o + 1] = (unsigned char)(g < 0 ? 0 : g > 255 ? 255 : g);
            px[o + 2] = (unsigned char)(r < 0 ? 0 : r > 255 ? 255 : r);
            px[o + 3] = 255;
        }
    }
    /* still embers, as the launcher's fallback has */
    for (int i = 0; i < 260; i++) {
        unsigned hsh = (unsigned)(i * 2654435761u);
        const int x = (int)(hsh % (unsigned)w);
        hsh = (unsigned)(i * 40503u + 7u) * 2246822519u;
        const int y = (int)(hsh % (unsigned)h);
        const float a = 0.10f + 0.35f * (float)((i * 53) % 100) / 100.0f;
        const size_t o = ((size_t)y * w + x) * 4;
        px[o + 0] = (unsigned char)(px[o + 0] * (1 - a) + 0x29 * a);
        px[o + 1] = (unsigned char)(px[o + 1] * (1 - a) + 0xA9 * a);
        px[o + 2] = (unsigned char)(px[o + 2] * (1 - a) + 0xF2 * a);
    }
}

/* --- text and shapes -------------------------------------------------------- */
static int ls_text_w(HDC dc, HFONT f, const wchar_t* s)
{
    HGDIOBJ old = SelectObject(dc, f);
    SIZE sz = {};
    GetTextExtentPoint32W(dc, s, (int)wcslen(s), &sz);
    SelectObject(dc, old);
    return sz.cx;
}

static void ls_text(HDC dc, int x, int y, HFONT f, unsigned color, const wchar_t* s)
{
    HGDIOBJ old = SelectObject(dc, f);
    SetTextColor(dc, (COLORREF)ls_rgb(color));
    SetBkMode(dc, TRANSPARENT);
    TextOutW(dc, x, y, s, (int)wcslen(s));
    SelectObject(dc, old);
}

static void ls_text_c(HDC dc, int cx, int y, HFONT f, unsigned color, const wchar_t* s)
{
    ls_text(dc, cx - ls_text_w(dc, f, s) / 2, y, f, color, s);
}

static void ls_text_r(HDC dc, int rx, int y, HFONT f, unsigned color, const wchar_t* s)
{
    ls_text(dc, rx - ls_text_w(dc, f, s), y, f, color, s);
}

/* The height that text of a font takes: the brand block is centred on the monogram with it. */
static int ls_text_h(HDC dc, HFONT f, const wchar_t* s)
{
    HGDIOBJ old = SelectObject(dc, f);
    SIZE sz = { 0, 0 };
    GetTextExtentPoint32W(dc, s, (int)wcslen(s), &sz);
    SelectObject(dc, old);
    return sz.cy;
}

static void ls_rect(HDC dc, int x0, int y0, int x1, int y1, unsigned c)
{
    RECT r = { x0, y0, x1, y1 };
    HBRUSH b = CreateSolidBrush((COLORREF)ls_rgb(c));
    FillRect(dc, &r, b);
    DeleteObject(b);
}

static void ls_frame(HDC dc, int x0, int y0, int x1, int y1, unsigned c, int t)
{
    ls_rect(dc, x0, y0, x1, y0 + t, c);
    ls_rect(dc, x0, y1 - t, x1, y1, c);
    ls_rect(dc, x0, y0, x0 + t, y1, c);
    ls_rect(dc, x1 - t, y0, x1, y1, c);
}

/* Un bloque con esquinas redondeadas: GDI no las dibuja, pero el camino si (StrokeAndFillPath). */
static void ls_round_block(HDC dc, int x0, int y0, int x1, int y1, int r, unsigned fillc, unsigned linec, int t)
{
    const int m = ((x1 - x0) < (y1 - y0) ? (x1 - x0) : (y1 - y0)) / 2;
    if (r > m) r = m;
    if (r < 0) r = 0;
    HBRUSH b = fillc ? CreateSolidBrush((COLORREF)ls_rgb(fillc)) : (HBRUSH)GetStockObject(NULL_BRUSH);
    HPEN p = linec ? CreatePen(PS_SOLID, t < 1 ? 1 : t, (COLORREF)ls_rgb(linec)) : (HPEN)GetStockObject(NULL_PEN);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    BeginPath(dc);
    RoundRect(dc, x0, y0, x1, y1, r * 2, r * 2);
    EndPath(dc);
    StrokeAndFillPath(dc);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    if (fillc) DeleteObject(b);
    if (linec) DeleteObject(p);
}

static void ls_hline(HDC dc, int x0, int x1, int y, unsigned c, int t)
{
    ls_rect(dc, x0, y, x1, y + t, c);
}

/* --- the frame -------------------------------------------------------------- */
static void ls_widen(const char* s, wchar_t* out, int n)
{
    if (!s || !*s) { out[0] = 0; return; }
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, n);
    out[n - 1] = 0;
}

void ls_draw_modern(HDC dc, int w, int h, const Progress& p, ULONGLONG t)
{
    /* La portada del launcher detras; la tarjeta y los textos van encima. */
    ls_bg_draw(dc, w, h);
    if (w <= 0 || h <= 0) return;
    ls_fonts((float)w / 1280.0f < (float)h / 720.0f ? (float)w / 1280.0f : (float)h / 720.0f);
    /* El fondo ya lo pinta ls_bg_draw (la portada del exe, o negro si faltara): aqui no se repinta encima. */

    const float k = (float)w / 1280.0f < (float)h / 720.0f ? (float)w / 1280.0f : (float)h / 720.0f;
    const int ox = (w - (int)(1280.0f * k)) / 2, oy = (h - (int)(720.0f * k)) / 2;
    const int X = (int)(1280.0f * k), Y = (int)(720.0f * k);
    (void)X; (void)Y;
    const unsigned cream = 0xEAE6DF, bone = 0xEDE7E1, muted = 0x8C929A, dim = 0x7D838B;
    const unsigned gold = 0xD97724, gold_hi = 0xF2A93B, blood = 0x9E1B1E, red = 0xD94A46;
    const int blink = (int)((t / 380) & 1);

    /* monogram */
    {
        const int bx = ox + (int)(48 * k), by = oy + (int)(40 * k), bs = (int)(58 * k);
        ls_round_block(dc, bx, by, bx + bs, by + bs, (int)std::max(3.0f, 4.0f * k), 0x141A20, gold,
                       (int)std::max(1.0f, 2.0f * k));
        ls_text_c(dc, bx + bs / 2, by + (bs - ls_text_h(dc, s_ls_m, L"Gc")) / 2, s_ls_m, red, L"Gc");
    }

    /* the wordmark beside the monogram: the launcher's own image (303), its two lines centred on the box */
    {
        const int x = ox + (int)(120 * k);
        const int hs = ls_text_h(dc, s_ls_s, L"G");
        const int gap = (int)(6 * k), bs = (int)(58 * k);
        ls_logo_load();
        if (s_ls_logodc && s_ls_lw > 0 && s_ls_lh > 0) {
            const int lh = (int)(32 * k);
            const int lw = (int)((float)lh * (float)s_ls_lw / (float)s_ls_lh);
            const int top = oy + (int)(40 * k) + (bs - (lh + gap + hs)) / 2;
            BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
            AlphaBlend(dc, x, top, lw, lh, s_ls_logodc, 0, 0, s_ls_lw, s_ls_lh, bf);
            ls_text(dc, x, top + lh + gap, s_ls_s, muted, L"GOD OF WAR: ASCENSION   \x00B7   BCUS98232");
        } else {
            wchar_t a[8] = L"GOWA", b[8] = L"-cMc";
            const int hw = ls_text_h(dc, s_ls_l, L"GOWA");
            const int top = oy + (int)(40 * k) + (bs - (hw + gap + hs)) / 2;
            ls_text(dc, x, top, s_ls_l, bone, a);
            ls_text(dc, x + ls_text_w(dc, s_ls_l, a), top, s_ls_l, red, b);
            ls_text(dc, x, top + hw + gap, s_ls_s, muted, L"GOD OF WAR: ASCENSION   \x00B7   BCUS98232");
        }
    }

    /* the phase */
    wchar_t title[96], line[192], hint[192], right[96], pct[24], foot[192];
    title[0] = line[0] = hint[0] = right[0] = foot[0] = pct[0] = 0;
    double frac = 0.0;
    unsigned title_c = gold_hi;
    wchar_t wname[128];
    ls_widen(p.name, wname, 128);
    /* Los textos van por i18n (claves load.*), en el idioma del launcher: ingles la primera vez. */
    switch (p.phase) {
    case PH_START:
        wcscpy(title, i18n_tr(p.pixel ? L"load.pixel_shaders" : L"load.getting_ready",
                              p.pixel ? L"Pixel shaders" : L"Getting ready"));
        wcscpy(hint, i18n_tr(L"load.hint_start", L"The game starts by itself when this finishes."));
        break;
    case PH_READ:
        wcscpy(title, i18n_tr(L"load.reading", L"Reading the game's files"));
        frac = p.n ? (double)(p.a ? p.a - 1 : 0) / p.n : 0.0;
        if (wname[0]) swprintf(line, 192, i18n_tr(L"load.archive", L"Archive %u of %u: %.40s"), p.a, p.n, wname);
        else swprintf(line, 192, i18n_tr(L"load.archive_short", L"%u of %u"), p.a, p.n);
        wcscpy(hint, i18n_tr(L"load.foot_once", L"Once for each version. The game starts by itself."));
        break;
    case PH_BUILD: {
        wcscpy(title, i18n_tr(p.pixel ? L"load.building_pixel" : L"load.building",
                              p.pixel ? L"Building pixel shaders" : L"Building shaders"));
        frac = p.total ? (double)p.done / p.total : 0.0;
        {
            wchar_t noun[32];
            wcscpy(noun, i18n_tr(p.pixel ? L"load.noun_programs" : L"load.noun_shaders",
                                 p.pixel ? L"programs" : L"shaders"));
            if (p.total) swprintf(line, 192, i18n_tr(L"load.progress", L"%u of %u %s"), p.done, p.total, noun);
            else swprintf(line, 192, i18n_tr(L"load.found", L"%u %s programs found"), p.found,
                          i18n_tr(p.pixel ? L"load.noun_fragment" : L"load.noun_vertex",
                                  p.pixel ? L"fragment" : L"vertex"));
        }
        const double ms = (double)(GetTickCount64() - p.t_build);
        if (p.done >= 50 && p.done < p.total && ms > 3000.0) {
            const double left_s = ms / p.done * (p.total - p.done) / 1000.0;
            if (left_s < 60.0) wcscpy(right, i18n_tr(L"load.less_minute", L"Less than a minute left"));
            else swprintf(right, 96, i18n_tr(L"load.about_min", L"About %d min left"), (int)(left_s / 60.0 + 0.999));
        }
        wcscpy(hint, i18n_tr(L"load.hint_build", L"Compiled once per version. The game starts by itself."));
        break;
    }
    case PH_DONE:
        wcscpy(title, i18n_tr(L"load.ready", L"Shaders ready"));
        frac = 1.0;
        wcscpy(line, i18n_tr(L"load.starting", L"Starting the game%s"));
        if (blink) wcscat(line, L"...");
        wcscpy(hint, i18n_tr(L"load.hint_done", L"A moment: the game opens its own window."));
        break;
    case PH_ERROR:
        wcscpy(title, i18n_tr(L"load.error", L"Shaders not built"));
        title_c = 0xFF6A4A;
        frac = p.total ? (double)p.done / p.total : 0.0;
        {
            wchar_t w[160];
            ls_widen(p.why[0] ? p.why : "", w, 160);
            if (w[0]) swprintf(line, 192, L"%ls", w);
            else wcscpy(line, i18n_tr(L"load.stopped", L"The build stopped"));
        }
        wcscpy(hint, i18n_tr(L"load.error_foot", L"The game starts all the same. The next start tries again."));
        break;
    }
    if (!wcscmp(title, L"")) wcscpy(title, i18n_tr(L"load.getting_ready", L"Getting ready"));
    if (p.phase == PH_READ || p.phase == PH_BUILD || p.phase == PH_DONE)
        swprintf(pct, 24, L"%d%%", (int)(frac * 100.0 + 1e-9));

    /* El titulo grande iba aqui a y=740, fuera del marco de 720: nunca se vio. Va solo dentro de la tarjeta. */

    /* the panel: title inside it, then the archive, the bar and the hints */
    const int px0 = ox + (int)(140 * k), px1 = ox + (int)(1140 * k);
    const int py0 = oy + (int)(452 * k), py1 = oy + (int)(656 * k);
    ls_round_block(dc, px0, py0, px1, py1, (int)std::max(4.0f, 6.0f * k), 0x141A20, gold,
                   (int)std::max(1.0f, 2.0f * k));
    ls_hline(dc, px0 + 2, px1 - 2, py0 + (int)(58 * k), 0x2A3038, (int)std::max(1.0f, 1.0f * k));
    ls_text(dc, px0 + (int)(20 * k), py0 + (int)(14 * k), s_ls_l, title_c, title);
    if (pct[0]) ls_text_r(dc, px1 - (int)(20 * k), py0 + (int)(16 * k), s_ls_m, gold_hi, pct);

    /* the line of what is being read / built */
    ls_text(dc, px0 + (int)(20 * k), py0 + (int)(68 * k), s_ls_b, cream, line);
    /* the bar */
    {
        const int bx0 = px0 + (int)(20 * k), bx1 = px1 - (int)(20 * k);
        const int by0 = py0 + (int)(100 * k), by1 = py0 + (int)(126 * k);
        const int rad = (int)std::max(2.0f, 4.0f * k);
        ls_round_block(dc, bx0, by0, bx1, by1, rad, 0x0B0F13, 0x2E3842, (int)std::max(1.0f, 1.0f * k));
        const int fill = (int)((bx1 - bx0 - 4) * frac + 0.5);
        if (fill > 0) {
            const int fy0 = by0 + 2, fy1 = by1 - 2;
            /* la parte construida, recortada a las esquinas de la barra */
            HRGN rgn = CreateRoundRectRgn(bx0 + 2, by0 + 2, bx0 + 3 + fill, by1 - 1, rad * 2, rad * 2);
            if (rgn) SelectClipRgn(dc, rgn);
            /* crimson to amber along the built part */
            for (int x = 0; x < fill; x++) {
                const float u = fill > 1 ? (float)x / (fill - 1) : 1.0f;
                const int r = (int)(0x9E + (0xD9 - 0x9E) * u);
                const int g = (int)(0x1B + (0x77 - 0x1B) * u);
                const int bb = (int)(0x1E + (0x24 - 0x1E) * u);
                ls_rect(dc, bx0 + 2 + x, fy0, bx0 + 3 + x, fy1, ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)bb);
            }
            ls_rect(dc, bx0 + 2, fy0, bx0 + 2 + fill, fy0 + (int)std::max(1.0f, 1.0f * k), 0xB52326);
            if (rgn) { SelectClipRgn(dc, NULL); DeleteObject(rgn); }
        }
    }
    /* hint and right column */
    {
        const int hy = py0 + (int)(138 * k);
        ls_text(dc, px0 + (int)(20 * k), hy, s_ls_s, dim, hint);
        if (right[0]) ls_text_r(dc, px1 - (int)(20 * k), hy, s_ls_s, muted, right);
        swprintf(foot, 192, L"port: cMc-OmniPort");
        ls_text_r(dc, px1 - (int)(20 * k), py1 - (int)(26 * k), s_ls_s, dim, foot);
    }

    /* a thin amber line over the whole frame, as the launcher's chrome */
    ls_hline(dc, 0, w, 0, 0x2A3038, 1);
}

/* --loading-preview: the modern frame at 1280x720, as a BMP */
static int ls_write_bmp(const char* path, int w, int h, const void* bits)
{
    FILE* f = fopen(path, "wb");
    if (!f) return 0;
    const int row = w * 3, size = 54 + row * h;
    uint8_t hd[54] = { 'B', 'M' };
    memcpy(hd + 2, &size, 4);
    const int off = 54, dib = 40, planes = 1, bpp = 24;
    memcpy(hd + 10, &off, 4);
    memcpy(hd + 14, &dib, 4);
    memcpy(hd + 18, &w, 4);
    memcpy(hd + 22, &h, 4);
    memcpy(hd + 26, &planes, 2);
    memcpy(hd + 28, &bpp, 2);
    fwrite(hd, 1, 54, f);
    const unsigned char* px = (const unsigned char*)bits;
    std::vector<uint8_t> line((size_t)row);
    for (int y = h - 1; y >= 0; y--) {
        for (int x = 0; x < w; x++) {
            const size_t o = ((size_t)y * w + x) * 4;
            line[(size_t)x * 3] = px[o];
            line[(size_t)x * 3 + 1] = px[o + 1];
            line[(size_t)x * 3 + 2] = px[o + 2];
        }
        fwrite(line.data(), 1, line.size(), f);
    }
    fclose(f);
    return 1;
}

int ls_preview_modern(const char* path, const Progress& p, ULONGLONG t)
{
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    const int w = 1280, h = 720;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP bm = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bm) return 0;
    HDC dc = CreateCompatibleDC(NULL);
    SelectObject(dc, bm);
    ls_draw_modern(dc, w, h, p, t);
    const int ok = ls_write_bmp(path, w, h, bits);
    DeleteDC(dc);
    DeleteObject(bm);
    return ok;
}
