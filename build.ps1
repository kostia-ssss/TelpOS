
$NASM = "C:\msys64\usr\bin\nasm.exe"
$CLANG = "C:\msys64\ucrt64\bin\clang.exe"
$LLD = "C:\msys64\ucrt64\bin\lld-link.exe"
$QEMU = "C:\msys64\ucrt64\bin\qemu-system-x86_64.exe"

# Assembly
& $NASM -f win64 -o boot.obj boot.asm
if ($LASTEXITCODE -ne 0) { exit 1 }

# C kernel
& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/kernel.c -o kernel.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/letters.c -o letters.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/draw.c -o draw.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/text.c -o text.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/input/io.c -o io.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/input/keyboard.c -o keyboard.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/input/input_handler.c -o input_handler.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/shell/shell.c -o shell.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/system/system.c -o system.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/utils/math.c -o math.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

& $CLANG -target x86_64-pc-win32-coff -ffreestanding -fno-stack-protector -mno-red-zone -c kernel/utils/conversion.c -o conversion.obj
if ($LASTEXITCODE -ne 0) { exit 1 }

# Link
& $LLD /subsystem:efi_application /entry:efi_main /out:BOOTX64.EFI boot.obj kernel.obj draw.obj text.obj letters.obj keyboard.obj io.obj input_handler.obj shell.obj system.obj math.obj conversion.obj

# Copy
Copy-Item ".\BOOTX64.EFI" ".\build\EFI\BOOT\BOOTX64.EFI" -Force

# Run QEMU
& $QEMU -machine q35 -m 256M `
    -drive if=pflash,format=raw,unit=0,readonly=on,file="C:\msys64\ucrt64\share\qemu\edk2-x86_64-code.fd" `
    -drive if=pflash,format=raw,unit=1,file=".\build\OVMF_VARS.fd" `
    -drive "file=fat:rw:build,format=raw"
