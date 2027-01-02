#include "shell.h"
#include "../text.h"
#include "../utils/conversion.h"
#include "../system/system.h"

char input_buffer[128];
int input_index = 0;
struct EFI_RUNTIME_SERVICES *system_runtime_services;
const char *version = "0.3.6"; // TODO change versions regulary
extern UINTN total_usable_pages;
UINTN bytes;
UINTN MiB;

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

int string_compare_n(const char *c1, const char *c2, int n)
{
    int i = 0;
    while (*c1 == *c2 && *c1 != '\0' && *c2 != '\0' && i < n)
    {
        c1++;
        c2++;
        i++;
    }
    if (*c1 == *c2 || i >= n) return 0;
    else return 1;
}

void shell_init(struct EFI_RUNTIME_SERVICES *runtime_services)
{
    system_runtime_services = runtime_services;
    bytes = total_usable_pages * 4096;
    MiB = bytes / 1048576;
    debug("TelpOS Shell initialized", "SHELL", LIGHT_BLUE);
    print_ln("Welcome to TelpOS!");
    print("TelpOS shell version: ");
    print_ln_color(version, GOLD);
    print("telpos ~ > ");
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
        print_ln_color("===AVAILABLE COMMANDS===", DARK_GREEN);
        print_color("help", LIME);
        print_ln_color(" - shows commands", GOLD);
        print_color("version", TURQUOISE);
        print_ln_color(" - shows version of shell", ORANGE);
        print_color("clear", LIME);
        print_ln_color(" - clears screen", GOLD);
        print_color("about", TURQUOISE);
        print_ln_color(" - shows info about TelpOS", ORANGE);
        print_color("reboot", LIME);
        print_ln_color(" - reboots system", GOLD);
        print_color("echo", TURQUOISE);
        print_ln_color(" - prints text", ORANGE);
        print_color("sysinfo", LIME);
        print_ln_color(" - shows system info", GOLD);
    }
    else if (string_compare(command, "version") == 0)
    {
        print("Version: ");
        print_color(version, GOLD);
        print(" Last updated: ");
        print_ln_color("02.01.2027", GOLD);
    }
    else if (string_compare(command, "reboot") == 0)
    {
        system_reboot(system_runtime_services);
    }
    else if (string_compare(command, "about") == 0)
    {
        print_ln("TelpOS");
        print_ln("User controls own system, not system user.");
        print_ln("A custom operating system written in C.");
    }
    else if (string_compare_n(command, "echo ", 5) == 0)
    {
        print_ln(command + 5);
    }
    else if (string_compare(command, "clear") == 0)
    {
        clear();
    }
    else if (string_compare(command, "sysinfo") == 0)
    {
        char res[32];
        print_color("OS:", LIGHT_RED);
        print_spaces(14 - 3);
        print_ln("TelpOS");

        print_color("Shell version:", LIGHT_RED);
        print_spaces(14 - 13);
        print_ln(version);

        print_color("Memory:", LIGHT_RED);
        print_spaces(14 - 7);
        print(telpos_uintn_to_str(MiB, res));
        print_ln(" MB");

        print_color("Architecture:", LIGHT_RED);
        print_spaces(14 - 13);
        print_ln("x86_64");
    }
    else
    {
        print_color(command, LIGHT_RED);
        print_ln_color(" is not recognizable command! Type 'help' to see available commands", LIGHT_RED);
    }
}

void shell_handle_enter(void)
{
    input_buffer[input_index] = '\0';
    new_line();
    shell_parse_command(input_buffer);
    input_index = 0;
    print("telpos ~ > ");
}