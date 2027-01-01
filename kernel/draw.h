#ifndef DRAW_H
#define DRAW_H

#include <stddef.h>

extern unsigned int screen_width;
extern unsigned int screen_height;
extern unsigned int pixels_per_scanline;
extern unsigned int *framebuffer;

void init_framebuffer(unsigned int *fb, unsigned int width, unsigned int height, unsigned int px_per_scanline);
void put_pixel(unsigned int x, unsigned int y, unsigned int color);
void draw_rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color);
void draw_rect_outline(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color, unsigned int line_width);
void draw_line(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, unsigned int color);
void draw_horizontal_line(int x1, int x2, int y, unsigned int color);
void plot_circle_points(int cx, int cy, int x, int y, unsigned int color);
void plot_circle_lines(int cx, int cy, int x, int y, unsigned int color);
void draw_circle_outline(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color);
void draw_circle(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color);
void clear_screen(unsigned int color);

#endif