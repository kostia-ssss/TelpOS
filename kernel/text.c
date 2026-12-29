#include "text.h"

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
        draw_char(x+(8+1)*scale*i, y, text[i], color, scale);
    }
}