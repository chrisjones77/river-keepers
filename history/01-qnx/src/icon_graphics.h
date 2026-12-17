#ifndef WRBG_GRAPHICS_H
#define WRBG_GRAPHICS_H
#define G_WIDTH 320
#define G_HEIGHT 240
extern void (*graphics_yield)(void);
extern unsigned char graphics_pixels[19200];
void graphics_clear(void);
void graphics_pixel(int x, int y, int colour);
void graphics_line(int x1, int y1, int x2, int y2, int colour);
void graphics_box(int x, int y, int w, int h, int colour);
void graphics_text(int x, int y, const char *text, int colour);
void graphics_scaled_text(int x,int y,const char *s,int scale,int c);
#endif
