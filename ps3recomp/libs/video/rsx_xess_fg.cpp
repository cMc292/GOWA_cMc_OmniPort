/*
 * rsx_xess_fg -- see rsx_xess_fg.h. Phase 1 of Intel XeSS Frame Generation on this port: the swap chain wrapper,
 * the per-frame tags and the XeLL hook, opt-in with GOWA_XESS_FG=1.
 *
 * Everything is loaded at run time, as libxess is: the SDK's libxess_fg.dll (and libxell.dll) beside the exe or in
 * _src\xess\bin. Nothing here is linked, and when it is not asked for, or when it fails, the port is exactly as it was.
 */
#include "rsx_xess_fg.h"

#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "../../../_src/xess/inc/xess_fg/xefg_swapchain_d3d12.h"

typedef xefg_swapchain_result_t (*create_fn)(ID3D12Device*, xefg_swapchain_handle_t*);
typedef xefg_swapchain_result_t (*build_fn)(xefg_swapchain_handle_t, ID3D12PipelineLibrary*, uint8_t, uint32_t);
typedef xefg_swapchain_result_t (*init_fn)(xefg_swapchain_handle_t, ID3D12CommandQueue*,
                                           const xefg_swapchain_d3d12_init_params_t*);
typedef xefg_swapchain_result_t (*getswap_fn)(xefg_swapchain_handle_t, REFIID, void**);
typedef xefg_swapchain_result_t (*tag_fn)(xefg_swapchain_handle_t, ID3D12CommandList*, uint32_t,
                                          const xefg_swapchain_d3d12_resource_data_t*);
typedef xefg_swapchain_result_t (*present_fn)(xefg_swapchain_handle_t, uint32_t);
typedef xefg_swapchain_result_t (*constants_fn)(xefg_swapchain_handle_t, uint32_t,
                                                const xefg_swapchain_frame_constant_data_t*);
typedef xefg_swapchain_result_t (*props_fn)(xefg_swapchain_handle_t, const xefg_swapchain_d3d12_init_params_t*,
                                            uint32_t, uint32_t, DXGI_FORMAT, xefg_swapchain_properties_t*);
typedef xefg_swapchain_result_t (*setheap_fn)(xefg_swapchain_handle_t, ID3D12DescriptorHeap*, uint32_t);
typedef xefg_swapchain_result_t (*destroy_fn)(xefg_swapchain_handle_t);
typedef xefg_swapchain_result_t (*latency_fn)(xefg_swapchain_handle_t, void*);
/* xellSleep: one call per present, with the same frame id the generation is given. */
typedef int (*sleep_fn)(void*, uint32_t);
/* xellAddMarkerData: XeLL's per-frame stages (all of them are marked "required"). */
typedef int (*marker_fn)(void*, uint32_t, int);

static struct {
    HMODULE dll, xell;
    create_fn create;
    build_fn build;
    init_fn init;
    getswap_fn getswap;
    tag_fn tag;
    present_fn setpresent;
    constants_fn constants;
    props_fn props;
    setheap_fn setheap;          /* xefgSwapChainD3D12SetDescriptorHeap: re-armed after a resize */
    destroy_fn destroy;
    latency_fn latency;
    xefg_swapchain_handle_t ctx;
    int on;
    int gen;          /* the library's own word on whether it is generating (its last present status) */
    int gen_known;    /* a present status has been read: before that, wrapped and enabled counts as generating */
    unsigned max_frames;
    void* xell_ctx;
    sleep_fn sleep;   /* xellSleep, one call per present with the same id the generation is told */
    marker_fn marker; /* xellAddMarkerData, the frame's stages */
    ID3D12DescriptorHeap* heap;   /* the one it writes into, with an offset that rotates per frame (see the set below) */
    unsigned inc;                 /* its descriptor increment, in bytes */
    unsigned required;            /* descriptors it asks for (326) */
    xefg_swapchain_d3d12_init_params_t initp;   /* what it was initialized with, to ask for a new size */
    unsigned fmt;                 /* the swap chain's format, same reason */
    xefg_swapchain_result_t (*seten)(xefg_swapchain_handle_t, uint32_t);   /* xefgSwapChainSetEnabled */
} s_fg;

/* Set by a frame the library was not asked to interpolate (it had no motion vectors or no depth): its next valid one
 * starts the history over, so the two do not blend (see rsx_xess_fg_skip_once). */
static int s_skip_next;

/* libxess_fg.dll and libxell.dll: the reference SDK 3.0.2's first (this module implements its contract), then beside
 * the exe, then the tree's _src\xess\bin. The path it came from is logged, so the version in use is never in doubt. */
static HMODULE load_dll(const char* name, const char* sdkname)
{
    char dir[MAX_PATH], path[MAX_PATH];
    HMODULE m = NULL;
    const int is_xell = strstr(name, "xell") != NULL;
    dir[0] = 0;
    if (GetModuleFileNameA(nullptr, dir, MAX_PATH)) {
        char* s = strrchr(dir, '\\');
        if (s) *s = 0;
    }
    /* Beside the exe first: the port must run without the reference SDK folder present (the DLLs are deployed there). */
    if (dir[0]) {
        snprintf(path, sizeof path, "%s\\%s", dir, name);
        m = LoadLibraryA(path);
        if (m) {
            printf("[xess-fg] %s loaded from the exe's folder%c", name, 10);
            return m;
        }
    }
    /* Then the reference SDK 3.0.2's bin (the version this module implements), then the tree's _src\xess\bin. */
    m = LoadLibraryW(is_xell
                         ? L"C:\\GOWA-Independent\\reference\\investigaci\u00F3n\\XeSS_SDK_3.0.2\\bin\\libxell.dll"
                         : L"C:\\GOWA-Independent\\reference\\investigaci\u00F3n\\XeSS_SDK_3.0.2\\bin\\libxess_fg.dll");
    if (m) {
        printf("[xess-fg] %s loaded from the SDK 3.0.2's bin%c", name, 10);
        return m;
    }
    if (dir[0]) {
        snprintf(path, sizeof path, "%s\\..\\_src\\xess\\bin\\%s", dir, sdkname);
        m = LoadLibraryA(path);
        if (m) {
            printf("[xess-fg] %s loaded from _src\\xess\\bin%c", name, 10);
            return m;
        }
    }
    m = LoadLibraryA(name);
    if (m) printf("[xess-fg] %s loaded from the search path%c", name, 10);
    return m;
}

/* The library's own log, at DEBUG, with its prefix: what an incorrect input (-14) is about, from the library rather
 * than by elimination. */
typedef void (*xefg_log_cb)(const char*, int, void*);
static void xefg_log(const char* msg, int level, void* ud)
{
    (void)ud;
    if (!msg || !*msg) return;
    static const char* const lv[] = { "debug", "info", "warn", "error" };
    printf("[xess-fg-lib] %s: %s%c", (level >= 0 && level < 4) ? lv[level] : "?", msg, 10);
}

int rsx_xess_fg_init(void* device, void* cmd_queue, void** swap_chain, unsigned width, unsigned height,
                     unsigned format)
{
    if (s_fg.on) return 1;
    if (!device || !cmd_queue || !swap_chain || !*swap_chain) return 0;
    s_fg.dll = load_dll("libxess_fg.dll", "libxess_fg.dll");
    if (!s_fg.dll) {
        printf("[xess-fg] libxess_fg.dll not found: frame generation not started%c", 10);
        return 0;
    }
    s_fg.create = (create_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12CreateContext");
    s_fg.build = (build_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12BuildPipelines");
    s_fg.init = (init_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12InitFromSwapChain");
    s_fg.getswap = (getswap_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12GetSwapChainPtr");
    s_fg.tag = (tag_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12TagFrameResource");
    s_fg.setpresent = (present_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainSetPresentId");
    s_fg.constants = (constants_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainTagFrameConstants");
    s_fg.props = (props_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12GetProperties");
    s_fg.destroy = (destroy_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainDestroy");
    s_fg.latency = (latency_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainSetLatencyReduction");
    if (!s_fg.create || !s_fg.build || !s_fg.init || !s_fg.getswap || !s_fg.tag || !s_fg.destroy) {
        printf("[xess-fg] libxess_fg.dll has no swap chain API%c", 10);
        return 0;
    }
    xefg_swapchain_handle_t h = NULL;
    xefg_swapchain_result_t r = s_fg.create((ID3D12Device*)device, &h);
    if (r != XEFG_SWAPCHAIN_RESULT_SUCCESS || !h) {
        printf("[xess-fg] xefgSwapChainD3D12CreateContext: %d%c", (int)r, 10);
        return 0;
    }
    /* Its own messages, at DEBUG, from here on: init and every present. */
    {
        typedef xefg_swapchain_result_t (*setlog_fn)(xefg_swapchain_handle_t, int, xefg_log_cb, void*);
        setlog_fn setlog = (setlog_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainSetLoggingCallback");
        if (setlog) {
            const int lr = setlog(h, 0 /* XEFG_SWAPCHAIN_LOGGING_LEVEL_DEBUG */, xefg_log, NULL);
            printf("[xess-fg] the library's log at DEBUG: %d%c", lr, 10);
        } else {
            printf("[xess-fg] libxess_fg.dll has no xefgSwapChainSetLoggingCallback%c", 10);
        }
    }
    xefg_swapchain_d3d12_init_params_t p;
    memset(&p, 0, sizeof p);
    p.pApplicationSwapChain = (IDXGISwapChain*)*swap_chain;
    /* The inputs are declared, not guessed: the descriptor heap is the port's own; the depth's convention is tested
     * with GOWA_XEFG_INV_DEPTH. The motion vectors this port writes are NOT camera-jittered, so JITTERED_MV is left
     * off: setting it told the library to un-jitter vectors that were already clean, and the presents returned -14. */
    p.initFlags = XEFG_SWAPCHAIN_INIT_FLAG_EXTERNAL_DESCRIPTOR_HEAP |
                  (getenv("GOWA_XEFG_INV_DEPTH") ? XEFG_SWAPCHAIN_INIT_FLAG_INVERTED_DEPTH : 0);
    printf("[xess-fg] init flags: 0x%X (external heap%s)%c", (unsigned)p.initFlags,
           getenv("GOWA_XEFG_INV_DEPTH") ? ", inverted depth" : "", 10);
    /* One generated frame at most on a non-Intel GPU (Intel's guide): ask for exactly that. */
    p.maxInterpolatedFrames = 1;
    p.creationNodeMask = 1;
    p.visibleNodeMask = 1;
    p.uiMode = XEFG_SWAPCHAIN_UI_MODE_BACKBUFFER_HUDLESS;   /* the port has no UI-only texture: backbuffer + HUD-less */
    s_fg.initp = p;   /* kept: a resize asks the library for the new size with it */
    s_fg.fmt = format;
    /* XeLL first: XeSS-FG refuses to initialize without it (XEFG_SWAPCHAIN_RESULT_ERROR_LATENCY_REDUCTION_UNSUPPORTED,
     * -15, is exactly that), and Intel's guide makes it the only supported latency layer. xellD3D12CreateContext
     * lives in libxell.dll (xell_d3d12.h), not in xell.h. */
    s_fg.xell = load_dll("libxell.dll", "libxell.dll");
    if (s_fg.xell) {
        typedef int (*xell_create_fn)(ID3D12Device*, void**);
        typedef int (*xell_sleepmode_fn)(void*, const void*);
        xell_create_fn xc = (xell_create_fn)(void*)GetProcAddress(s_fg.xell, "xellD3D12CreateContext");
        xell_sleepmode_fn sm = (xell_sleepmode_fn)(void*)GetProcAddress(s_fg.xell, "xellSetSleepMode");
        s_fg.sleep = (sleep_fn)(void*)GetProcAddress(s_fg.xell, "xellSleep");
        s_fg.marker = (marker_fn)(void*)GetProcAddress(s_fg.xell, "xellAddMarkerData");
        void* xctx = NULL;
        if (xc) {
            const int xr = xc((ID3D12Device*)device, &xctx);
            printf("[xess-fg] XeLL: xellD3D12CreateContext %d%c", xr, 10);
            if (xr == 0 && xctx) {
                /* XeLL must be ENABLED before the generation is: its low-latency mode on, and no fps cap of its own
                 * (the port's frame cap is the one pacing, minimumIntervalUs = 0). */
                struct { uint32_t minimumIntervalUs; uint32_t low_latency : 1, boost : 1, reserved : 30; } sp;
                memset(&sp, 0, sizeof sp);
                sp.minimumIntervalUs = 0;
                sp.low_latency = 1;
                const int sr = sm ? sm(xctx, &sp) : -1;
                printf("[xess-fg] XeLL enabled (low latency, no cap of its own): %d%c", sr, 10);
                s_fg.xell_ctx = xctx;
                if (s_fg.latency) {
                    const int lr = s_fg.latency(h, xctx);
                    printf("[xess-fg] XeLL attached to the generation: %d%c", lr, 10);
                }
            }
        } else {
            printf("[xess-fg] libxell.dll has no xellD3D12CreateContext%c", 10);
        }
    } else {
        printf("[xess-fg] libxell.dll not found: XeSS-FG will refuse to initialize%c", 10);
    }
    r = s_fg.build(h, NULL, 1, XEFG_SWAPCHAIN_INIT_FLAG_EXTERNAL_DESCRIPTOR_HEAP);   /* must match p.initFlags */
    if (r != XEFG_SWAPCHAIN_RESULT_SUCCESS) {
        printf("[xess-fg] xefgSwapChainD3D12BuildPipelines: %d%c", (int)r, 10);
        s_fg.destroy(h);
        return 0;
    }
    r = s_fg.init(h, (ID3D12CommandQueue*)cmd_queue, &p);
    if (r != XEFG_SWAPCHAIN_RESULT_SUCCESS) {
        printf("[xess-fg] xefgSwapChainD3D12InitFromSwapChain: %d%c", (int)r, 10);
        s_fg.destroy(h);
        return 0;
    }
    IUnknown* sc = NULL;
    r = s_fg.getswap(h, __uuidof(IDXGISwapChain), (void**)&sc);
    if (r != XEFG_SWAPCHAIN_RESULT_SUCCESS || !sc) {
        printf("[xess-fg] xefgSwapChainD3D12GetSwapChainPtr: %d%c", (int)r, 10);
        s_fg.destroy(h);
        return 0;
    }
    s_fg.ctx = h;
    s_fg.on = 1;
    *swap_chain = sc;
    /* What the library needs and what it supports here, from its own query: the search of -14 has everything else
     * ruled out (resources, sizes, ids, heap, backbuffer tag, flags), so these numbers are the ones left to check. */
    if (s_fg.props) {
        xefg_swapchain_properties_t pr;
        memset(&pr, 0, sizeof pr);
        const xefg_swapchain_result_t qr = s_fg.props(h, &p, width, height,
                                                      (DXGI_FORMAT)(format ? format : DXGI_FORMAT_R8G8B8A8_UNORM), &pr);
        if (qr == XEFG_SWAPCHAIN_RESULT_SUCCESS)
            printf("[xess-fg] properties: %u descriptors, %u interpolations at most, %llu KB of buffer heap, "
                   "%llu KB of texture heap, %llu B of constants%c",
                   pr.requiredDescriptorCount, pr.maxSupportedInterpolations,
                   (unsigned long long)(pr.tempBufferHeapSize >> 10), (unsigned long long)(pr.tempTextureHeapSize >> 10),
                   (unsigned long long)pr.constantBufferSize, 10);
        else
            printf("[xess-fg] properties: %d%c", (int)qr, 10);
    }
    /* The descriptor heap the library writes its work into during frame generation: the SDK says it must be given
     * before presenting a frame, and without it the presents answer -14 (incorrect input resources). */
    {
        typedef xefg_swapchain_result_t (*setheap_fn)(xefg_swapchain_handle_t, ID3D12DescriptorHeap*, uint32_t);
        setheap_fn seth = (setheap_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12SetDescriptorHeap");
        ID3D12DescriptorHeap* heap = NULL;
        D3D12_DESCRIPTOR_HEAP_DESC hd;
        memset(&hd, 0, sizeof hd);
        hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        hd.NumDescriptors = 1024;   /* it asks for 326 a frame and the offset rotates over two (the sample's count) */
        hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
        if (seth && SUCCEEDED(((ID3D12Device*)device)->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&heap))) && heap) {
            const int hr = seth(h, heap, 0);
            s_fg.heap = heap;
            s_fg.inc = ((ID3D12Device*)device)->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
            s_fg.required = 326;
            printf("[xess-fg] descriptor heap for the generation (1024, rotating offset): %d%c", hr, 10);
        } else {
            printf("[xess-fg] no descriptor heap for the generation%c", 10);
        }
    }
    {
        typedef xefg_swapchain_result_t (*enable_fn)(xefg_swapchain_handle_t, uint32_t);
        enable_fn en = (enable_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainSetEnabled");
        s_fg.seten = en;   /* kept: a resize re-enables the generation with it, as the SDK asks */
        s_fg.setheap = (setheap_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainD3D12SetDescriptorHeap");
        if (en) {
            const int er = en(h, 1);
            printf("[xess-fg] generation enabled: %d%c", er, 10);
        } else {
            printf("[xess-fg] libxess_fg.dll has no xefgSwapChainSetEnabled%c", 10);
        }
    }
    /* XeLL: the hook (xefgSwapChainSetLatencyReduction) is here, and this SDK's xell.h exposes no context creation, so
     * the context itself is the next step; the generation runs without it. */
    s_fg.xell = load_dll("libxell.dll", "libxell.dll");
    printf("[xess-fg] XeSS-FG on: %ux%u, %s, %s%c", width, height,
           "one interpolated frame (non-Intel limit)",
           s_fg.xell ? "libxell.dll present, its context is the next step" : "no libxell.dll", 10);
    printf("[xess-fg] the swap chain is XeSS-FG's now; present with it, tag each frame's motion and depth%c", 10);
    return 1;
}

int rsx_xess_fg_tag_frame(void* cmd_list, unsigned present_id, void* motion, void* depth, unsigned render_w,
                          unsigned render_h, void* hudless, unsigned out_w, unsigned out_h)
{
    if (!s_fg.on || !motion) return 0;
    xefg_swapchain_d3d12_resource_data_t d;
    memset(&d, 0, sizeof d);
    d.resourceBase.x = 0;
    d.resourceBase.y = 0;
    /* Valid until the next present, not only now: these are written again next frame, and with no command list the
     * library does not have to wait for a submit that, in this port, happens after the present. */
    d.validity = XEFG_SWAPCHAIN_RV_UNTIL_NEXT_PRESENT;
    d.incomingState = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;   /* the sample gives exactly this */
    /* The picture it interpolates: the scene without its HUD, at the output's size (the backbuffer still carries the
     * HUD). Without it the library answers -14, incorrect input resources. */
    /* Isolation switches, for the search of the input the library rejects with -14: GOWA_XESS_FG_NOMV leaves the
     * motion vectors out, GOWA_XESS_FG_NOHL the picture without the HUD (GOWA_XESS_FG_NODEPTH the depth). */
    if (hudless && !getenv("GOWA_XESS_FG_NOHL")) {
        d.type = XEFG_SWAPCHAIN_RES_HUDLESS_COLOR;
        d.resourceSize.x = out_w;
        d.resourceSize.y = out_h;
        d.pResource = (ID3D12Resource*)hudless;
        s_fg.tag(s_fg.ctx, (ID3D12CommandList*)cmd_list, present_id, &d);
    }
    d.resourceSize.x = render_w;
    d.resourceSize.y = render_h;
    if (!getenv("GOWA_XESS_FG_NOMV")) {
        d.type = XEFG_SWAPCHAIN_RES_MOTION_VECTOR;
        d.pResource = (ID3D12Resource*)motion;
        s_fg.tag(s_fg.ctx, (ID3D12CommandList*)cmd_list, present_id, &d);
    }
    if (depth && !getenv("GOWA_XESS_FG_NODEPTH")) {
        d.type = XEFG_SWAPCHAIN_RES_DEPTH;
        d.pResource = (ID3D12Resource*)depth;
        s_fg.tag(s_fg.ctx, (ID3D12CommandList*)cmd_list, present_id, &d);
    }
    return 1;
}

void rsx_xess_fg_set_present_id(unsigned present_id)
{
    if (!s_fg.on) return;
    /* The sample gives the heap every frame with an offset that rotates over the frames in flight
     * (requiredDescriptorCount * (frame % FrameCount) * increment): the same offset each time let one frame's
     * descriptors be written while the previous one's interpolation still reads them. */
    if (s_fg.heap && s_fg.inc && s_fg.required && s_fg.setheap) {
        s_fg.setheap(s_fg.ctx, s_fg.heap, s_fg.required * (present_id % 2u) * s_fg.inc);
    }
    if (s_fg.setpresent) s_fg.setpresent(s_fg.ctx, present_id);
}

int rsx_xess_fg_present_status(unsigned* frames, int* enabled, int* result)
{
    typedef xefg_swapchain_result_t (*status_fn)(xefg_swapchain_handle_t, xefg_swapchain_present_status_t*);
    static status_fn fn;
    static int tried;
    if (!tried) { tried = 1; fn = (status_fn)(void*)GetProcAddress(s_fg.dll, "xefgSwapChainGetLastPresentStatus"); }
    if (!s_fg.on || !fn) return 0;
    xefg_swapchain_present_status_t st;
    memset(&st, 0, sizeof st);
    if (fn(s_fg.ctx, &st) != XEFG_SWAPCHAIN_RESULT_SUCCESS) return 0;
    if (frames) *frames = st.framesPresented;
    if (enabled) *enabled = (int)st.isFrameGenEnabled;
    if (result) *result = (int)st.frameGenResult;
    s_fg.gen = (int)st.isFrameGenEnabled;
    s_fg.gen_known = 1;
    return 1;
}

void rsx_xess_fg_skip_once(void)
{
    /* A frame the library was not asked to interpolate (it had no motion vectors or no depth): the next valid one
     * starts its history over, so the two do not blend. */
    s_skip_next = 1;
}
void rsx_xess_fg_tag_constants(unsigned present_id, float frame_ms, float jitter_x, float jitter_y)
{
    /* The frame's own constants: the SDK's sample tags them every frame, and without them the library has no scale
     * for the motion vectors and answers -14 (incorrect input resources) on every present. It passes the identity for
     * the projection and only a translation for the view; the port's motion is already in pixels, so the scale is 1. */
    if (!s_fg.on || !s_fg.constants) return;
    xefg_swapchain_frame_constant_data_t c;
    memset(&c, 0, sizeof c);
    c.viewMatrix[0] = c.viewMatrix[5] = c.viewMatrix[10] = c.viewMatrix[15] = 1.0f;
    c.projectionMatrix[0] = c.projectionMatrix[5] = c.projectionMatrix[10] = c.projectionMatrix[15] = 1.0f;
    c.jitterOffsetX = jitter_x;
    c.jitterOffsetY = jitter_y;
    c.motionVectorScaleX = 1.0f;
    c.motionVectorScaleY = 1.0f;
    c.resetHistory = (uint32_t)s_skip_next;   /* 1 on the first valid frame after a skipped one or a scene change */
    s_skip_next = 0;
    c.frameRenderTime = frame_ms;
    s_fg.constants(s_fg.ctx, present_id, &c);
}

int rsx_xess_fg_generating(void){
    /* Wrapped and enabled is generating until the library's own present status says otherwise: the status is read once
     * a second, and the overlay must not lose the tag in between (or because the interpolation of a frame failed). */
    if (!s_fg.on) return 0;
    return s_fg.gen_known ? s_fg.gen : 1;
}

void rsx_xess_fg_sleep(unsigned frame_id)
{
    if (s_fg.on && s_fg.xell_ctx && s_fg.sleep) s_fg.sleep(s_fg.xell_ctx, frame_id);
}

void rsx_xess_fg_marker(unsigned frame_id, int which)
{
    /* XeLL's stages, all of them "required" in the SDK: simulation start/end, render submit start/end, present
     * start/end, each with the frame's id. Without them the frame the generation is asked for is an invalid
     * argument (-4). */
    if (s_fg.on && s_fg.xell_ctx && s_fg.marker) s_fg.marker(s_fg.xell_ctx, frame_id, which);
}

void rsx_xess_fg_tag_backbuffer(void* cmd_list, unsigned present_id, void* res, unsigned w, unsigned h){
    if (!s_fg.on || !res) return;
    xefg_swapchain_d3d12_resource_data_t d;
    memset(&d, 0, sizeof d);
    d.type = XEFG_SWAPCHAIN_RES_BACKBUFFER;
    d.validity = XEFG_SWAPCHAIN_RV_ONLY_NOW;
    d.resourceBase.x = 0;
    d.resourceBase.y = 0;
    d.resourceSize.x = w;
    d.resourceSize.y = h;
    d.incomingState = D3D12_RESOURCE_STATE_RENDER_TARGET;
    d.pResource = (ID3D12Resource*)res;
    s_fg.tag(s_fg.ctx, (ID3D12CommandList*)cmd_list, present_id, &d);
}

int rsx_xess_fg_on(void) { return s_fg.on; }

/* Before a ResizeBuffers on the chain it is wrapped around, the SDK asks for the properties of the new size (the
 * temporary heaps change with it); after it, SetEnabled must be called again ("After leaving fullscreen exclusive
 * mode, xefgSwapChainSetEnabled must be called again"). These two say so and keep the port on the documented path. */
void rsx_xess_fg_before_resize(unsigned w, unsigned h)
{
    if (!s_fg.on || !s_fg.props || !s_fg.ctx) return;
    xefg_swapchain_properties_t pr;
    memset(&pr, 0, sizeof pr);
    const xefg_swapchain_result_t r = s_fg.props(s_fg.ctx, &s_fg.initp, w, h,
                                                 (DXGI_FORMAT)(s_fg.fmt ? s_fg.fmt : DXGI_FORMAT_R8G8B8A8_UNORM),
                                                 &pr);
    if (r == XEFG_SWAPCHAIN_RESULT_SUCCESS)
        printf("[xess-fg] resize to %ux%u: %u descriptors, %u interpolations at most%c", w, h,
               pr.requiredDescriptorCount, pr.maxSupportedInterpolations, 10);
    else
        printf("[xess-fg] resize: properties for %ux%u -> %d%c", w, h, (int)r, 10);
}

void rsx_xess_fg_after_resize(void)
{
    if (!s_fg.on || !s_fg.seten) return;
    /* The external descriptor heap is re-armed at the new size before the generation is enabled again: the library's
     * own writes are placed per resolution, and the heap is the port's. */
    if (s_fg.setheap && s_fg.heap)
        s_fg.setheap(s_fg.ctx, s_fg.heap, 0);   /* the per-frame rotating offset comes back with the next present id */
    const xefg_swapchain_result_t r = s_fg.seten(s_fg.ctx, 1);
    rsx_xess_fg_skip_once();   /* its history starts over at the new size */
    printf("[xess-fg] heap re-armed and enabled again after the resize: %d%c", (int)r, 10);
}

void rsx_xess_fg_set_enabled(int on)
{
    /* The SDK's own switch: a disable marks the input history for cleanup the next time it is enabled, so a video or a
     * menu is paused with it instead of presenting frames without tags (which the proxy does not support). */
    if (s_fg.on && s_fg.seten) s_fg.seten(s_fg.ctx, on ? 1u : 0u);
}

void rsx_xess_fg_destroy(void)
{
    if (s_fg.ctx && s_fg.destroy) s_fg.destroy(s_fg.ctx);
    s_fg.ctx = NULL;
    s_fg.on = 0;
}
