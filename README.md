![Kernel Demo 2](assets/os_showcase_2.GIF)

# Custom Ring 0 Operating System

This is a 32-bit monolithic x86 operating system kernel built from scratch in C with a custom multi-stage bootloader written in Assembly running purely in kernel mode.

## Pressing The Computer's Power Button
Basically, when pressing the power button you close a circuit and a whole bunch of other circuits detect it and cause a cascade of consequences. For example - powering on the CPU in a primitive state, such that its program counter points to the reset vector which causes internal circuitry to wire up the flash chip containing the firmware then load it into ram and execute it. 

Many motherboards still ship a BIOS or basic input and output system. This is a small prewitten piece of code (often in assembly) with the purpose of initializing all hardware, finding a bootable device and if one is found load the contents of the found drive into random access memory.

All x86 architecture chips provide backwards compatibility to 16 bit real mode code even during startup. In fact, when booting the CPU starts in 16 bit real mode even if it does have larger registers. The BIOS will, if a bootable drive was found, load its first sector into memory and pass control to whatever code was stored there.

That is the bootloader.

## Bootloader
The bootloaders job is to switch the CPUs operating mode, load the kernel and pass control to it. 

Because all x86 CPUs start in 16 bit mode a custom bootloader must first manage to switch the CPUs operating mode to 32 bit protected mode. One enables the A20 line to access more than 1MB of ram and load the kernel into it. Define data structures like a global descriptor table to enable hardware memory protection using a flat segmented memory model and make offsets within segments equate actual addresses for ease. From here one can relocate the kernel for more stack/heap space and future purposes.

## Kernel
The kernel is the piece of software running with the highest privilege and the job to manage the machines hardware and the interaction between all its components. 

This includes responding to interrupts like keyboard-presses, managing memory, scheduling processes, handling inter-process-communication, reading and writing to disks and much more.

This kernel in particular starts off where the bootloader left of in its second stage. It initializes interrupts in this protected mode such that custom made libraries and drivers allow for sensible responses to user-input. Also the initialization of a hardware timer and virtual memory via paging is performed. The difference is imortant since hardware timers allow for efficiently managing workloads in threads per CPU core but paging allows for fine control of memory in the form of 4kb pages via flags and data structures like a page table and directory. This is the basis for multitasking.

From here on the user is free to play with the system and write text for example.

## Features
*   floppy & hard disk booting
*   32 bit x386 architecture
*   interrupts
*   hardware timer
*   graphics & ps/2 keyboard drivers
*   custom libraries 
*   single core operation
*   virtual memory & paging
*   memory allocators

## Build & Run

### Prerequisites

*   Assembler
    - `nasm`
*   Cross Compiler
    - `gcc` or `x86_64-elf-gcc`
*   Linker:
    - `ld` or `x86_64-elf-ld`
*   Objdump:
    - `objdump` or `x86_64-elf-objdump`
*   QEMU:
    - `qemu-system-i386`
*   Make:
    - `make`

### Building & Running
1.  `cd OS`
2.  `mkdir -p build`    
3.  `cd build`
4.   Possibly Switch Build Tools In Makefile (comments in makefile)
5.  `make clean && make && make run`

## Controls
*   arrow keys: 
    - move cursor
*   ctl:
    - clear screen
*   f1:
    - reboot
*   tab:
    - tab
*   enter:
    - enter

## Future Plans
*   Multitasking
*   Persistent Storage
*   Shell