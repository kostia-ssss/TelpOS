#include <stddef.h>
#include "uefi.h"
#include "letters.h"

unsigned int *framebuffer;
unsigned int screen_width;
unsigned int screen_height;
unsigned int pixels_per_scanline;
UINTN total_usable_pages;

int abs(int n) 
{
    if (n >= 0) return n;
    else return -n;
}

void init_framebuffer(unsigned int *fb, unsigned int width, unsigned int height, unsigned int px_per_scanline)
{
    framebuffer = fb;
    screen_width = width;
    screen_height = height;
    pixels_per_scanline = px_per_scanline;
}

void put_pixel(unsigned int x, unsigned int y, unsigned int color)
{
    if (framebuffer == NULL || x >= screen_width || y >= screen_height) return;
    unsigned int index = y * pixels_per_scanline + x;
    framebuffer[index] = color;
}

void draw_rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color) 
{
    for (int j = y; j < y + h; j++)
    {
        for (int i = x; i < x + w; i++)
        {
            put_pixel(i, j, color);
        }
    }
}

void draw_rect_outline(unsigned int x, unsigned int y, unsigned int w, unsigned int h, unsigned int color)
{
    for (int j = y; j < y + h; j++)
    {
        for (int i = x; i < x + w; i++)
        {
            if (!((j > y && j < y + h - 1) && (i > x && i < x + w - 1)))
            {
                put_pixel(i, j, color);
            }
        }
    }
}

void draw_line(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, unsigned int color)
{
    int dx = abs((int)x2 - (int)x1);
    int dy = abs((int)y2 - (int)y1);
    int error = dx - dy;
    
    int sx, sy;
    if (x1 < x2) sx = 1;
    else sx = -1;
    if (y1 < y2) sy = 1;
    else sy = -1;

    int x = (int)x1;
    int y = (int)y1;
    while (x != x2 || y != y2)
    {
        put_pixel(x, y, color);
        int e2 = 2 * error;
        if (e2 > -dy) 
        {
            error -= dy;
            x += sx;
        }
        if (e2 < dx) 
        {
            error += dx;
            y += sy;
        }
    }
}

void draw_horizontal_line(int x1, int x2, int y, unsigned int color) 
{
    if (x1 > x2)
    {
        int temp = x2;
        x2 = x1;
        x1 = temp;
    }
    for (int i = x1; i <= x2; i++) 
    {
        put_pixel(i, y, color);
    }
}

void plot_circle_points(int cx, int cy, int x, int y, unsigned int color)
{
    put_pixel(cx+x, cy+y, color);
    put_pixel(cx-x, cy+y, color);
    put_pixel(cx+x, cy-y, color);
    put_pixel(cx-x, cy-y, color);
    put_pixel(cx+y, cy+x, color);
    put_pixel(cx-y, cy+x, color);
    put_pixel(cx+y, cy-x, color);
    put_pixel(cx-y, cy-x, color);
}

void plot_circle_lines(int cx, int cy, int x, int y, unsigned int color)
{
    draw_horizontal_line(cx-x, cx+x, cy+y, color);
    draw_horizontal_line(cx-x, cx+x, cy-y, color);
    draw_horizontal_line(cx-y, cx+y, cy+x, color);
    draw_horizontal_line(cx-y, cx+y, cy-x, color);
}

void draw_circle_outline(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color)
{
    int x = 0;
    int y = r;
    int decision = 1 - r;
    while (x <= y)
    {
        plot_circle_points(cx, cy, x, y, color);
        x += 1;
        if (decision < 0)
        {
            decision += 2 * x + 1;
        }
        else 
        {
            y -= 1;
            decision += 2 * (x - y) + 1;
        }
    }
}

void draw_circle(unsigned int cx, unsigned int cy, unsigned int r, unsigned int color)
{
    int x = 0;
    int y = r;
    int decision = 1 - r;
    while (x <= y)
    {
        plot_circle_lines(cx, cy, x, y, color);
        x += 1;
        if (decision < 0)
        {
            decision += 2 * x + 1;
        }
        else 
        {
            y -= 1;
            decision += 2 * (x - y) + 1;
        }
    }
}

void clear_screen(unsigned int color) 
{
    for (int y = 0; y < screen_height; y++)
    {
        for (int x = 0; x < screen_width; x++)
        {
            put_pixel(x, y, color);
        }
    }
}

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

void kernel_main(struct EFI_SYSTEM_TABLE *efi_system_table, EFI_HANDLE image_handle)
{
    struct EFI_BOOT_SERVICES *boot_services = efi_system_table->BootServices;
    EFI_GET_MEMORY_MAP get_memory_map = boot_services->GetMemoryMap;
    EFI_EXIT_BOOT_SERVICES exit_boot_services = boot_services->ExitBootServices;
    int boot_services_exited = 0;
    if (get_memory_map != NULL && exit_boot_services != NULL)
    {
        EFI_ALLOCATE_PAGES allocate_pages = boot_services->AllocatePages;
        UINTN memory_map_size = 0;
        UINTN map_key = 0;
        UINTN descriptor_size = 0;
        UINT32 descriptor_version = 0;
        EFI_STATUS status;
        status = get_memory_map(&memory_map_size, NULL, &map_key, &descriptor_size, &descriptor_version);

        if (status == EFI_BUFFER_TOO_SMALL && allocate_pages != NULL)
        {
            UINTN memory_map_pages = (memory_map_size + EFI_PAGE_SIZE - 1) / EFI_PAGE_SIZE + 1;
            EFI_PHYSICAL_ADDRESS memory_map_address = 0;
            status = allocate_pages(AllocateAnyPages, EfiLoaderData, memory_map_pages, &memory_map_address);

            if (status == EFI_SUCCESS)
            {
                memory_map_size = memory_map_pages * EFI_PAGE_SIZE;
                struct EFI_MEMORY_DESCRIPTOR *memory_map = (struct EFI_MEMORY_DESCRIPTOR *)(UINTN)memory_map_address;
                status = get_memory_map(&memory_map_size, memory_map, &map_key, &descriptor_size, &descriptor_version);

                if (status == EFI_SUCCESS)
                {
                    if (descriptor_size != 0 && descriptor_size >= sizeof(struct EFI_MEMORY_DESCRIPTOR)) { 
                        UINTN descriptor_count = memory_map_size / descriptor_size;
                        total_usable_pages = 0;
                        for (UINTN i = 0; i < descriptor_count; i++)
                        {
                            struct EFI_MEMORY_DESCRIPTOR *descriptor =
                                (struct EFI_MEMORY_DESCRIPTOR *)(
                                    (unsigned char *)memory_map + i * descriptor_size
                                );
                            if (descriptor->Type == EfiConventionalMemory)
                            {
                                total_usable_pages += descriptor->NumberOfPages;
                            }
                        }
                        UINTN bytes = total_usable_pages * 4096;
                        status = exit_boot_services(image_handle, map_key);
                        if (status == EFI_SUCCESS)
                        {
                            boot_services_exited = 1;
                        }
                    }
                }
                else if (status == EFI_BUFFER_TOO_SMALL)
                {

                }
            }
        }
    }

    clear_screen(0x00000000);
    if (boot_services_exited)
    {
        draw_string(100, 100, "Welcome to TelpOS!", 0x00FFFFFF, 3);
    }
    else
    {
        draw_circle(100, 100, 50, 0x00FF0000);
    }
}