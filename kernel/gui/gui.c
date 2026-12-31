#include "gui.h"
#include "../text.h"
#include "../draw.h"
#include "../colors.h"

void gui_init(void)
{
    struct Window main_window;
    main_window.x = 300;
    main_window.y = 200;
    main_window.width = 400;
    main_window.height = 250;
    main_window.color = 0x060606;
    main_window.title_bar_color = 0xAAAAAA;
    main_window.close_button_color = RED;
    main_window.title = "TelpOS First Window";
    main_window.is_open = 1;
    window_draw(&main_window);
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