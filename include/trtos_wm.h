// Window protocol between trtos_wm and its clients. The WM spawns a client with two pipes: the client reads events
// from fd 0 and writes requests to fd 1. Every message is 16 bytes, four u32: type, a, b, c.
#pragma once
#include <stdint.h>

struct trtos_wm_msg { uint32_t type, a, b, c; };

// WM -> client (fd 0)
#define TRTOS_WM_EV_CONFIGURE 1   // a = client area width, b = height. Always the first event; draw nothing before it.
#define TRTOS_WM_EV_CLOSE 2       // the user closed the window: exit
#define TRTOS_WM_EV_BUTTON 3      // a = x, b = y (client area), c = button | TRTOS_WM_PRESSED if pressed
#define TRTOS_WM_EV_KEY 4         // a = key code (see abi.md), c = TRTOS_WM_PRESSED if pressed
#define TRTOS_WM_PRESSED 0x100

// client -> WM (fd 1)
#define TRTOS_WM_REQ_PIXELS 1     // a = first row, b = row count; followed by b * width pixels (RGBA, 4 bytes each)
