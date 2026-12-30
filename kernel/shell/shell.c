#include "shell.h"
#include "../text.h"

char input_buffer[128];
int input_index = 0;

int string_compare(const char *c1, const char *c2)
{
    while (*c1 == *c2 && *c1 != '\0' && *c2 != '\0')
    {
        c1++;
        c2++;
    }
    if (*c1 == *c2) return 0;
    else return 1;
}

void shell_init(void)
{
    debug("TelpOS Shell initialized", "SHELL", CYAN);
    print("telpos> ");
}

void shell_handle_char(char c)
{
    if (c == '\b')
    {
        if (input_index == 0) return;
        input_index--;
        input_buffer[input_index] = '\0';
        backspace();
        return;
    }
    if (input_index >= 127) return;
    print_char(c);
    input_buffer[input_index] = c;
    input_index++;
}

void shell_parse_command(const char *command)
{
    if (string_compare(command, "") == 0) return;
    else if (string_compare(command, "help") == 0)
    {
        print_ln("Available commands: help");
    }
    else
    {
        print_color(command, RED);
        print_ln_color(" is not recognizable command! Type 'help' to see available commands", RED);
    }
}

void shell_handle_enter(void)
{
    input_buffer[input_index] = '\0';
    new_line();
    shell_parse_command(input_buffer);
    input_index = 0;
    print("telpos> ");
}