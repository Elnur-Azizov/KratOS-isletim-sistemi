AS=nasm
CC=gcc
LD=ld

CFLAGS=-m32 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector -fno-pic -nostdlib -Iinclude
ASFLAGS=-f elf32
LDFLAGS=-m elf_i386 -T linker.ld -nostdlib

C_SOURCES=kernel/main.c kernel/string.c kernel/gfx.c kernel/font.c kernel/keyboard.c kernel/desktop.c
ASM_SOURCES=boot/multiboot2.asm boot/boot.asm

C_OBJECTS=$(C_SOURCES:.c=.o)
ASM_OBJECTS=$(ASM_SOURCES:.asm=.o)

all: build/kratos.bin

build/kratos.bin: $(ASM_OBJECTS) $(C_OBJECTS) linker.ld
	mkdir -p build
	$(LD) $(LDFLAGS) -o build/kratos.bin $(ASM_OBJECTS) $(C_OBJECTS)

boot/%.o: boot/%.asm
	$(AS) $(ASFLAGS) -o $@ $<

kernel/%.o: kernel/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

iso: all
	mkdir -p iso/boot/grub
	cp build/kratos.bin iso/boot/kratos.bin
	grub-mkrescue -o kratos-test.iso iso

run: iso
	qemu-system-i386 -cdrom kratos-test.iso -m 256

clean:
	rm -f boot/*.o kernel/*.o
	rm -rf build
	rm -f kratos-test.iso
