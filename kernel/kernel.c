#include <stddef.h>
#include "../uefi.h"
#include "text.h"
#include "draw.h"
#include "colors.h"
#include "input/input_handler.h"
#include "shell/shell.h"

UINTN total_usable_pages;

void kernel_main(struct EFI_SYSTEM_TABLE *efi_system_table, EFI_HANDLE image_handle)
{
    if (efi_system_table == NULL) return;
    struct EFI_BOOT_SERVICES *boot_services = efi_system_table->BootServices;
    if (boot_services == NULL) return;
    EFI_GET_MEMORY_MAP get_memory_map = boot_services->GetMemoryMap;
    EFI_EXIT_BOOT_SERVICES exit_boot_services = boot_services->ExitBootServices;
    struct EFI_RUNTIME_SERVICES *runtime_services = efi_system_table->RuntimeServices;
    if (runtime_services == NULL) return;
    int boot_services_exited = 0;
    if (get_memory_map != NULL && exit_boot_services != NULL && runtime_services->ResetSystem != NULL)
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

    clear_screen(BLACK);
    if (boot_services_exited)
    {
        print_ln("Welcome to TelpOS!");
        debug("Successfully exited Boot Services", "SYSTEM", DARK_BLUE);
        debug("Initialized keyboard input", "SYSTEM", DARK_BLUE);
        shell_init(runtime_services);

        while (1)
        {
            input_handler_update();
        }
    }
    else
    {
        debug("Failed exiting Boot Services", "SYSTEM", LIGHT_RED);
    }
}