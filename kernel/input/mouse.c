#include "mouse.h"
#include "io.h"
#include "../draw.h"
#include "../colors.h"

struct MouseState mouse;
unsigned char mouse_config;
unsigned char mouse_packet_index = 0;
unsigned char mouse_packet_buffer[3];
int old_mouse_x;
int old_mouse_y;
int saved_cursor_x;
int saved_cursor_y;
int cursor_drawn = 0;
int cursor_draw_x;
int cursor_draw_y;
unsigned int saved_pixels[17][16];

const unsigned short cursor[17] = 
{
    0b1000000000000000,
    0b1100000000000000,
    0b1010000000000000,
    0b1001000000000000,
    0b1000100000000000,
    0b1000010000000000,
    0b1000001000000000,
    0b1000000100000000,
    0b1000000010000000,
    0b1000000001000000,
    0b1000001111100000,
    0b1001001000000000,
    0b1010100100000000,
    0b1100100100000000,
    0b1000010010000000,
    0b0000010010000000,
    0b0000001100000000,
};

int mouse_ready(void) 
{
    unsigned char status = inb(MOUSE_COMMAND_PORT);
    return (status & 1) && (status & 1 << 5);
}

int mouse_read(void)
{
    if (!mouse_ready()) return -1;
    return inb(0x60);
}

int mouse_wait_write(void)
{
    int i = 0;
    int max = 100000;

    while (i < max)
    {
        if (!(inb(MOUSE_COMMAND_PORT) & (1 << 1)))
        {
            return 1;
        }
        i++;
    }
    return 0;
}

int mouse_wait_read(void)
{
    int i = 0;
    int max = 100000;

    while (i < max)
    {
        if (inb(0x64) & 1)
        {
            return 1;
        }
        i++;
    }
    return 0;
}

int mouse_wait_aux_read(void)
{
    int i = 0;
    int max = 100000;

    while (i < max)
    {
        unsigned char status = inb(0x64);
        if ((status & 1) && (status & 1 << 5)) return 1;
        i++;
    }
    return 0;
}

int mouse_write(unsigned char value)
{
    if (mouse_wait_write())
    {
        outb(MOUSE_COMMAND_PORT, MOUSE_WRITE_AUX);
        if (mouse_wait_write()) {
            outb(0x60, value);
            return 1;
        }
    }
    return 0;
}

int mouse_packet_read(void)
{
    if (!mouse_ready()) return 0;
    int value = mouse_read();
    if (value == -1) return 0;

    if (!(value & (1 << 3)) && mouse_packet_index == 0) return 0;

    mouse_packet_buffer[mouse_packet_index] = value;
    mouse_packet_index++;

    if (mouse_packet_index > 2)
    {
        mouse_packet_index = 0;
        if (mouse_packet_buffer[0] & 0xC0) return 0;
        mouse.buttons = mouse_packet_buffer[0] & 0x07; 
        signed char bytes = mouse_packet_buffer[1];
        mouse.delta_x = bytes;
        bytes = mouse_packet_buffer[2];
        mouse.delta_y = bytes;

        if (cursor_drawn == 1) {
            mouse_restore_background();
            cursor_drawn = 0;
        }

        old_mouse_x = mouse.x;
        old_mouse_y = mouse.y;

        mouse.x += mouse.delta_x;
        mouse.y -= mouse.delta_y;

        int cursor_x0;
        int cursor_y0;

        if (mouse.x < 0) mouse.x = 0;
        if (mouse.x >= screen_width) mouse.x = screen_width - 1;
        if (mouse.y < 0) mouse.y = 0;
        if (mouse.y >= screen_height) mouse.y = screen_height - 1;

        cursor_x0 = mouse.x;
        cursor_y0 = mouse.y;

        if (cursor_x0 + 16 > screen_width) cursor_x0 = screen_width - 16;
        if (cursor_y0 + 17 > screen_height) cursor_y0 = screen_height - 17;

        cursor_draw_x = cursor_x0;
        cursor_draw_y = cursor_y0;

        saved_cursor_x = cursor_x0;
        saved_cursor_y = cursor_y0;

        return 1;
    }

    return 0;
}

void draw_cursor(unsigned int x, unsigned int y)
{
    for (int row = 0; row < 17; row++)
    {
        for (int col = 0; col < 16; col++)
        {
            if (cursor[row] & (1u << (15 - col)))
            {
                put_pixel(x + col, y + row, WHITE);
            }
        }
    }
}

void mouse_save_background(void)
{
    for (int y = 0; y < 17; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            saved_pixels[y][x] = framebuffer[(saved_cursor_y + y)*pixels_per_scanline + (saved_cursor_x + x)];
        }
    }
}

void mouse_restore_background(void)
{
    for (int y = 0; y < 17; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            framebuffer[(saved_cursor_y + y)*pixels_per_scanline + (saved_cursor_x + x)] = saved_pixels[y][x];
        }
    }
}

void mouse_init(void)
{
    mouse.x = screen_width / 2;
    mouse.y = screen_height / 2;
    if (!mouse_wait_write()) return;
    outb(MOUSE_COMMAND_PORT, MOUSE_ENABLE_AUX);
    if (!mouse_wait_write()) return;
    outb(MOUSE_COMMAND_PORT, 0x20);

    if (mouse_wait_read()) 
    {
        mouse_config = inb(0x60);
        mouse_config &= ~(1 << 1);
        mouse_config &= ~(1 << 5);
    }
    else return;
    if (!mouse_wait_write()) return;
    outb(MOUSE_COMMAND_PORT, 0x60);
    if (!mouse_wait_write()) return;
    outb(0x60, mouse_config);

    if (!mouse_write(0xF6)) return;
    if (!mouse_wait_aux_read()) return;
    int response = mouse_read();
    if (response != 0xFA) return;

    if (!mouse_write(0xF4)) return;
    if (!mouse_wait_aux_read()) return;
    response = mouse_read();
    if (response != 0xFA) return;
}