![Kernel Demo](assets/showcase.gif)

# Operating System

This is a 32-bit monolithic x86 operating system kernel built from scratch in C and Assembly including the bootloader.

## Features
### System Architecture
*   Custom Multistage Bootloader
    - switching CPU into 32-bit protected mode with loading the kernel into ram and passing control to it
*   Interrupt Handler
    - custom interrupt descriptor table and assembly interrupt service routine wrappers for handling CPU exceptions and hardware interrupts
*   Hardware Timer
    - programmable interval timer based sleeping
*   Memory Management
    - physical frame allocator and virtual memory
*   Supports Only One Core

### Drivers
*   VGA Driver
    - direct video memory access supporting color formatting, bounds-checked text output and cursor movement
*   PS/2 Keyboard Driver
    - asynchronous keyboard handler processing scan codes and key events
*   Low-level Port I/O 
    - hardware communication abstraction

## Build & Run

### Prerequisites

*   Assembler:          `nasm`
*   Cross Compiler:     `gcc` or `x86_64-elf-gcc`
*   Linker:             `ld` or `x86_64-elf-ld`
*   Objdump:            `objdump` or `x86_64-elf-objdump`
*   QEMU:               `qemu-system-i386`
*   Make:               `make`

### Building & Running
1.  `cd OS`
2.  `mkdir -p build`    
3.  `cd build`
4.   Possibly Switch Build Tools In Makefile
5.  `make clean && make && make run`

## Controls
*   Arrow-Keys
    - move cursor
*   Control-Key
    - clear screen
*   F1-Key
    - reboot
*   Tab-Key
    - tab
*   Enter-Key 
    - enter

## Future Plans
*   Persistent Storage
*   Multitasking 
*   Shell