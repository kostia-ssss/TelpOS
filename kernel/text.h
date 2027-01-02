#ifndef TEXT_H
#define TEXT_H

#include "letters.h"
#include "draw.h"
#include "colors.h"

void draw_glyph(unsigned int x, unsigned int y,
                const unsigned char glyph[8],
                unsigned int color, int scale);
void draw_char(unsigned int x, unsigned int y, char c, unsigned int color, int scale);
void draw_string(unsigned int x, unsigned int y, const char *text, unsigned int color, int scale);
void print_char(char c);
void print(const char *text);
void print_color(const char *text, unsigned int color);
void print_ln(const char *text);
void print_ln_color(const char *text, unsigned int color);
void print_spaces(int count);
void debug(const char *message, const char *caption, unsigned int color);
void new_line(void);
void backspace(void);
void clear(void);

#endif