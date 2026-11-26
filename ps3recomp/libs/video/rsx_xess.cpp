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

static struct {
    HMODULE dll;
    create_ctx_fn create;
    init_fn init;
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
    if (GetModuleFileNameA(NULL, path, MAX_PATH)) {
        char* s = strrchr(path, '\\');
        if (s) {
            *s = 0;
            strncat(path, "\\libxess.dll", MAX_PATH - strlen(path) - 1);
            s_x.dll = LoadLibraryA(path);
        }
    }
    if (!s_x.dll) s_x.dll = LoadLibraryA("libxess.dll");
    if (!s_x.dll) {
        printf("[xess] libxess.dll not beside the exe or on PATH%c", 10);
        return;
    }
    s_x.create = (create_ctx_fn)(void*)GetProcAddress(s_x.dll, "xessD3D12CreateContext");
    s_x.init = (init_fn)(void*)GetProcAddress(s_x.dll, "xessD3D12Init");
    s_x.execute = (exec_fn)(void*)GetProcAddress(s_x.dll, "xessD3D12Execute");
    s_x.destroy = (destroy_fn)(void*)GetProcAddress(s_x.dll, "xessDestroyContext");
    if (!s_x.create || !s_x.init || !s_x.execute) {
        printf("[xess] libxess.dll has no D3D12 API%c", 10);
        s_x.create = 0;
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

static xess_quality_settings_t quality_for(unsigned in_w, unsigned out_w)
{
    if (!in_w) return XESS_QUALITY_SETTING_QUALITY;
    const float r = (float)out_w / (float)in_w;
    if (r < 1.6f) return XESS_QUALITY_SETTING_QUALITY;
    if (r < 1.9f) return XESS_QUALITY_SETTING_BALANCED;
    if (r < 2.5f) return XESS_QUALITY_SETTING_PERFORMANCE;
    return XESS_QUALITY_SETTING_ULTRA_PERFORMANCE;
}

int rsx_xess_init(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h)
{
    load();
    if (!s_x.create || !device || !out_w || !out_h) return 0;
    if (s_x.ctx && s_x.out_w == out_w && s_x.out_h == out_h) return 1;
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
    p.qualitySetting = quality_for(in_w, out_w);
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
