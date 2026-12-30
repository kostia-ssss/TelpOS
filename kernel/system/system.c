#include "system.h"

void system_reboot(struct EFI_RUNTIME_SERVICES *runtime_services)
{
    runtime_services->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
}