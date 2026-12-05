/*
 * ps3recomp -- XeSS over the picture (Intel's temporal upscaler, its DP4a path on non-Intel GPUs)
 *
 * Línea independiente: este módulo es dueño de sus recursos (entrada, profundidad, motion y salida) a los tamaños
 * exactos que declara a XeSS. No comparte nada con FSR (ni fsr3_targets, ni hud_src/hud_out, ni su swapchain).
 * Fase 1: sin HUD-less y sin frame generation; profundidad constante y motion a cero con resetHistory por frame,
 * de modo que el escalado es espacial y no puede dejar estelas ni siluetas.
 */
#ifndef GOWA_RSX_XESS_H
#define GOWA_RSX_XESS_H

#ifdef __cplusplus
extern "C" {
#endif

int rsx_xess_available(void);
/* XeSS-FG (libxess_fg): solo sonda de versión/dispositivo; nada se envuelve (la Fase 2 tiene su propio módulo). */
int rsx_xess_fg_probe(void* device);
/* Crea contexto y recursos propios para esta salida y este tamaño de entrada (preset 0 = auto). 1 cuando está listo;
 * con otro tamaño libera todo y lo hace de nuevo (nunca recicla texturas de un tamaño distinto). */
int rsx_xess_begin(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int preset);
/* El escalado del frame: colour debe medir in_w x in_h (se copia a la entrada propia). depth/out se ignoran: los
 * recursos son del módulo. */
int rsx_xess_scale(void* cmd, void* colour, void* depth, void* out, float jitter_x, float jitter_y, int reset);
/* La textura del último frame escalado, para el compositor del port. */
void* rsx_xess_output(void);
unsigned rsx_xess_render_w(void);
unsigned rsx_xess_render_h(void);
/* Libera recursos y contexto. */
void rsx_xess_end(void);

/* --- API histórica que aún usa el backend mientras se completa la Fase 1 --- */
int rsx_xess_init(void* device, unsigned out_w, unsigned out_h, unsigned in_w, unsigned in_h, int want_quality);
int rsx_xess_preset_input(void* device, unsigned out_w, unsigned out_h, int preset, unsigned* in_w, unsigned* in_h);
int rsx_xess_frame(void* cmd, void* color, void* velocity, void* depth, void* out, float jitter_x, float jitter_y,
                   int reset);
void rsx_xess_destroy(void);

#ifdef __cplusplus
}
#endif

#endif
