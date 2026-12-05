/*
 * ps3recomp - AMD FSR 3.1 through the FSR API (Windows only, see rsx_fsr3.cpp)
 */
#ifndef RSX_FSR3_H
#define RSX_FSR3_H

#ifdef _WIN32

#ifdef __cplusplus
extern "C" {
#endif

/* 1 if the FSR API's loader is beside the exe and loads. */
int rsx_fsr3_available(void);

/* Puts the swap chain behind frame generation's proxy, which stands in for it
 * from then on. *swap_chain is an IDXGISwapChain3*, and the caller's only
 * reference to it: the proxy makes a swap chain of its own for the window, and
 * a window has one. On failure the swap chain is left as it was. Before the
 * first GetBuffer. */
int rsx_fsr3_wrap(void** swap_chain, void* queue);

/* Frame generation at the display's size, from a render at render_w x render_h.
 * generate 0 keeps the proxy and shows only rendered frames. */
int rsx_fsr3_fg_create(void* device, void* swap_chain, unsigned display_w, unsigned display_h,
                       unsigned render_w, unsigned render_h, int generate);

/* Destroys it, for another rsx_fsr3_fg_create after a resize. */
void rsx_fsr3_fg_destroy(void);

/* What a frame gives frame generation. With scene 0 (a menu, a movie) the frame
 * is shown as it is and the rest is not read. */
typedef struct rsx_fsr3_frame {
    int   scene;
    void* depth;            /* ID3D12Resource*: the scene's D24S8 as R24G8_TYPELESS, in
                             * NON_PIXEL_SHADER_RESOURCE, at the render's size */
    void* hudless;          /* ID3D12Resource*: the picture without its HUD, at the display's
                             * size, readable by pixel and compute shaders */
    void* objects;          /* ID3D12Resource*, or NULL: R16G16_FLOAT at the render's size, readable,
                             * the motion in UV units of what moves, over 30000 where nothing does */
    float cam[16];          /* world to clip, four columns: x, y, z and w's */
    float z_scale, z_offset;/* clip z to the depth range: depth = ndc * scale + offset */
    float jitter_x, jitter_y;   /* of this frame, in pixels */
} rsx_fsr3_frame;

/* The frame's camera, and depth and motion into the form the API takes. 1 if the frame has a
 * camera to go by. rsx_fsr3_fg_frame does this itself if it was not done. */
int rsx_fsr3_prepare(void* cmd_list, const rsx_fsr3_frame* frame);

/* Every presented frame, before the command list closes. */
void rsx_fsr3_fg_frame(void* cmd_list, const rsx_fsr3_frame* frame, float frame_ms);

/* The upscaler, from render_w x render_h to the display's size. sharpness 0 to 1, below 0 none.
 * ml picks the ML upscaler (FSR Upscaling 4.1.x) over the temporal one (FSR 3.1.x): both ship in
 * the same DLL, and the FSR API names the one a context uses with an ffxOverrideVersion id.
 * linear: the colour handed to it, and its output, are linear (the caller converts both ways), so
 * the API must not apply its own non-linear handling. */
int rsx_fsr3_up_create(void* device, unsigned display_w, unsigned display_h,
                       unsigned render_w, unsigned render_h, float sharpness, int ml, int linear);

/* Destroys it, for another rsx_fsr3_up_create after a resize. */
void rsx_fsr3_up_destroy(void);

/* Changes the upscaler's RCAS sharpness live (0..1; the pass stays on). */
void rsx_fsr3_up_sharpness(float sharpness);

/* FSR 4.1 (the ML upscaler): its DLL loaded directly, beside the exe, no loader.
 * Same inputs and machinery as FSR 3.1 (jitter, still, motion); only the context differs. */
int rsx_fsr4_available(void);
int rsx_fsr4_up_create(void* device, unsigned display_w, unsigned display_h,
                       unsigned render_w, unsigned render_h, float sharpness);
void rsx_fsr4_up_destroy(void);
void rsx_fsr4_up_sharpness(float sharpness);
void rsx_fsr4_up_jitter(unsigned frame, float* x, float* y);
void rsx_fsr4_up_frame(void* cmd_list, const rsx_fsr3_frame* frame, void* color, void* output, float frame_ms);

/* The jitter of the frame-th frame, in pixels. */
void rsx_fsr3_up_jitter(unsigned frame, float* x, float* y);

/* The provider the live upscaler context runs ("4.1.2", "3.1.6", ...), or "" before it exists: the in-game
 * overlay names it. */
const char* rsx_fsr3_provider_name(void);
/* 1 while frame generation really interpolates (its own reading of the rate, the HUD-less picture and the
 * camera): the overlay says so only then. */
int rsx_fsr3_fg_active(void);

/* 1 while the camera is still (menus, loading, pause): the caller should not jitter the render. */
int rsx_fsr3_still(void);

/* After rsx_fsr3_prepare: color, in PIXEL_SHADER_RESOURCE, at the render's size, into output, in
 * UNORDERED_ACCESS, at the display's. */
void rsx_fsr3_up_frame(void* cmd_list, const rsx_fsr3_frame* frame, void* color, void* output, float frame_ms);

/* Frames a second under which frames are shown as they are, until it recovers. 0: never. */
void rsx_fsr3_fg_floor(double fps);
/* XeSS: the depth and motion targets this module's pass writes (no FSR upscaler context needed). */
int rsx_fsr3_motion_targets(void* device, unsigned render_w, unsigned render_h);
/* XeSS: the depth and motion vectors, through this module's pass but not the FSR upscaler's history. */
int rsx_fsr3_motion_pass(void* cmd, const void* depth_tex, const void* objects_tex,
                         const float* cam_now, const float* cam_prev, float z_scale, float z_offset,
                         int* reset_out);
/* XeSS: the motion vectors and depth this module computes, and the units the motion is written in. */
void rsx_fsr3_set_motion_units(float sx, float sy);
void rsx_fsr3_get_textures(void** motion, void** depth);

#ifdef __cplusplus
}
#endif
#endif /* _WIN32 */
#endif /* RSX_FSR3_H */
