#include <stddef.h>
#include <stdarg.h>

#include "efi_boot_service_table.h"
#include "include/efi_runtime_services.h"
#include "include/efi_types.h"
#include "proto/console/simple_text_io.h"
#include "boot.h"

int DbxSvnIsSecureBootEnabled(UINT8 isEnabled) {
    EFI_RUNTIME_SERVICES *gRT = DbxSvnEfiRT;
    EFI_GET_VARIABLE GetVariable = gRT->GetVariable;
    UINT8 setupMode = 0;
    UINT8 SecureBoot = 0;
    size_t size = 0;

    isEnabled = 0;

    EFI_STATUS result = GetVariable(L"SetupMode", &DbxSvnVendorGuid, 0, &size, &setupMode);

    if ( (result & 0x8000000000000000uLL) == 0LL )
    {
        size = 1;
        result = GetVariable(L"SecureBoot", &DbxSvnVendorGuid, 0, &size, &SecureBoot);
        if ( (result & 0x8000000000000000uLL) == 0LL && SecureBoot == 1 && !setupMode )
            isEnabled = 1;
    }
    return result;
}

void DbxSvnPrintf(wchar_t *Format, ...)
{
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, Format);
  vswprintf_s(&DbxSvnScratchBuffer, 0x1FFu, Format, va);
}
unsigned long long DbxSvnChk(EFI_SYSTEM_TABLE *SystemTable) {
    EFI_RUNTIME_SERVICES *RuntimeServices;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_BOOT_SERVICES *BootServices;
    EFI_STATUS result;

    UINT8 isEnabled = 0;

    RuntimeServices = SystemTable->RuntimeServices;
    ConOut = SystemTable->ConOut;
    BootServices = SystemTable->BootServices;

    if ( !RuntimeServices || !BootServices || !ConOut )
        return 0x8000000000000002uLL;

    result = DbxSvnIsSecureBootEnabled(isEnabled);
    if ( (result & 0x8000000000000000uLL) == 0LL ) {
        DbxSvnPrintf(L"Security Error: Secure boot version check failed.\r\n"
                                   "Your system security may be compromised!\r\n"
                                   "\r\n"
                                   "Current version: %lu.%lu - Minimum allowed version: %lu.%lu\r\n"
                                   "Visit https://aka.ms/secure-boot-version-violation for more information.\r\n"
                                   "\r\n");
    }

    return result;
}

EFI_STATUS EfiEntry(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_STATUS res = 0;
    res = DbxSvnChk(SystemTable);

    // TODO
    
    return res;
}