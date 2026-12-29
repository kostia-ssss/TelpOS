#include "letters.h"
#include "draw.h"

void draw_glyph(unsigned int x, unsigned int y,
                const unsigned char glyph[8],
                unsigned int color, int scale);
void draw_char(unsigned int x, unsigned int y, char c, unsigned int color, int scale);
void draw_string(unsigned int x, unsigned int y, const char *text, unsigned int color, int scale);