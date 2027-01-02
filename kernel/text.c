#include "text.h"

int cursor_x = 0;
int cursor_y = 0;
int letter_width = 8;
int letter_height = 8;
int letter_scale = 3;
int max_cursor_x = 50;

void draw_glyph(unsigned int x, unsigned int y,
                const unsigned char glyph[8],
                unsigned int color, int scale)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if (glyph[row] & (1u << (7 - col)))
            {
                draw_rect(x + col * scale, y + row * scale, scale, scale, color);
            }
        }
    }
}

void draw_char(unsigned int x, unsigned int y, char c, unsigned int color, int scale)
{
    const unsigned char *glyph = letters[(unsigned char)c - 32];
    draw_glyph(x, y, glyph, color, scale);
}

void draw_string(unsigned int x, unsigned int y, const char *text, unsigned int color, int scale)
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        draw_char(x+(letter_width+1)*scale*i, y, text[i], color, scale);
    }
}

void new_line(void)
{
    cursor_x = 0;
    cursor_y++;
}

void print_char_color(char c, unsigned int color)
{
    draw_char(cursor_x * letter_width * letter_scale, cursor_y * letter_height * letter_scale, c, color, letter_scale);
    cursor_x++;
    if (cursor_x > max_cursor_x) 
    {  
        new_line();
    }
}

void print_char(char c)
{
    print_char_color(c, 0xFFFFFF);
}

void print_color(const char *text, unsigned int color)
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        print_char_color(text[i], color);
    }
}

void print(const char *text)
{
    print_color(text, 0xFFFFFF);
}

void print_ln_color(const char *text, unsigned int color)
{
    print_color(text, color);
    new_line();
}

void print_ln(const char *text)
{
    print_ln_color(text, 0xFFFFFF);
}

void print_spaces(int count)
{
    for (int i = 0; i < count; i++)
    {
        print_char(' ');
    }
    
}

void backspace(void)
{
    if (cursor_x <= 0) return;
    cursor_x--;
    draw_rect(cursor_x * letter_width * letter_scale, cursor_y * letter_height * letter_scale, 
              letter_width * letter_scale, letter_height * letter_scale, BLACK);
}

void debug(const char *message, const char *caption, unsigned int color)
{
    print_color("[", color);
    print_color(caption, color);
    print_color("] ", color);
    print_ln_color(message, color);
}

void clear(void)
{
    clear_screen(BLACK);
    cursor_x = 0;
    cursor_y = 0;
}