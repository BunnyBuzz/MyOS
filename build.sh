#!/bin/bash
set -e

echo "[*] Assembling bootloader..."
nasm -f bin boot.asm -o boot.bin

echo "[*] Assembling kernel bridge..."
nasm -f elf32 bridge.asm -o kernel_entry.o

echo "[*] Compiling kernel.c..."
gcc -m32 -ffreestanding -c kernel.c -o kernel.o -std=gnu99 -Wall -Wextra -nostdlib -nostdinc -fno-builtin -fno-stack-protector -fno-pic -fno-pie -fno-plt -mno-red-zone

echo "[*] Linking kernel..."
ld -m elf_i386 -o kernel.bin -Ttext 0x1000 kernel_entry.o kernel.o --oformat binary

echo "[*] Creating OS disk image..."
cat boot.bin kernel.bin > os-image.bin

echo "[*] Build OK! Size:"
ls -lh os-image.bin kernel.bin

echo "[*] Launching QEMU..."
qemu-system-i386 -drive format=raw,file=os-image.bin -display gtk -vga std -m 128