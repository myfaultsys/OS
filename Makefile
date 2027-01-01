ASM = nasm
CC = gcc
#CC = x86_64-elf-gcc
LD = ld
#LD = x86_64-elf-ld
OBJCOPY = objcopy
#OBJCOPY = x86_64-elf-objcopy

ASMFLAGS = -f bin
CFLAGS = -Wall -Wextra -Werror -m32 -ffreestanding -fno-pie -fno-stack-protector -Ikernel -Ilib -Imath -Ishell
LDFLAGS = -m elf_i386 -T linker.ld

all: OS.img
builddir:
	@mkdir -p build
build/%.bin: boot/%.asm | builddir
	$(ASM) $(ASMFLAGS) $< -o $@
build/%.o: kernel/drivers/%.c | builddir
	$(CC) $(CFLAGS) -c $< -o $@
build/%.o: kernel/cpu/%.asm | builddir
	$(ASM) -f elf32 $< -o $@
build/%.o: kernel/cpu/%.c | builddir
	$(CC) $(CFLAGS) -c $< -o $@
build/%.o: kernel/memory/%.c | builddir	
	$(CC) $(CFLAGS) -c $< -o $@
build/%.o: lib/%.c | builddir
	$(CC) $(CFLAGS) -c $< -o $@
build/%.o: shell/%.c | builddir
	$(CC) $(CFLAGS) -c $< -o $@

build/kentry.o: kernel/kentry.asm | builddir
	$(ASM) -f elf32 $< -o $@
build/kernel.o: kernel/kernel.c | builddir
	$(CC) $(CFLAGS) -c $< -o $@
build/kernel.elf: build/kentry.o \
	build/kernel.o \
	build/vga.o \
	build/io.o \
	build/idt.o \
	build/isr_wrapper.o \
	build/string.o \
	build/memory.o \
	build/std.o \
	build/exceptions.o | builddir
	$(LD) $(LDFLAGS) $^ -o $@
build/kernel.bin: build/kernel.elf | builddir
	$(OBJCOPY) -O binary $< $@
OS.img: build/stage1.bin build/stage2.bin build/kernel.bin | builddir
	cat $^ > $@
	truncate -s 22k $@
run: OS.img
	qemu-system-i386 -drive format=raw,file=OS.img,if=floppy -boot a
disk: OS.img
	qemu-system-i386 -drive format=raw,file=OS.img,if=ide -boot c & 
debug: OS.img
	qemu-system-i386 -drive format=raw,file=OS.img,if=floppy -boot a -s -S
clean:
	rm -rf build/* OS.img
