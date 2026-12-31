#include "input_handler.h"
#include "keyboard.h"
#include "../text.h"
#include "mouse.h"

void input_handler_update(void)
{
    enum KeyCode key = keyboard_read();
    if (key == KEY_BACKSPACE)
    {
        backspace();
        return;
    }
    char c = keyboard_to_ascii(key);
    if (c != '\0') {
        if (c == '\n') new_line();
        else print_char(c);
    }

    mouse_packet_read();
}