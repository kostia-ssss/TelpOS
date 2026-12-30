#include "input_handler.h"
#include "keyboard.h"
#include "../text.h"
#include "../shell/shell.h"

void input_handler_update(void)
{
    enum KeyCode key = keyboard_read();
    if (key == KEY_BACKSPACE)
    {
        shell_handle_char('\b');
        return;
    }
    char c = keyboard_to_ascii(key);
    if (c != '\0') {
        if (c == '\n') shell_handle_enter();
        else shell_handle_char(c);
    }
}