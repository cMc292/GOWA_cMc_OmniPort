/*
 * rsx_xess_fg -- Intel XeSS Frame Generation (libxess_fg, XeSS-FG) over the picture, for the pair scaling = xess and
 * graphics.frame_generation = on. Phase 1: the swap chain wrapper, the per-frame tags of what the port already has
 * (its motion vectors and depth) and the hook for XeLL.
 *
 * It is opt-in: GOWA_XESS_FG=1. Without it nothing here runs and everything stays as it was (FSR 3's own generation
 * for the FSR scalers, none beside XeSS). FSR 3's generation keeps the swap chain for every other mode.
 */
#ifndef RSX_XESS_FG_H
#define RSX_XESS_FG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Loads libxess_fg, creates the context, builds its pipelines and wraps the application's swap chain. On success
 * *swap_chain holds the one the application must present with, and 1 is returned. 0 (with the log saying why) leaves
 * everything as it was. */
int rsx_xess_fg_init(void* device, void* cmd_queue, void** swap_chain, unsigned width, unsigned height,
                     unsigned format);
/* One frame's motion vectors and depth (at the render size) and its picture without the HUD (at the output size),
 * tagged for the present that follows. 1 when tagged. */
int rsx_xess_fg_tag_frame(void* cmd_list, unsigned present_id, void* motion, void* depth, unsigned render_w,
                          unsigned render_h, void* hudless, unsigned out_w, unsigned out_h);
/* The unique id of the present that is about to happen (the library pairs frames by it). */
void rsx_xess_fg_set_present_id(unsigned present_id);
/* What the last present sent: frames (2 when one was generated), generation on, and its result. 1 when read. */
int rsx_xess_fg_present_status(unsigned* frames, int* enabled, int* result);
/* 1 when the library itself says generation is on (its last present status), 0 otherwise. The overlay shows the
 * doubled rate and the (FG) tag only then. */
int rsx_xess_fg_generating(void);
/* XeSS-FG's own wait for this frame (xellSleep), with the same id the generation is given. */
void rsx_xess_fg_sleep(unsigned frame_id);
/* XeLL's stages (xellAddMarkerData): 0 simulation start, 1 simulation end, 2 render submit start, 3 render submit
 * end, 4 present start, 5 present end. All are required by the SDK, each with the frame's id. */
void rsx_xess_fg_marker(unsigned frame_id, int which);
/* The backbuffer region the generation interpolates in (the whole of it), tagged for this present. */
void rsx_xess_fg_tag_backbuffer(void* cmd_list, unsigned present_id, void* res, unsigned w, unsigned h);
/* The frame's constants (identity view/projection, jitter, motion-vector scale, its render time): the sample tags
 * them every frame and the library answers -14 without them. */
void rsx_xess_fg_tag_constants(unsigned present_id, float frame_ms, float jitter_x, float jitter_y);
/* A frame with no motion vectors or no depth was presented without the generation: its next valid frame resets the
 * history (resetHistory = 1). */
void rsx_xess_fg_skip_once(void);
/* 1 while XeSS-FG owns the swap chain and is generating. */
int rsx_xess_fg_on(void);
void rsx_xess_fg_destroy(void);
/* A resize of the chain it wraps: the properties of the new size before ResizeBuffers, and the generation enabled
 * again after it (both as the SDK asks). */
void rsx_xess_fg_before_resize(unsigned w, unsigned h);
void rsx_xess_fg_after_resize(void);
/* The SDK's switch (xefgSwapChainSetEnabled): the supported way to pause the generation (a video, a menu). */
void rsx_xess_fg_set_enabled(int on);

#ifdef __cplusplus
}
#endif

#endif
