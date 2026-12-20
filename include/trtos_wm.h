// Window protocol between trtos_wm and its clients. The WM spawns a client with two pipes: the client reads events
// from fd 0 and writes requests to fd 1. Every message is 16 bytes, four u32: type, a, b, c.
#pragma once
#include <stdint.h>
#include "trtos_sys.h"

struct trtos_wm_msg { uint32_t type, a, b, c; };

// WM -> client (fd 0)
#define TRTOS_WM_EV_CONFIGURE 1   // a = client area width, b = height, c = the WM's UI unit in pixels. Always the first event;
                                  // draw nothing before it. Sent again whenever the window is resized (by the user, or a popup's
                                  // own TRTOS_WM_REQ_RESIZE): lay out again and send the whole window.
#define TRTOS_WM_EV_CLOSE 2       // the user closed the window: exit
#define TRTOS_WM_EV_BUTTON 3      // a = x, b = y (client area), c = button | TRTOS_WM_PRESSED if pressed
#define TRTOS_WM_EV_KEY 4         // a = key code (see abi.md), c = TRTOS_WM_PRESSED if pressed
#define TRTOS_WM_EV_MOTION 5      // a = x, b = y (client area): the pointer moved inside the client area, or just entered it
#define TRTOS_WM_EV_LEAVE 6       // the pointer left the client area (or the window went away under it)
#define TRTOS_WM_EV_FOCUS 7       // a = 1: the window gained keyboard focus, 0: it lost it. Sent after CONFIGURE.
#define TRTOS_WM_EV_WINDOW 8      // (panel only) a normal window's state, for the panel's tabs: a = slot (bits 0-3) | exists << 4 |
                                  // focused << 5 | title chars 8-10 << 8, b = title chars 0-3, c = chars 4-7 (see trtos_wm_title_unpack).
                                  // Sent for every slot (0..TRTOS_WM_MAX_WINDOWS-1) after each change: open, close, focus. Each event
                                  // replaces what the panel knew of that slot. The WM resends until the panel's pipe has taken them all.
#define TRTOS_WM_PRESSED 0x100
#define TRTOS_WM_MAX_WINDOWS 4    // normal windows at once; slots 0..3
#define TRTOS_WM_TITLE_MAX 11     // characters of a title that reach the panel

#define TRTOS_WM_MAX_CW 480       // largest client area the WM will configure, in pixels
#define TRTOS_WM_MAX_CH 300
#define TRTOS_WM_MIN_CW 80        // smallest client area the user can resize a window to
#define TRTOS_WM_MIN_CH 60
#define TRTOS_WM_MAX_PX 393216    // most pixels in any client area (the panel is the widest: a screen wide); clients size buffers by this
#define TRTOS_WM_PATH_MAX 127     // longest program path a client may ask the WM to start
#define TRTOS_WM_PANEL_PATH "/bin/trtos_panel"   // the WM starts this at boot as the panel (see docs/wm.md)

// client -> WM (fd 1)
#define TRTOS_WM_REQ_PIXELS 1     // a = first row, b = row count, c = width; followed by b * c pixels (RGBA, 4 bytes each).
                                  // c is the width the pixels were made for: if the window has been resized since, they are dropped.

// Shell requests. From a client that may not send one they end the connection. A LAUNCH/POPUP header is followed by a bytes
// of path (absolute, no NUL), at most TRTOS_WM_PATH_MAX.
#define TRTOS_WM_REQ_LAUNCH 2     // (panel, popup) a = path length: start the program in a normal, decorated window
#define TRTOS_WM_REQ_POPUP 3      // (panel only) a = path length, b = x | y << 16, c = w | h << 16 (each i16/u16): start the program in a
                                  // frameless popup of that initial size. (x, y) is the popup's bottom-left corner, relative to the
                                  // requesting window's client area; it opens upward from there. One popup at a time: a new one
                                  // replaces the old. It is invisible until its first pixels arrive, gets keyboard focus, and is
                                  // closed by Escape or by a click outside it (that click is not passed on).
#define TRTOS_WM_REQ_FOCUS 5      // (panel only) a = slot: raise and focus that window (ignored if there is none)
#define TRTOS_WM_REQ_RESIZE 4     // (popup only) a = w, b = h: a popup sets its own size (clamped to the screen and to MAX_CW x MAX_CH); its
                                  // bottom-left corner stays put. The WM answers with CONFIGURE.

// Send a LAUNCH or POPUP request (header and path in one write, so it cannot be split). b, c: the header's b and c (0 for LAUNCH).
// Returns 0, or -1 if the path is empty, too long or the write failed.
static inline int trtos_wm_send_path(uint32_t type, uint32_t b, uint32_t c, const char *path) {
    char msg[16 + TRTOS_WM_PATH_MAX];
    int n = 0;
    while (n <= TRTOS_WM_PATH_MAX && path[n]) n++;
    if (n == 0 || n > TRTOS_WM_PATH_MAX) return -1;
    uint32_t head[4] = {type, (uint32_t)n, b, c};
    __builtin_memcpy(msg, head, 16);
    __builtin_memcpy(msg + 16, path, n);
    return SYS(write, 1, msg, 16 + n) == 16 + n ? 0 : -1;
}

// A title travels in an EV_WINDOW event's a (top 3 bytes), b and c: TRTOS_WM_TITLE_MAX characters, cut or NUL padded.
static inline void trtos_wm_title_pack(const char *title, uint32_t *a, uint32_t *b, uint32_t *c) {
    char t[12] = {0};
    for (int i = 0; i < TRTOS_WM_TITLE_MAX && title[i]; i++) t[i] = title[i];
    uint32_t x, y, z = 0;
    __builtin_memcpy(&x, t, 4);
    __builtin_memcpy(&y, t + 4, 4);
    __builtin_memcpy((char *)&z + 1, t + 8, 3);
    *b = x;
    *c = y;
    *a |= z;
}
static inline void trtos_wm_title_unpack(const struct trtos_wm_msg *m, char out[TRTOS_WM_TITLE_MAX + 1]) {
    uint32_t z = m->a & 0xffffff00;
    __builtin_memcpy(out, &m->b, 4);
    __builtin_memcpy(out + 4, &m->c, 4);
    __builtin_memcpy(out + 8, (char *)&z + 1, 3);
    out[TRTOS_WM_TITLE_MAX] = 0;
}
