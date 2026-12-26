#include <stddef.h>

unsigned int *framebuffer;
unsigned int screen_width;
unsigned int screen_height;

void init_framebuffer(
    unsigned int *fb,
    unsigned int width,
    unsigned int height
)
{
    framebuffer = fb;
    screen_width = width;
    screen_height = height;
}

void put_pixel(unsigned int x, unsigned int y, unsigned int color)
{
    if (framebuffer == NULL || x >= screen_width || y >= screen_height) return;
    unsigned int index = y * screen_width + x;
    framebuffer[index] = color;
    
}