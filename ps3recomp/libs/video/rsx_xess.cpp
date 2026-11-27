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

#include "../../../_src/xess/inc/xess/xess.h"
#include "../../../_src/xess/inc/xess/xess_d3d12.h"

typedef xess_result_t (*create_ctx_fn)(ID3D12Device*, xess_context_handle_t*);
typedef xess_result_t (*init_fn)(xess_context_handle_t, const xess_d3d12_init_params_t*);
typedef xess_result_t (*exec_fn)(xess_context_handle_t, ID3D12GraphicsCommandList*, const xess_d3d12_execute_params_t*);
typedef xess_result_t (*destroy_fn)(xess_context_handle_t);
typedef xess_result_t (*input_res_fn)(xess_context_handle_t, const xess_2d_t*, xess_quality_settings_t, xess_2d_t*);

static struct {
    HMODULE dll;
    create_ctx_fn create;
    init_fn init;
    input_res_fn input_res;
    exec_fn execute;
    destroy_fn destroy;
    int tried;
    xess_context_handle_t ctx;
    unsigned out_w, out_h, in_w, in_h;
} s_x;

static void load(void)
{
    if (s_x.tried) return;
    s_x.tried = 1;
    char path[MAX_PATH];
    if (GetModuleFileNameA(nullptr, path, MAX_PATH)) {
        char* s = strrchr(path, '\\');
        if (s) {
            *s = 0;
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

void rsx_xess_destroy(void)
{
    if (s_x.ctx && s_x.destroy) s_x.destroy(s_x.ctx);
    s_x.ctx = 0;
    s_x.out_w = s_x.out_h = s_x.in_w = s_x.in_h = 0;
}

/* The preset whose input resolution is the one the port renders at. XeSS takes the input size from the preset,
 * not from what the caller says it has: a preset that expects another size samples a corner of the picture and
 * gives back a zoomed, soft one. */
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
        printf("[xess] preset %d takes %ux%u and this renders %ux%u: the one that matches is used%c", want, gx, gy, in_w,
               in_h, 10);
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

int rsx_xess_init(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int want_quality)
{
    load();
    if (!s_x.create || !device || !out_w || !out_h) return 0;
    if (s_x.ctx && s_x.out_w == out_w && s_x.out_h == out_h && s_x.in_w == in_w && s_x.in_h == in_h) return 1;
    if (s_x.ctx) rsx_xess_destroy();
    xess_context_handle_t ctx = 0;
    xess_result_t r = s_x.create((ID3D12Device*)device, &ctx);
    if (r != XESS_RESULT_SUCCESS) {
        printf("[xess] xessD3D12CreateContext: %d%c", (int)r, 10);
        return 0;
    }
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
    r = s_x.init(ctx, &p);
    if (r != XESS_RESULT_SUCCESS) {
        printf("[xess] xessD3D12Init: %d%c", (int)r, 10);
        if (s_x.destroy) s_x.destroy(ctx);
        return 0;
    }
    s_x.ctx = ctx;
    s_x.out_w = out_w; s_x.out_h = out_h;
    s_x.in_w = in_w; s_x.in_h = in_h;
    printf("[xess] XeSS %ux%u -> %ux%u, quality %d%c", in_w, in_h, out_w, out_h, (int)p.qualitySetting, 10);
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
    static int said;
    if (r != XESS_RESULT_SUCCESS && !said++) printf("[xess] xessD3D12Execute: %d%c", (int)r, 10);
    return r == XESS_RESULT_SUCCESS;
}
