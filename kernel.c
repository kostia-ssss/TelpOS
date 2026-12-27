#include <stddef.h>

unsigned int *framebuffer;
unsigned int screen_width;
unsigned int screen_height;
unsigned int pixels_per_scanline;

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
    clear_screen(0x00FFCC00);
}