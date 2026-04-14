#include "../include/gfx.h"
#include "../include/font.h"

#define MULTIBOOT2_MAGIC 0x36D76289
#define MB2_TAG_TYPE_END 0
#define MB2_TAG_TYPE_FRAMEBUFFER 8

typedef struct {
    uint32_t total_size;
    uint32_t reserved;
} mb2_info_t;

typedef struct {
    uint32_t type;
    uint32_t size;
} mb2_tag_t;

typedef struct {
    uint32_t type;
    uint32_t size;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t framebuffer_bpp;
    uint8_t framebuffer_type;
    uint16_t reserved;
} __attribute__((packed)) mb2_tag_framebuffer_t;

static framebuffer_t fb;

static uint32_t align8(uint32_t x) {
    return (x + 7) & ~7U;
}

framebuffer_t* gfx_fb(void) {
    return &fb;
}

int gfx_init(uint32_t magic, uint32_t mb2_addr) {
    if (magic != MULTIBOOT2_MAGIC) return 0;

    mb2_info_t* info = (mb2_info_t*)mb2_addr;
    uint32_t offset = 8;

    while (offset < info->total_size) {
        mb2_tag_t* tag = (mb2_tag_t*)(mb2_addr + offset);

        if (tag->type == MB2_TAG_TYPE_END) break;

        if (tag->type == MB2_TAG_TYPE_FRAMEBUFFER) {
            mb2_tag_framebuffer_t* f = (mb2_tag_framebuffer_t*)tag;
            fb.addr = (uint32_t)f->framebuffer_addr;
            fb.pitch = f->framebuffer_pitch;
            fb.width = f->framebuffer_width;
            fb.height = f->framebuffer_height;
            fb.bpp = f->framebuffer_bpp;
            return 1;
        }

        offset += align8(tag->size);
    }

    return 0;
}

void gfx_putpixel(int x, int y, uint32_t color) {
    if (x < 0 || y < 0) return;
    if ((uint32_t)x >= fb.width || (uint32_t)y >= fb.height) return;

    uint8_t* base = (uint8_t*)fb.addr;
    uint32_t* pixel = (uint32_t*)(base + y * fb.pitch + x * 4);
    *pixel = color;
}

void gfx_clear(uint32_t color) {
    for (uint32_t y = 0; y < fb.height; y++) {
        for (uint32_t x = 0; x < fb.width; x++) {
            gfx_putpixel((int)x, (int)y, color);
        }
    }
}

void gfx_fill_rect(int x, int y, int w, int h, uint32_t color) {
    for (int yy = 0; yy < h; yy++) {
        for (int xx = 0; xx < w; xx++) {
            gfx_putpixel(x + xx, y + yy, color);
        }
    }
}

void gfx_draw_rect(int x, int y, int w, int h, uint32_t color) {
    for (int i = 0; i < w; i++) {
        gfx_putpixel(x + i, y, color);
        gfx_putpixel(x + i, y + h - 1, color);
    }
    for (int i = 0; i < h; i++) {
        gfx_putpixel(x, y + i, color);
        gfx_putpixel(x + w - 1, y + i, color);
    }
}

static void gfx_draw_char(int x, int y, char c, uint32_t fg, uint32_t bg) {
    const uint8_t* glyph = font8x8_get(c);

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            uint32_t color = (glyph[row] & (1 << (7 - col))) ? fg : bg;
            gfx_putpixel(x + col, y + row, color);
        }
    }
}

void gfx_draw_text(int x, int y, const char* s, uint32_t fg, uint32_t bg) {
    while (*s) {
        gfx_draw_char(x, y, *s, fg, bg);
        x += 8;
        s++;
    }
}
