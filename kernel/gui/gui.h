#ifndef GUI_H
#define GUI_H

#include "../input/mouse.h"

struct Window 
{
    int x;
    int y;
    unsigned int width;
    unsigned int height;
    unsigned int color;
    const char *title;
    unsigned int title_bar_color;
    unsigned int close_button_color;
    int is_open;
};

extern struct Window main_window;

void gui_init(void);
void window_draw(struct Window *window);
void gui_update(struct MouseState mouse);

#endif