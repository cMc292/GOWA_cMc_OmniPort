/*
 * ps3recomp -- XeSS over the picture: see rsx_xess.h.
 *
 * The SDK is at _src/xess. libxess.dll is loaded at runtime from beside the executable (or from PATH), so a build
 * without it still runs and only says so.
 */
#include "rsx_xess.h"

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../../../_src/xess/inc/xess/xess.h"
#include "../../../_src/xess/inc/xess/xess_d3d12.h"

typedef xess_result_t (*create_ctx_fn)(ID3D12Device*, xess_context_handle_t*);
typedef xess_result_t (*init_fn)(xess_context_handle_t, const xess_d3d12_init_params_t*);
typedef xess_result_t (*exec_fn)(xess_context_handle_t, ID3D12GraphicsCommandList*, const xess_d3d12_execute_params_t*);
typedef xess_result_t (*destroy_fn)(xess_context_handle_t);
typedef xess_result_t (*input_res_fn)(xess_context_handle_t, const xess_2d_t*, xess_quality_settings_t, xess_2d_t*);
typedef xess_result_t (*version_fn)(xess_version_t*);

static struct {
    HMODULE dll;
    create_ctx_fn create;
    init_fn init;
    input_res_fn input_res;
    exec_fn execute;
    destroy_fn destroy;
    version_fn version;
    int tried;
    xess_context_handle_t ctx;
    unsigned out_w, out_h, in_w, in_h;
    int want;   /* the preset asked for: the context follows it even when the sizes do not change */
    ID3D12PipelineLibrary* lib;   /* the PSO cache handed to xessD3D12Init, loaded and saved beside the exe */
    int saved;                    /* the cache was written after the first frame compiled its shaders */
} s_x;

/* The directory the exe is in: libxess.dll and the PSO cache live beside it. */
static char s_dir[MAX_PATH];

static void load(void)
{
    if (s_x.tried) return;
    s_x.tried = 1;
    char path[MAX_PATH];
    if (GetModuleFileNameA(nullptr, path, MAX_PATH)) {
        char* s = strrchr(path, '\\');
        if (s) {
            *s = 0;
            snprintf(s_dir, sizeof s_dir, "%s", path);
            snprintf(path + strlen(path), (size_t)(MAX_PATH - (int)strlen(path)), "\\libxess.dll");
            s_x.dll = LoadLibraryA(path);
        }
    }
    if (!s_x.dll) s_x.dll = LoadLibraryA("libxess.dll");
    if (!s_x.dll) {
        printf("[xess] libxess.dll not beside the exe or on PATH%c", 10);
        return;
    }
    s_x.create = reinterpret_cast<create_ctx_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessD3D12CreateContext")));
    s_x.init = reinterpret_cast<init_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessD3D12Init")));
    s_x.execute = reinterpret_cast<exec_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessD3D12Execute")));
    s_x.destroy = reinterpret_cast<destroy_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessDestroyContext")));
    s_x.input_res = reinterpret_cast<input_res_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessGetInputResolution")));
    s_x.version = reinterpret_cast<version_fn>(reinterpret_cast<void*>(GetProcAddress(s_x.dll, "xessGetVersion")));
    if (!s_x.create || !s_x.init || !s_x.execute) {
        printf("[xess] libxess.dll has no D3D12 API%c", 10);
        s_x.create = nullptr;
    }
}

int rsx_xess_available(void)
{
    load();
    return s_x.create != 0;
}

/* ---- XeSS frame generation (XeSS-FG, libxess_fg / xefg_swapchain): a probe, not an integration ----
 * The SDK here has it (_src/xess/inc/xess_fg, _src/xess/bin/libxess_fg.dll and libxell.dll), and Intel's guide allows
 * it on non-Intel GPUs with Shader Model 6.4 at most ONE generated frame -- an RX 6900 XT qualifies. It wraps the swap
 * chain itself, which FSR 3's generation also does: the two cannot both own it. So this only asks the library for its
 * version and whether a context can be made on this device; nothing is wrapped and nothing else changes. */
int rsx_xess_fg_probe(void* device)
{
    static int done, verdict = -1;
    if (done) return verdict;
    done = 1;
    char path[MAX_PATH];
    HMODULE m = NULL;
    if (GetModuleFileNameA(nullptr, path, MAX_PATH)) {
        char* s = strrchr(path, '\\');
        if (s) {
            *s = 0;
            snprintf(path + strlen(path), sizeof path - strlen(path), "\\..\\_src\\xess\\bin\\libxess_fg.dll");
            m = LoadLibraryA(path);
        }
    }
    if (!m) m = LoadLibraryA("libxess_fg.dll");
    if (!m) {
        printf("[xess-fg] libxess_fg.dll neither beside the exe nor in _src\\xess\\bin: no frame generation%c", 10);
        return verdict = 0;
    }
    struct ver { uint16_t major, minor, patch, reserved; } v = { 0, 0, 0, 0 };
    typedef int (*ver_fn)(void*);
    typedef int (*ctx_fn)(ID3D12Device*, void**);
    typedef int (*destroy_fn)(void*);
    ver_fn vf = (ver_fn)(void*)GetProcAddress(m, "xefgSwapChainGetVersion");
    ctx_fn cf = (ctx_fn)(void*)GetProcAddress(m, "xefgSwapChainD3D12CreateContext");
    destroy_fn df = (destroy_fn)(void*)GetProcAddress(m, "xefgSwapChainDestroy");
    if (vf && vf(&v) == 0) printf("[xess-fg] libxess_fg %u.%u.%u%c", v.major, v.minor, v.patch, 10);
    if (cf && device) {
        void* h = NULL;
        const int r = cf((ID3D12Device*)device, &h);
        printf("[xess-fg] a context on this GPU (AMD included, one generated frame): %s (%d)%c",
               r == 0 ? "yes" : "no", r, 10);
        if (r == 0 && h && df) df(h);
        verdict = r == 0 ? 1 : 0;
    }
    return verdict;
}

void rsx_xess_destroy(void)
{
    if (s_x.ctx && s_x.destroy) s_x.destroy(s_x.ctx);
    s_x.ctx = 0;
    s_x.out_w = s_x.out_h = s_x.in_w = s_x.in_h = 0;
    /* The library holds the PSOs the context used: released only after the context is gone. */
    if (s_x.lib) { s_x.lib->Release(); s_x.lib = NULL; }
    s_x.saved = 0;
}

/* The PSO cache, saved beside the exe: xessD3D12Init compiles its shaders once and the blob makes the next launch
 * and the next preset skip that. The blob is driver/device specific, so it is small and simply re-made when it does
 * not match. */
static void* pso_load(SIZE_T* n)
{
    *n = 0;
    if (!s_dir[0]) return NULL;
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\xess_pso_cache.bin", s_dir);
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return NULL;
    LARGE_INTEGER li;
    if (!GetFileSizeEx(h, &li) || li.QuadPart <= 0) { CloseHandle(h); return NULL; }
    void* b = malloc((size_t)li.QuadPart);
    if (!b) { CloseHandle(h); return NULL; }
    DWORD rd = 0;
    if (!ReadFile(h, b, (DWORD)li.QuadPart, &rd, NULL) || rd != (DWORD)li.QuadPart) { free(b); b = NULL; }
    CloseHandle(h);
    *n = (SIZE_T)rd;
    return b;
}

static void pso_save(const void* b, SIZE_T n)
{
    if (!s_dir[0] || !b || !n) return;
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\xess_pso_cache.bin", s_dir);
    HANDLE h = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD wr = 0;
    WriteFile(h, b, (DWORD)n, &wr, NULL);
    CloseHandle(h);
}

/* The preset whose input resolution is the one the port renders at. XeSS takes the input size from the preset,
 * not from what the caller says it has: a preset that expects another size samples a corner of the picture and
 * gives back a zoomed, soft one. */
static const char* quality_name(xess_quality_settings_t q)
{
    switch (q) {
    case XESS_QUALITY_SETTING_ULTRA_PERFORMANCE: return "Ultra Performance";
    case XESS_QUALITY_SETTING_PERFORMANCE:       return "Performance";
    case XESS_QUALITY_SETTING_BALANCED:          return "Balanced";
    case XESS_QUALITY_SETTING_QUALITY:           return "Quality";
    case XESS_QUALITY_SETTING_ULTRA_QUALITY:     return "Ultra Quality";
    case XESS_QUALITY_SETTING_ULTRA_QUALITY_PLUS:return "Ultra Quality Plus";
    case XESS_QUALITY_SETTING_AA:                return "Native AA";
    default:                                     return "?";
    }
}

static int preset_input(xess_context_handle_t ctx, xess_quality_settings_t q, unsigned out_w, unsigned out_h,
                        unsigned* in_w, unsigned* in_h)
{
    if (!s_x.input_res) return 0;
    const xess_2d_t out = { out_w, out_h };
    xess_2d_t got = { 0, 0 };
    if (s_x.input_res(ctx, &out, q, &got) != XESS_RESULT_SUCCESS) return 0;
    if (in_w) *in_w = got.x;
    if (in_h) *in_h = got.y;
    return 1;
}

static xess_quality_settings_t quality_for(xess_context_handle_t ctx, unsigned out_w, unsigned out_h, unsigned in_w,
                                           unsigned in_h, int want)
{
    static const xess_quality_settings_t q[] = {
        XESS_QUALITY_SETTING_ULTRA_QUALITY,      XESS_QUALITY_SETTING_QUALITY,
        XESS_QUALITY_SETTING_BALANCED,           XESS_QUALITY_SETTING_PERFORMANCE,
        XESS_QUALITY_SETTING_ULTRA_PERFORMANCE,
    };
    if (want) {
        unsigned gx = 0, gy = 0;
        if (preset_input(ctx, (xess_quality_settings_t)want, out_w, out_h, &gx, &gy) && gx == in_w && gy == in_h)
            return (xess_quality_settings_t)want;
        printf("[xess] xess_quality preset %s takes %ux%u but this renders %ux%u: replaced with the one that matches%c",
               quality_name((xess_quality_settings_t)want), gx, gy, in_w, in_h, 10);
    }
    xess_quality_settings_t best = XESS_QUALITY_SETTING_QUALITY;
    long best_d = -1;
    for (unsigned i = 0; s_x.input_res && i < sizeof q / sizeof q[0]; i++) {
        const xess_2d_t out = { out_w, out_h };
        xess_2d_t got = { 0, 0 };
        if (s_x.input_res(ctx, &out, q[i], &got) != XESS_RESULT_SUCCESS) continue;
        const long d = labs((long)got.x - (long)in_w) + labs((long)got.y - (long)in_h);
        if (best_d < 0 || d < best_d) {
            best_d = d;
            best = q[i];
            if (d == 0) break;
        }
    }
    if (!s_x.input_res) {
        const float r = in_w ? (float)out_w / (float)in_w : 0.0f;
        if (r >= 1.6f) best = r < 1.9f ? XESS_QUALITY_SETTING_BALANCED
                          : r < 2.5f ? XESS_QUALITY_SETTING_PERFORMANCE
                                     : XESS_QUALITY_SETTING_ULTRA_PERFORMANCE;
    }
    return best;
}

int rsx_xess_preset_input(void* device, unsigned out_w, unsigned out_h, int preset, unsigned* in_w, unsigned* in_h)
{
    load();
    if (!s_x.create || !device || !out_w || !out_h || !preset) return 0;
    /* A context of its own unless one is already up at this output: ask what the preset wants, then let it go. */
    int own = 0;
    xess_context_handle_t ctx = s_x.ctx;
    if (!ctx || s_x.out_w != out_w || s_x.out_h != out_h) {
        if (s_x.create((ID3D12Device*)device, &ctx) != XESS_RESULT_SUCCESS) return 0;
        own = 1;
    }
    const int ok = preset_input(ctx, (xess_quality_settings_t)preset, out_w, out_h, in_w, in_h);
    if (own && s_x.destroy) s_x.destroy(ctx);
    return ok;
}

int rsx_xess_init(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int want_quality)
{
    load();
    if (!s_x.create || !device || !out_w || !out_h) return 0;
    /* The preset is part of what the context is: another quality setting with the same sizes is another context
     * (it used to be taken as "already there", and the setting changed nothing until a resize). */
    if (s_x.ctx && s_x.out_w == out_w && s_x.out_h == out_h && s_x.in_w == in_w && s_x.in_h == in_h &&
        s_x.want == want_quality) return 1;
    if (s_x.ctx) rsx_xess_destroy();
    xess_context_handle_t ctx = 0;
    xess_result_t r = s_x.create((ID3D12Device*)device, &ctx);
    if (r != XESS_RESULT_SUCCESS) {
        printf("[xess] xessD3D12CreateContext: %d%c", (int)r, 10);
        return 0;
    }
    /* A pipeline library, loaded from the blob beside the exe, so the shaders XeSS compiles at init are done once.
     * Without the device's CreatePipelineLibrary (very old runtimes) the cache is simply skipped. */
    SIZE_T blen = 0;
    void* blob = pso_load(&blen);
    if (blen) printf("[xess] PSO cache loaded: %u bytes%c", (unsigned)blen, 10);
    ID3D12Device1* dev1 = NULL;
    if (SUCCEEDED(((ID3D12Device*)device)->QueryInterface(IID_PPV_ARGS(&dev1))) && dev1) {
        dev1->CreatePipelineLibrary(blob, blen, IID_PPV_ARGS(&s_x.lib));
        dev1->Release();
    }
    free(blob);
    xess_d3d12_init_params_t p;
    memset(&p, 0, sizeof p);
    p.outputResolution.x = (uint32_t)out_w;
    p.outputResolution.y = (uint32_t)out_h;
    p.qualitySetting = quality_for(ctx, out_w, out_h, in_w, in_h, want_quality);
    /* The picture is the title's own: tone mapped, display encoded, 8 bits. LDR_INPUT_COLOR keeps XeSS from
     * tonemapping it again (which doubled the colours); velocity is in pixels; depth as it comes. */
    p.initFlags = XESS_INIT_FLAG_LDR_INPUT_COLOR;
    p.creationNodeMask = 1;
    p.visibleNodeMask = 1;
    p.pPipelineLibrary = s_x.lib;   /* the PSO cache, if the device gave us one */
    r = s_x.init(ctx, &p);
    if (r != XESS_RESULT_SUCCESS) {
        printf("[xess] xessD3D12Init: %d%c", (int)r, 10);
        if (s_x.destroy) s_x.destroy(ctx);
        return 0;
    }
    s_x.ctx = ctx;
    s_x.out_w = out_w; s_x.out_h = out_h;
    s_x.in_w = in_w; s_x.in_h = in_h;
    s_x.want = want_quality;
    if (s_x.version) {
        xess_version_t v;
        if (s_x.version(&v) == XESS_RESULT_SUCCESS)
            printf("[xess] libxess.dll %u.%u.%u%c", (unsigned)v.major, (unsigned)v.minor, (unsigned)v.patch, 10);
    }
    printf("[xess] XeSS %ux%u -> %ux%u, quality %d (%s), %.2fx a side%c", in_w, in_h, out_w, out_h,
           (int)p.qualitySetting, quality_name(p.qualitySetting), (double)out_w / (double)in_w, 10);
    /* What each preset expects as input at this output: the render_scale that reaches each one is this input
     * over the title's own 1280x720, so the player can see at once why a preset is taken or swapped. */
    if (s_x.input_res) {
        static const xess_quality_settings_t all[] = {
            XESS_QUALITY_SETTING_AA, XESS_QUALITY_SETTING_ULTRA_QUALITY_PLUS, XESS_QUALITY_SETTING_ULTRA_QUALITY,
            XESS_QUALITY_SETTING_QUALITY, XESS_QUALITY_SETTING_BALANCED, XESS_QUALITY_SETTING_PERFORMANCE,
            XESS_QUALITY_SETTING_ULTRA_PERFORMANCE };
        printf("[xess] inputs at %ux%u:", out_w, out_h);
        for (size_t i = 0; i < sizeof all / sizeof all[0]; i++) {
            const xess_2d_t out = { out_w, out_h };
            xess_2d_t g = { 0, 0 };
            if (s_x.input_res(ctx, &out, all[i], &g) == XESS_RESULT_SUCCESS)
                printf(" %s=%ux%u", quality_name(all[i]), g.x, g.y);
        }
        printf("%c", 10);
    }
    return 1;
}

int rsx_xess_frame(void* cmd, void* color, void* velocity, void* depth, void* out, float jitter_x, float jitter_y,
                   int reset)
{
    if (!s_x.ctx || !cmd || !color || !velocity || !depth || !out) return 0;
    xess_d3d12_execute_params_t e;
    memset(&e, 0, sizeof e);
    e.pColorTexture = (ID3D12Resource*)color;
    e.pVelocityTexture = (ID3D12Resource*)velocity;
    e.pDepthTexture = (ID3D12Resource*)depth;
    e.pOutputTexture = (ID3D12Resource*)out;
    e.jitterOffsetX = jitter_x;
    e.jitterOffsetY = jitter_y;
    e.exposureScale = 1.0f;
    e.resetHistory = reset ? 1u : 0u;
    e.inputWidth = s_x.in_w;
    e.inputHeight = s_x.in_h;
    const xess_result_t r = s_x.execute(s_x.ctx, (ID3D12GraphicsCommandList*)cmd, &e);
    /* The first frame compiled XeSS' shaders into the library: serialize them once, so the next launch and the next
     * preset start from the cache instead of recompiling. */
    if (r == XESS_RESULT_SUCCESS && s_x.lib && !s_x.saved) {
        const SIZE_T n = s_x.lib->GetSerializedSize();
        if (n) {
            void* b = malloc(n);
            if (b && s_x.lib->Serialize(b, n) == S_OK) {
                pso_save(b, n);
                printf("[xess] PSO cache written: %u bytes%c", (unsigned)n, 10);
            }
            free(b);
        }
        s_x.saved = 1;
    }
    static int said;
    if (r != XESS_RESULT_SUCCESS && !said++) printf("[xess] xessD3D12Execute: %d%c", (int)r, 10);
    return r == XESS_RESULT_SUCCESS;
}

/* ---------------------------------------------------------------------------
 * Fase 1: XeSS con su propia línea de recursos (independiente de FSR)
 *
 * Recursos propios, siempre al tamaño EXACTO que se declara a XeSS: entrada (in_w x in_h), profundidad R32 y
 * motion R16G16 (in_w x in_h) y salida (out_w x out_h). Profundidad y motion van a cero/constante y el historial
 * se reinicia por frame: escalado espacial estable, sin estelas. Sin HUD-less y sin frame generation.
 * -----------------------------------------------------------------------*/

static ID3D12Device* s_dev;
static ID3D12Resource* s_in, *s_depth, *s_mv, *s_out;
static ID3D12DescriptorHeap* s_clear_heap;   /* un RTV para limpiar depth/mv una vez */
static unsigned s_pw, s_ph, s_ow, s_oh;
static int s_ready, s_cleared;

static ID3D12Resource* own_tex(ID3D12Device* d, DXGI_FORMAT fmt, unsigned w, unsigned h,
                               D3D12_RESOURCE_STATES st, D3D12_RESOURCE_FLAGS fl)
{
    D3D12_HEAP_PROPERTIES hp; memset(&hp, 0, sizeof hp); hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC rd; memset(&rd, 0, sizeof rd);
    rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rd.Width = w; rd.Height = h; rd.DepthOrArraySize = 1; rd.MipLevels = 1;
    rd.Format = fmt; rd.SampleDesc.Count = 1; rd.Flags = fl;
    ID3D12Resource* r = NULL;
    if (FAILED(d->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd, st, NULL, IID_PPV_ARGS(&r)))) return NULL;
    return r;
}

void rsx_xess_end(void)
{
    if (s_in) { s_in->Release(); s_in = NULL; }
    if (s_depth) { s_depth->Release(); s_depth = NULL; }
    if (s_mv) { s_mv->Release(); s_mv = NULL; }
    if (s_out) { s_out->Release(); s_out = NULL; }
    if (s_clear_heap) { s_clear_heap->Release(); s_clear_heap = NULL; }
    s_ready = s_cleared = 0;
    s_pw = s_ph = s_ow = s_oh = 0;
    rsx_xess_destroy();
}

int rsx_xess_begin(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int preset)
{
    if (!rsx_xess_available() || !device || !out_w || !out_h || !in_w || !in_h) return 0;
    if (s_ready && s_ow == out_w && s_oh == out_h && s_pw == in_w && s_ph == in_h && s_x.want == preset) return 1;
    rsx_xess_end();
    ID3D12Device* d = (ID3D12Device*)device;
    const D3D12_RESOURCE_STATES sr =
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    s_in = own_tex(d, DXGI_FORMAT_R8G8B8A8_UNORM, in_w, in_h, sr, D3D12_RESOURCE_FLAG_NONE);
    s_depth = own_tex(d, DXGI_FORMAT_R32_FLOAT, in_w, in_h, D3D12_RESOURCE_STATE_RENDER_TARGET,
                      D3D12_RESOURCE_FLAG_NONE);
    s_mv = own_tex(d, DXGI_FORMAT_R16G16_FLOAT, in_w, in_h, D3D12_RESOURCE_STATE_RENDER_TARGET,
                   D3D12_RESOURCE_FLAG_NONE);
    s_out = own_tex(d, DXGI_FORMAT_R8G8B8A8_UNORM, out_w, out_h, D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
                    D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    if (!s_in || !s_depth || !s_mv || !s_out) { rsx_xess_end(); return 0; }
    D3D12_DESCRIPTOR_HEAP_DESC hd; memset(&hd, 0, sizeof hd);
    hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV; hd.NumDescriptors = 2;
    if (FAILED(d->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&s_clear_heap)))) { rsx_xess_end(); return 0; }
    if (!rsx_xess_init(device, out_w, out_h, in_w, in_h, preset)) { rsx_xess_end(); return 0; }
    s_dev = d; s_pw = in_w; s_ph = in_h; s_ow = out_w; s_oh = out_h;
    s_cleared = 0; s_ready = 1;
    printf("[xess] begin %ux%u -> %ux%u (preset %d)%c", in_w, in_h, out_w, out_h, preset, 10);
    return 1;
}

/* Limpia depth (1.0) y motion (0,0) una vez por tamaño: la Fase 1 no calcula ninguno de los dos. */
static void own_clear(ID3D12GraphicsCommandList* cl, ID3D12Device* d)
{
    D3D12_CPU_DESCRIPTOR_HANDLE h = s_clear_heap->GetCPUDescriptorHandleForHeapStart();
    const UINT inc = d->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    d->CreateRenderTargetView(s_depth, NULL, h);
    D3D12_CPU_DESCRIPTOR_HANDLE h2 = h; h2.ptr += inc;
    d->CreateRenderTargetView(s_mv, NULL, h2);
    const float one[4] = { 1.0f, 1.0f, 1.0f, 1.0f }, zero[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    cl->ClearRenderTargetView(h, one, 0, NULL);
    cl->ClearRenderTargetView(h2, zero, 0, NULL);
    D3D12_RESOURCE_BARRIER b[2]; memset(b, 0, sizeof b);
    for (int i = 0; i < 2; i++) {
        b[i].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b[i].Transition.pResource = i ? s_mv : s_depth;
        b[i].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        b[i].Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
        b[i].Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE |
                                     D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    }
    cl->ResourceBarrier(2, b);
    s_cleared = 1;
}

int rsx_xess_scale(void* cmd, void* colour, void* depth, void* out, float jitter_x, float jitter_y, int reset)
{
    (void)depth; (void)out;
    if (!s_ready || !cmd || !colour) return 0;
    ID3D12GraphicsCommandList* cl = (ID3D12GraphicsCommandList*)cmd;
    const D3D12_RESOURCE_STATES sr =
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    if (!s_cleared) own_clear(cl, s_dev);
    /* Entrada: la imagen de escena entra por una copia a tamaño EXACTO (misma talla, copia válida). */
    D3D12_RESOURCE_BARRIER b[2]; memset(b, 0, sizeof b);
    b[0].Type = b[1].Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b[0].Transition.pResource = s_in;
    b[0].Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b[0].Transition.StateBefore = sr;
    b[0].Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
    cl->ResourceBarrier(1, &b[0]);
    cl->CopyResource(s_in, (ID3D12Resource*)colour);
    b[0].Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
    b[0].Transition.StateAfter = sr;
    cl->ResourceBarrier(1, &b[0]);
    xess_d3d12_execute_params_t e; memset(&e, 0, sizeof e);
    e.pColorTexture = s_in;
    e.pVelocityTexture = s_mv;
    e.pDepthTexture = s_depth;
    e.pOutputTexture = s_out;
    e.jitterOffsetX = jitter_x; e.jitterOffsetY = jitter_y;
    e.exposureScale = 1.0f;
    e.resetHistory = 1u;   /* Fase 1: espacial estable */
    e.inputWidth = s_x.in_w; e.inputHeight = s_x.in_h;
    const xess_result_t r = s_x.execute(s_x.ctx, cl, &e);
    if (r != XESS_RESULT_SUCCESS) {
        static int said; if (!said++) fprintf(stderr, "[xess] scale: %d%c", (int)r, 10);
        return 0;
    }
    (void)reset;
    return 1;
}

void* rsx_xess_output(void) { return s_ready ? s_out : NULL; }
unsigned rsx_xess_render_w(void) { return s_pw; }
unsigned rsx_xess_render_h(void) { return s_ph; }
