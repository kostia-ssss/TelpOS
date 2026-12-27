#include <stddef.h>

unsigned int *framebuffer;
unsigned int screen_width;
unsigned int screen_height;
unsigned int pixels_per_scanline;

int abs(int n) 
{
    if (n >= 0) return n;
    else return -n;
}

void init_framebuffer(
    unsigned int *fb,
    unsigned int width,
    unsigned int height,
    unsigned int px_per_scanline
)
{
    framebuffer = fb;
    screen_width = width;
    screen_height = height;
    pixels_per_scanline = px_per_scanline;
}

void put_pixel(unsigned int x, unsigned int y, unsigned int color)
{
    if (framebuffer == NULL || x >= screen_width || y >= screen_height) return;
    unsigned int index = y * pixels_per_scanline + x;
    framebuffer[index] = color;
}

void draw_rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color) 
{
    for (int j = y; j < y + h; j++)
    {
        for (int i = x; i < x + w; i++)
        {
            put_pixel(i, j, color);
        }
    }
}

void draw_rect_outline(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color)
{
    for (int j = y; j < y + h; j++)
    {
        for (int i = x; i < x + w; i++)
        {
            if (!((j > y && j < y + h - 1) && (i > x && i < x + w - 1)))
            {
                put_pixel(i, j, color);
            }
        }
    }
}

void draw_line(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, unsigned int color)
{
    int dx = abs((int)x2 - (int)x1);
    int dy = abs((int)y2 - (int)y1);
    int error = dx - dy;
    
    int sx, sy;
    if (x1 < x2) sx = 1;
    else sx = -1;
    if (y1 < y2) sy = 1;
    else sy = -1;

    int x = (int)x1;
    int y = (int)y1;
    while (x != x2 || y != y2)
    {
        put_pixel(x, y, color);
        int e2 = 2 * error;
        if (e2 > -dy) 
        {
            error -= dy;
            x += sx;
        }
        if (e2 < dx) 
        {
            error += dx;
            y += sy;
        }
    }
}

void draw_horizontal_line(int x1, int x2, int y, unsigned int color) 
{
    if (x1 > x2)
    {
        int temp = x2;
        x2 = x1;
        x1 = temp;
    }
    for (int i = x1; i <= x2; i++) 
    {
        put_pixel(i, y, color);
    }
}

void plot_circle_points(int cx, int cy, int x, int y, unsigned int color)
{
    put_pixel(cx+x, cy+y, color);
    put_pixel(cx-x, cy+y, color);
    put_pixel(cx+x, cy-y, color);
    put_pixel(cx-x, cy-y, color);
    put_pixel(cx+y, cy+x, color);
    put_pixel(cx-y, cy+x, color);
    put_pixel(cx+y, cy-x, color);
    put_pixel(cx-y, cy-x, color);
}

void plot_circle_lines(int cx, int cy, int x, int y, unsigned int color)
{
    draw_horizontal_line(cx-x, cx+x, cy+y, color);
    draw_horizontal_line(cx-x, cx+x, cy-y, color);
    draw_horizontal_line(cx-y, cx+y, cy+x, color);
    draw_horizontal_line(cx-y, cx+y, cy-x, color);
}

void draw_circle_outline(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color)
{
    int x = 0;
    int y = r;
    int decision = 1 - r;
    while (x <= y)
    {
        plot_circle_points(cx, cy, x, y, color);
        x += 1;
        if (decision < 0)
        {
            decision += 2 * x + 1;
        }
        else 
        {
            y -= 1;
            decision += 2 * (x - y) + 1;
        }
    }
}

void draw_circle(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color)
{
    int x = 0;
    int y = r;
    int decision = 1 - r;
    while (x <= y)
    {
        plot_circle_lines(cx, cy, x, y, color);
        x += 1;
        if (decision < 0)
        {
            decision += 2 * x + 1;
        }
        else 
        {
            y -= 1;
            decision += 2 * (x - y) + 1;
        }
    }
}

void clear_screen(unsigned int color) 
{
    for (int y = 0; y < screen_height; y++)
    {
        for (int x = 0; x < screen_width; x++)
        {
            put_pixel(x, y, color);
        }
    }
}

void kernel_main()
{
    clear_screen(0x00000000);
    draw_circle(100, 100, 50, 0x00FF0000);
}