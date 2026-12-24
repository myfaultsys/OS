#include "types.h"
#include "io.h"
#include "memory/memory.h"

volatile u32 ticks = 0;
extern u32 scancode_to_ascii[];

void outb(u16 port, u8 value) {
    __asm__ volatile (
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
        :
    );
    return;
}

u8 inb(u16 port) {
    u8 port_return_value;
    __asm__ volatile(
        "inb %1, %0"
        : "=a"(port_return_value)
        : "Nd"(port)
        :
    );
    return port_return_value;
}

void outw(u16 port, u16 value) {
    __asm__ volatile (
        "outw %0, %1"
        :
        : "a"(value), "Nd"(port)
        :
    );
    return;
}

u16 inw(u16 port) {
    u16 port_return_value;
    __asm__ volatile(
        "inw %1, %0"
        : "=a"(port_return_value)
        : "Nd"(port)
        :
    );
    return port_return_value;
}

void pit_init(u32 frequency) {
    u32 value = PIT_FREQUENCY / frequency;
    outb(PIT_COMMAND_PORT, SQUARE_WAVE_MODE);
    outb(PIT_CHANNEL0, (value & 0xff));
    outb(PIT_CHANNEL0, (value >> 8) && 0xff);
}

void sleep(u32 count) {
    u32 time = ticks + count;
    while (ticks < time) {
        halt();
    }
    return;
}

void reboot(void) {
    outb(PS2_KEYBOARD_CONTROLLER_PORT, 0xfe);
}

void halt(void) {
    __asm__ volatile ("hlt");
}

u32 *get_cpu_id(void) {
    u32 maxnum;
    u32 *ptr = allocate_pages(1);
   __asm__ __volatile__(
        "cpuid"
        : "=b"(ptr[0]), "=d"(ptr[1]), "=c"(ptr[2]), "=a"(maxnum)
        : "a"(0)
    );
    return ptr;
}

u8 *rand(u32 seed) {
    u8 *ptr = allocate_pages(1);
    u8 *tail = ptr;
    u32 result = ticks*seed;
    memcpy((u8*)&result, tail, sizeof(u32));
    for (u8 i = 0; i < sizeof(u32); i++) {
        tail[i] += '0';
    }
    memset(&ptr[sizeof(u32)], '\0', 1);
    return ptr;
}

void shutdown(void) {
    outw(0xb004, 0x2000);
    outw(0x604, 0x2000);
}