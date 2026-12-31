#ifndef GUI_H
#define GUI_H

struct Window 
{
    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
    unsigned int color;
    const char *title;
    unsigned int title_bar_color;
};

void gui_init(void);
void window_draw(struct Window *window);

#endif