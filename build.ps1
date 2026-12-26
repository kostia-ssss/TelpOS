& "C:\msys64\usr\bin\nasm.exe" -f win64 -o test.obj boot.asm

& "C:\msys64\ucrt64\bin\lld-link.exe" /subsystem:efi_application /entry:efi_main /out:BOOTX64.EFI test.obj

Copy-Item ".\BOOTX64.EFI" ".\build\EFI\BOOT\BOOTX64.EFI" -Force

& "C:\msys64\ucrt64\bin\qemu-system-x86_64.exe" -machine q35 -m 256M -drive if=pflash,format=raw,unit=0,readonly=on,file="C:\msys64\ucrt64\share\qemu\edk2-x86_64-code.fd" -drive if=pflash,format=raw,unit=1,file=".\build\OVMF_VARS.fd" -drive "file=fat:rw:build,format=raw"