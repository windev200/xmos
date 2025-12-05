#pragma once
#include <wchar.h>
#include "efi_system_table.h"


static EFI_SYSTEM_TABLE* gST = NULL;
static EFI_BOOT_SERVICES* gBS = NULL;
static EFI_RUNTIME_SERVICES* DbxSvnEfiRT = NULL;

static EFI_GUID DbxSvnVendorGuid =
    { 0x11D293CA, 0x8BE4, 0xDF61,
      { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C } };

static const EFI_GUID EfiBootmgrDbxSvnGuid =
{
    0x92EBB23C,          // Data1
    0x5C18,              // Data2
    0x1CAB,              // Data3
    { 0x43, 0x88, 0x59, 0xD5, 0x9D, 0x13, 0x2B, 0x61 }  // Data4[8]
};
wchar_t DbxSvnScratchBuffer;