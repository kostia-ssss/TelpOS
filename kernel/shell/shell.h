#ifndef SHELL_H
#define SHELL_H

#include "../../uefi.h"

void shell_init(struct EFI_RUNTIME_SERVICES *runtime_services);
void shell_handle_char(char c);
void shell_handle_enter(void);

#endif