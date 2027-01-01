#include "gui.h"
#include "../text.h"
#include "../draw.h"
#include "../colors.h"
#include "../input/mouse.h"

struct Window main_window;
int window_dragging = 0;
int drag_offset_x = 0;
int drag_offset_y = 0;
int was_left_pressed = 0;
int old_window_x = 0;
int old_window_y = 0;
unsigned int window_saved_pixels[250][400];

void window_save_background(void)
{
    for (int y = 0; y < 250; y++)
    {
        for (int x = 0; x < 400; x++)
        {
            window_saved_pixels[y][x] = framebuffer[(main_window.y + y)*pixels_per_scanline + (main_window.x + x)];
        }
    }
}

void window_restore_background(void)
{
    for (int y = 0; y < 250; y++)
    {
        for (int x = 0; x < 400; x++)
        {
            framebuffer[(old_window_y + y)*pixels_per_scanline + (old_window_x + x)] = window_saved_pixels[y][x];
        }
    }
}

void gui_update(struct MouseState mouse)
{
    if ((mouse.buttons & 1) && !was_left_pressed) 
    {
        if ((mouse.x >= main_window.x && mouse.x <= main_window.x + main_window.width - 30) && (mouse.y >= main_window.y && mouse.y <= main_window.y + 30))
        {
            window_dragging = 1;
            drag_offset_x = mouse.x - main_window.x;
            drag_offset_y = mouse.y - main_window.y;
        }
        if ((mouse.x >= main_window.x + main_window.width - 30 && mouse.x <= main_window.x + main_window.width) && (mouse.y >= main_window.y && mouse.y <= main_window.y + 30))
        {
            old_window_x = main_window.x;
            old_window_y = main_window.y;
            main_window.is_open = 0;
            window_restore_background();
        }
    }
    if (!(mouse.buttons & 1)) window_dragging = 0;

    if (window_dragging)
    {
        old_window_x = main_window.x;
        old_window_y = main_window.y;
        main_window.x = mouse.x - drag_offset_x;
        main_window.y = mouse.y - drag_offset_y;
        if (main_window.x >= screen_width - main_window.width) main_window.x = screen_width - main_window.width;
        if (main_window.y >= screen_height - main_window.height) main_window.y = screen_height - main_window.height;
        if (main_window.x < 0) main_window.x = 0;
        if (main_window.y < 0) main_window.y = 0;
        window_restore_background();
        window_save_background();
        window_draw(&main_window);
    }

    was_left_pressed = mouse.buttons & 1;
}

void window_draw(struct Window *window)
{
    if (!window->is_open) return;
    draw_rect(window->x, window->y, window->width, window->height, window->color);
    draw_rect(window->x, window->y, window->width, 30, window->title_bar_color);
    draw_rect(window->x + window->width - 30, window->y, 30, 30, window->close_button_color);
    draw_line(window->x + window->width - 20, window->y + 10, window->x + window->width - 10, window->y + 20, WHITE);
    draw_line(window->x + window->width - 10, window->y + 10, window->x + window->width - 20, window->y + 20, WHITE);
    draw_string(window->x + 10, window->y + 8, window->title, WHITE, 2);
    draw_rect_outline(window->x, window->y, window->width, window->height, window->color+0x040404, 5);
}

void gui_init(void)
{
    main_window.x = 300;
    main_window.y = 200;
    main_window.width = 400;
    main_window.height = 250;
    main_window.color = 0x060606;
    main_window.title_bar_color = 0xAAAAAA;
    main_window.close_button_color = RED;
    main_window.title = "TelpOS First Window";
    main_window.is_open = 1;

    window_save_background();
    window_draw(&main_window);
}