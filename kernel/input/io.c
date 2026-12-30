#include "io.h"

unsigned char inb(unsigned short port)
{
    unsigned char value;
    __asm__ volatile (
        "inb %1, %0"
        : "=a" (value)
        : "d" (port)
    );
    return value;
}

void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile (
        "outb %0, %1"
        : 
        : "a" (value), "d" (port)
    );
}