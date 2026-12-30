#ifndef UEFI_H
#define UEFI_H

#include <stddef.h>

typedef unsigned long long UINT64;
typedef unsigned int UINT32;
typedef unsigned short UINT16;
typedef UINT16 CHAR16;
typedef unsigned long long UINTN;
typedef UINTN EFI_TPL;
typedef void *EFI_HANDLE;
typedef UINTN EFI_STATUS;
typedef UINT64 EFI_PHYSICAL_ADDRESS;
typedef UINT32 EFI_ALLOCATE_TYPE;
typedef UINT32 EFI_MEMORY_TYPE;

#define EFI_BUFFER_TOO_SMALL 0x8000000000000005
#define EFI_SUCCESS 0
#define AllocateAnyPages 0
#define EfiLoaderData 2
#define EFI_PAGE_SIZE 4096
#define EfiConventionalMemory 7

struct EFI_TABLE_HEADER
{
    UINT64 HeaderSignature;
    UINT32 HeaderRevision;
    UINT32 HeaderSize;
    UINT32 HeaderCRC32;
    UINT32 HeaderReserved;
};

enum EFI_RESET_TYPE
{
    EfiResetCold,
    EfiResetWarm,
    EfiResetShutdown,
    EfiResetPlatformSpecific,
};

struct EFI_MEMORY_DESCRIPTOR
{
    EFI_MEMORY_TYPE Type;
    EFI_PHYSICAL_ADDRESS PhysicalStart;
    UINT64 VirtualStart;
    UINT64 NumberOfPages;
    UINT64 Attribute;
};

typedef EFI_TPL (*EFI_RAISE_TPL)(EFI_TPL NewTpl);
typedef void (*EFI_RESTORE_TPL)(EFI_TPL NewTpl);
typedef EFI_STATUS (*EFI_ALLOCATE_PAGES)(EFI_ALLOCATE_TYPE Type, EFI_MEMORY_TYPE MemoryType, UINTN Pages, EFI_PHYSICAL_ADDRESS *Memory);
typedef EFI_STATUS (*EFI_FREE_PAGES)(EFI_PHYSICAL_ADDRESS Memory, UINTN Pages);
typedef EFI_STATUS (*EFI_GET_MEMORY_MAP)(UINTN *MemoryMapSize, struct EFI_MEMORY_DESCRIPTOR *MemoryMap, 
                    UINTN *MapKey, UINTN *DescriptorSize, UINT32 *DescriptorVersion);
typedef EFI_STATUS (*EFI_EXIT_BOOT_SERVICES)(EFI_HANDLE ImageHandle, UINTN MapKey);
typedef void (*EFI_RESET_SYSTEM)(enum EFI_RESET_TYPE ResetType, EFI_STATUS ResetStatus, UINTN DataSize, CHAR16 *ResetData);

struct EFI_RUNTIME_SERVICES
{
    struct EFI_TABLE_HEADER Hdr;
    void *Reserved[10];
    EFI_RESET_SYSTEM ResetSystem;
};

struct EFI_SYSTEM_TABLE
{
    struct EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    void *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    void *ConOut;
    EFI_HANDLE StandardErrorHandle;
    void *StdErr;
    struct EFI_RUNTIME_SERVICES *RuntimeServices;
    void *BootServices;
};

struct EFI_BOOT_SERVICES
{
    struct EFI_TABLE_HEADER Hdr;
    EFI_RAISE_TPL RaiseTPL;
    EFI_RESTORE_TPL RestoreTPL;
    EFI_ALLOCATE_PAGES AllocatePages;
    EFI_FREE_PAGES FreePages;
    EFI_GET_MEMORY_MAP GetMemoryMap;
    UINTN Reserved[21];
    EFI_EXIT_BOOT_SERVICES ExitBootServices;
};

_Static_assert(
    offsetof(struct EFI_SYSTEM_TABLE, FirmwareVendor) == 0x18,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_SYSTEM_TABLE, ConOut) == 0x40,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_SYSTEM_TABLE, BootServices) == 0x60,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, RaiseTPL) == 0x18,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, RestoreTPL) == 0x20,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, AllocatePages) == 0x28,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, FreePages) == 0x30,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, GetMemoryMap) == 0x38,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_MEMORY_DESCRIPTOR, PhysicalStart) == 0x08,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_MEMORY_DESCRIPTOR, NumberOfPages) == 0x18,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    sizeof(struct EFI_MEMORY_DESCRIPTOR) == 40,
    "Incorrect FirmwareVendor offset"
);
_Static_assert(
    offsetof(struct EFI_BOOT_SERVICES, ExitBootServices) == 0xE8,
    "Incorrect FirmwareVendor offset"
);

_Static_assert(
    offsetof(struct EFI_SYSTEM_TABLE, RuntimeServices) == 0x58,
    "Incorrect FirmwareVendor offset"
);

_Static_assert(
    offsetof(struct EFI_RUNTIME_SERVICES, ResetSystem) == 0x68,
    "Incorrect FirmwareVendor offset"
);

_Static_assert(
    sizeof(struct EFI_RUNTIME_SERVICES) == 0x70,
    "Incorrect FirmwareVendor offset"
);

#endif