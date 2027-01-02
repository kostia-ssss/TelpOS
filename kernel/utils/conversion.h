#ifndef CONVERSION_H
#define CONVERSION_H

#include "../../uefi.h"

char *telpos_int_to_str(int n, char *result);
char *telpos_uintn_to_str(UINTN n, char *result);

#endif