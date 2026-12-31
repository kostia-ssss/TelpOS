#include "input_handler.h"
#include "keyboard.h"
#include "../text.h"
#include "../draw.h"
#include "mouse.h"
#include "../colors.h"

void input_handler_update(void)
{
    enum KeyCode key = keyboard_read();
    if (key == KEY_BACKSPACE)
    {
        backspace();
    }
    char c = keyboard_to_ascii(key);
    if (c != '\0') {
        if (c == '\n') new_line();
        else print_char(c);
    }

    if (mouse_packet_read()) {
        draw_circle(mouse.x, mouse.y, 5, WHITE);
        cursor_drawn = 1;
    }
}