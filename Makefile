CC = gcc
CFLAGS = -m32 -ffreestanding -std=gnu99 -Wall -Wextra -nostdlib -nostdinc -fno-builtin -fno-stack-protector -fno-pic -fno-pie -mno-red-zone

C_SOURCES = $(wildcard *.c kernel/*.c cpu/*.c drivers/*.c)
OBJ = $(C_SOURCES:.c=.o)

all: os-image.bin

os-image.bin: boot.bin kernel.bin
	cat boot.bin kernel.bin > os-image.bin
	truncate -s 64K os-image.bin

boot.bin: boot.asm
	nasm -f bin boot.asm -o boot.bin

kernel_entry.o: bridge.asm
	nasm -f elf32 bridge.asm -o kernel_entry.o

kernel.bin: kernel_entry.o $(OBJ)
	ld -m elf_i386 -o kernel.bin -Ttext 0x1000 kernel_entry.o $(OBJ) --oformat binary

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: os-image.bin
	qemu-system-i386 -drive format=raw,file=os-image.bin -display gtk -vga std -m 128 -d int,cpu_reset -no-reboot

clean:
	rm -f *.bin *.o cpu/*.o drivers/*.o kernel/*.o