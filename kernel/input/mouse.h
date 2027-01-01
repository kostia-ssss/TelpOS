#ifndef MOUSE_H
#define MOUSE_H

#define MOUSE_COMMAND_PORT 0x64
#define MOUSE_ENABLE_AUX 0xA8
#define MOUSE_WRITE_AUX 0xD4

struct MouseState
{
    int x;
    int y;
    int delta_x;
    int delta_y;
    unsigned char buttons;
};

struct MousePacket
{
    unsigned char flags;
    unsigned char x;
    unsigned char y;
};

extern struct MouseState mouse;
extern unsigned char mouse_config;
extern int old_mouse_x;
extern int cursor_drawn;
extern int old_mouse_y;
extern int cursor_draw_x;
extern int cursor_draw_y;

int mouse_packet_read(void);
void mouse_init(void);
int mouse_ready(void);
int mouse_read(void);
int mouse_wait_write(void);
int mouse_wait_aux_read(void);
int mouse_write(unsigned char value);
void mouse_save_background(void);
void mouse_restore_background(void);
void draw_cursor(unsigned int x, unsigned int y);

#endif