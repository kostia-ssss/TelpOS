#include "gui.h"
#include "../draw.h"

void gui_init(void)
{
    struct Window main_window;
    main_window.x = 300;
    main_window.y = 200;
    main_window.width = 400;
    main_window.height = 250;
    main_window.color = 0x060606;
    window_draw(&main_window);
}

void window_draw(struct Window *window)
{
    draw_rect(window->x, window->y, window->width, window->height, window->color);
    draw_rect_outline(window->x, window->y, window->width, window->height, window->color+0x040404, 5);
}