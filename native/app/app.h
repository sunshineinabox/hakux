/*
 * hakuX native core, the standalone front end's parts (linux_main.c): the HLE
 * GPU's frames presented (through its Vulkan swapchain) and the gamepad.
 * Independent of xemu: it talks to native/core and the HLE GPU's display only.
 */
#ifndef NATIVE_APP_APP_H
#define NATIVE_APP_APP_H

#include "native/core/nc.h"
#include "native/dev/usb.h"
#include "hw/xbox/hle/vk/swapchain.h"

struct SDL_Gamepad;

/* present.c — on the window's thread. */
bool nc_present_init(void);
/* Once per display refresh: the newest frame (or the last one) letterboxed
 * into win, waiting for the panel; false when nothing could be presented
 * (the HLE GPU not up yet, no window). */
bool nc_present_frame(HleWindow *win);
/* The picture's shape on screen: the frame's own (auto: 4:3 for 640x480),
 * 4:3, 16:9 (a widescreen title's anamorphic 640x480), or the whole window. */
enum { NC_ASPECT_AUTO, NC_ASPECT_4_3, NC_ASPECT_16_9, NC_ASPECT_STRETCH };
void nc_present_set_aspect(int mode);
/* The console is set to widescreen: auto shows a 4:3-sized frame as 16:9
 * (a widescreen title renders anamorphic into it). Any thread. */
void nc_present_set_widescreen(bool on);
/* The TV overscan border (3.75% of each edge) of a standard-definition frame
 * left out. */
void nc_present_set_crop(bool on);
/* Every refresh presented, also with nothing new to show (recorders). */
void nc_present_set_repeat(bool on);
/* FXAA over each frame before it's scaled to the window. */
void nc_present_set_fxaa(bool on);
/* A frame smaller than its place in the window: scaled up bilinearly, or by
 * Snapdragon Game Super Resolution (a larger one is always averaged down). */
enum { NC_UPSCALE_BILINEAR, NC_UPSCALE_SGSR };   /* swapchain.h HLE_UPSCALE_*'s */
void nc_present_set_upscale(int mode);
/* Frames the title presented per second over the last half second, their
 * average interval, and the last one's (ms). */
void nc_present_stats(float *fps, float *avg_ms, float *last_ms);
/* A title frame has been on screen (any thread). */
bool nc_present_shown(void);

/* gamepad.c — a modern gamepad's state added to s as the Duke's: face and
 * shoulder buttons fully pressed, the triggers and sticks the furthest of
 * the two. */
void nc_read_gamepad(struct SDL_Gamepad *p, NcPadState *s);

#endif
