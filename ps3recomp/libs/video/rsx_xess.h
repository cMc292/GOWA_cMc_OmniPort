/*
 * ps3recomp -- XeSS over the picture (Intel's temporal upscaler, its DP4a path on non-Intel GPUs)
 *
 * libxess.dll is loaded by name from the executable's folder (the port ships it only when it is built with XeSS):
 * a port without the DLL logs it and keeps FSR. The motion vectors are the ones the FSR 3 module computes, in
 * pixels for XeSS (rsx_fsr3_set_motion_units), the depth is its R32_FLOAT copy, and the output goes to the same
 * HUD-less target the FSR upscaler writes.
 */
#ifndef GOWA_RSX_XESS_H
#define GOWA_RSX_XESS_H

#ifdef __cplusplus
extern "C" {
#endif

int rsx_xess_available(void);
/* 1 when the context is ready for this output size. */
/* want_quality: 0 picks the preset whose input is the one rendered; else an xess_quality_settings_t code, and it
 * is taken only if its input matches (a preset that expects another size samples a corner of the picture). */
int rsx_xess_init(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int want_quality);
/* Records the upscaling pass. 0 when it cannot (no context, no textures). */
int rsx_xess_frame(void* cmd, void* color, void* velocity, void* depth, void* out, float jitter_x, float jitter_y,
                   int reset);
void rsx_xess_destroy(void);

#ifdef __cplusplus
}
#endif

#endif
