#include "keyboard.h"
#include "io.h"
#include "../text.h"

int left_shift_pressed = 0;
int right_shift_pressed = 0;
int caps_lock_pressed = 0;
int extended_scancode = 0;

enum KeyCode key_table[128] =
{
    [0x1E] = KEY_A,
    [0x30] = KEY_B,
    [0x2E] = KEY_C,
    [0x20] = KEY_D,
    [0x12] = KEY_E,
    [0x21] = KEY_F,
    [0x22] = KEY_G,
    [0x23] = KEY_H,
    [0x17] = KEY_I,
    [0x24] = KEY_J,
    [0x25] = KEY_K,
    [0x26] = KEY_L,

    [0x32] = KEY_M,
    [0x31] = KEY_N,
    [0x18] = KEY_O,
    [0x19] = KEY_P,
    [0x10] = KEY_Q,
    [0x13] = KEY_R,
    [0x1F] = KEY_S,
    [0x14] = KEY_T,
    [0x16] = KEY_U,
    [0x2F] = KEY_V,
    [0x11] = KEY_W,
    [0x2D] = KEY_X,
    [0x15] = KEY_Y,
    [0x2C] = KEY_Z,
    [0x02] = KEY_1,
    [0x03] = KEY_2,
    [0x04] = KEY_3,
    [0x05] = KEY_4,
    [0x06] = KEY_5,
    [0x07] = KEY_6,
    [0x08] = KEY_7,
    [0x09] = KEY_8,
    [0x0A] = KEY_9,
    [0x0B] = KEY_0,
    [0x0C] = KEY_MINUS,
    [0x0D] = KEY_EQUAL,
    [0x1A] = KEY_LEFT_SQUARE_BRACKET,
    [0x1B] = KEY_RIGHT_SQUARE_BRACKET,
    [0x34] = KEY_DOT,
    [0x33] = KEY_COMA,
    [0x27] = KEY_SEMICOLON,
    [0x28] = KEY_APOSTROPHE,
    [0x29] = KEY_GRAVE,
    [0x2B] = KEY_BACKSLASH,
    [0x35] = KEY_SLASH,
    [0x1C] = KEY_ENTER,
    [0x39] = KEY_SPACE,
    [0x0E] = KEY_BACKSPACE,
    [0x2A] = KEY_LEFT_SHIFT,
    [0x36] = KEY_RIGHT_SHIFT,
    [0x3A] = KEY_CAPS_LOCK,
};

enum KeyCode extended_key_table[128] = 
{
    [0x48] = KEY_ARROW_UP,
    [0x50] = KEY_ARROW_DOWN,
    [0x4B] = KEY_ARROW_LEFT,
    [0x4D] = KEY_ARROW_RIGHT,
};

char key_to_ascii[KEY_COUNT] = 
{
    [KEY_A] = 'a',
    [KEY_B] = 'b',
    [KEY_C] = 'c',
    [KEY_D] = 'd',
    [KEY_E] = 'e',
    [KEY_F] = 'f',
    [KEY_G] = 'g',
    [KEY_H] = 'h',
    [KEY_I] = 'i',
    [KEY_J] = 'j',
    [KEY_K] = 'k',
    [KEY_L] = 'l',
    [KEY_M] = 'm',
    [KEY_N] = 'n',
    [KEY_O] = 'o',
    [KEY_P] = 'p',
    [KEY_Q] = 'q',
    [KEY_R] = 'r',
    [KEY_S] = 's',
    [KEY_T] = 't',
    [KEY_U] = 'u',
    [KEY_V] = 'v',
    [KEY_W] = 'w',
    [KEY_X] = 'x',
    [KEY_Y] = 'y',
    [KEY_Z] = 'z',
    [KEY_0] = '0',
    [KEY_1] = '1',
    [KEY_2] = '2',
    [KEY_3] = '3',
    [KEY_4] = '4',
    [KEY_5] = '5',
    [KEY_6] = '6',
    [KEY_7] = '7',
    [KEY_8] = '8',
    [KEY_9] = '9',
    [KEY_MINUS] = '-',
    [KEY_EQUAL] = '=',
    [KEY_LEFT_SQUARE_BRACKET] = '[',
    [KEY_RIGHT_SQUARE_BRACKET] = ']',
    [KEY_DOT] = '.',
    [KEY_COMA] = ',',
    [KEY_SEMICOLON] = ';',
    [KEY_APOSTROPHE] = '\'',
    [KEY_GRAVE] = '`',
    [KEY_BACKSLASH] = '\\',
    [KEY_SLASH] = '/',
    [KEY_SPACE] = ' ',
    [KEY_ENTER] = '\n',
};

char shift_to_ascii[KEY_COUNT] = 
{
    [KEY_1] = '!',
    [KEY_2] = '@',
    [KEY_3] = '#',
    [KEY_4] = '$',
    [KEY_5] = '%',
    [KEY_6] = '^',
    [KEY_7] = '&',
    [KEY_8] = '*',
    [KEY_9] = '(',
    [KEY_0] = ')',
    [KEY_DOT] = '>',
    [KEY_COMA] = '<',
    [KEY_LEFT_SQUARE_BRACKET] = '{',
    [KEY_RIGHT_SQUARE_BRACKET] = '}',
    [KEY_MINUS] = '_',
    [KEY_EQUAL] = '+',
    [KEY_SEMICOLON] = ':',
    [KEY_APOSTROPHE] = '"',
    [KEY_GRAVE] = '~',
    [KEY_BACKSLASH] = '|',
    [KEY_SLASH] = '?',
};

int keyboard_ready(void)
{
    int status = inb(KEYBOARD_STATUS_PORT);
    return (status & 1) && !(status & 1 << 5);
}

int keyboard_read_scancode(void)
{
    if (keyboard_ready()) return inb(KEYBOARD_DATA_PORT);
    else return -1;
}

int keyboard_is_release(int scancode)
{
    if (scancode & 0x80) return 1;
    else return 0;
}

enum KeyCode keyboard_decode(int scancode)
{
    if (scancode >= 0 && scancode <= 127) return key_table[scancode];
    else return KEY_NONE;
}

char keyboard_to_ascii(enum KeyCode key)
{
    if (key < KEY_NONE || key >= KEY_COUNT) return '\0';
    if ((left_shift_pressed || right_shift_pressed) ^ caps_lock_pressed)
    {
        if (key_to_ascii[key] >= 'a' && key_to_ascii[key] <= 'z') return key_to_ascii[key] - 32;
        if (shift_to_ascii[key] != '\0') return shift_to_ascii[key];
        return key_to_ascii[key];
    }
    else return key_to_ascii[key];
}

enum KeyCode keyboard_read(void)
{
    int scancode = keyboard_read_scancode();
    if (scancode != -1) {
        if (scancode == 0xE0) {
            extended_scancode = 1;
            return KEY_NONE;
        }
        if (extended_scancode == 1) {
            extended_scancode = 0;
            if (keyboard_is_release(scancode)) return KEY_NONE;
            debug("Arrow pressed!", "INPUT", YELLOW);
            return extended_key_table[scancode];
        }
        if (scancode == 0x2A) { 
            left_shift_pressed = 1; 
            return KEY_NONE;
        }
        if (scancode == 0xAA) {
            left_shift_pressed = 0;
            return KEY_NONE;
        } 
        if (scancode == 0x36) {
            right_shift_pressed = 1;
            return KEY_NONE;
        } 
        if (scancode == 0xB6) {
            right_shift_pressed = 0;
            return KEY_NONE;
        } 
        if (scancode == 0x3A) {
            caps_lock_pressed = 1 - caps_lock_pressed;
            return KEY_NONE;
        }
        if (keyboard_is_release(scancode)) return KEY_NONE;
        return keyboard_decode(scancode);
    }
    return KEY_NONE;
}