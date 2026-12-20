// libtrtos_gfx: the 5x7 bitmap font and small drawing helpers over RGBA pixels (memory order R,G,B,A). Used by the window
// manager, which composes one screen row at a time, and by the toolkit, which draws into a surface.
#pragma once
#include <stdint.h>
#include "trtos_sys.h"

#define TRTOS_GFX_RGB(r, g, b) (0xff000000u | (b) << 16 | (g) << 8 | (r))
#define TRTOS_GFX_GLYPH_W 5       // glyph size in font pixels; the advance is one more (6)
#define TRTOS_GFX_GLYPH_H 7

struct trtos_gfx_surface { uint32_t *px; int w, h; };   // px: w * h pixels, row after row

// One row of w pixels. All of these clip to 0..w. Text is clipped to the row it is asked to draw: y is the row's screen
// position, ty the top of the text; nothing happens if y is outside the text.
TRTOS_API void trtos_gfx_row_fill(uint32_t *row, int w, int x0, int x1, uint32_t color);
TRTOS_API void trtos_gfx_row_text(uint32_t *row, int w, int y, int x, int ty, int scale, const char *s, uint32_t color);

// A whole surface. Everything is clipped to it.
TRTOS_API void trtos_gfx_fill(const struct trtos_gfx_surface *s, int x, int y, int w, int h, uint32_t color);
TRTOS_API void trtos_gfx_text(const struct trtos_gfx_surface *s, int x, int y, int scale, const char *text, uint32_t color);

// Width in pixels of text drawn at scale (no trailing space); the height is TRTOS_GFX_GLYPH_H * scale.
TRTOS_API int trtos_gfx_text_width(const char *text, int scale);
