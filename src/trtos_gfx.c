// libtrtos_gfx, see trtos_gfx.h.
#include "trtos_gfx.h"
#include "trtos_font.h"

TRTOS_API void trtos_gfx_row_fill(uint32_t *row, int w, int x0, int x1, uint32_t color) {
    if (x0 < 0) x0 = 0;
    if (x1 > w) x1 = w;
    for (int x = x0; x < x1; x++) row[x] = color;
}

TRTOS_API void trtos_gfx_row_text(uint32_t *row, int w, int y, int x, int ty, int scale, const char *s, uint32_t color) {
    if (y < ty || y >= ty + TRTOS_GFX_GLYPH_H * scale) return;
    int gy = (y - ty) / scale;
    for (; *s; s++, x += (TRTOS_GFX_GLYPH_W + 1) * scale) {
        uint8_t bits = trtos_glyph(*s)[gy];
        for (int gx = 0; gx < TRTOS_GFX_GLYPH_W; gx++)
            if (bits >> (TRTOS_GFX_GLYPH_W - 1 - gx) & 1) trtos_gfx_row_fill(row, w, x + gx * scale, x + (gx + 1) * scale, color);
    }
}

TRTOS_API void trtos_gfx_fill(const struct trtos_gfx_surface *s, int x, int y, int w, int h, uint32_t color) {
    for (int r = y < 0 ? 0 : y; r < y + h && r < s->h; r++) trtos_gfx_row_fill(s->px + r * s->w, s->w, x, x + w, color);
}

TRTOS_API void trtos_gfx_text(const struct trtos_gfx_surface *s, int x, int y, int scale, const char *text, uint32_t color) {
    for (int r = y < 0 ? 0 : y; r < y + TRTOS_GFX_GLYPH_H * scale && r < s->h; r++)
        trtos_gfx_row_text(s->px + r * s->w, s->w, r, x, y, scale, text, color);
}

TRTOS_API int trtos_gfx_text_width(const char *text, int scale) {
    int n = 0;
    while (text[n]) n++;
    return n ? (n * (TRTOS_GFX_GLYPH_W + 1) - 1) * scale : 0;
}
