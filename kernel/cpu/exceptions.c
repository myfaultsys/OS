#include "cpu/exceptions.h"
#include "memory/memory.h"
#include "drivers/io.h"
#include "string.h"
#include "drivers/vga.h"

void page_fault_handler(u32 interrupt_vector, u32 error_code);

void exception_handler(u32 interrupt_vector, u32 error_code) {
    switch (interrupt_vector) {
        case EX_PAGE_FAULT: { page_fault_handler(interrupt_vector, error_code); }
    }
}

static void u32tohex(u32 value, u8 result[9]) {
    static const u8 digits[] = "0123456789ABCDEF";
    for (u8 i = 8; i > 0; i--) {
        result[i-1] = digits[value & 0xF];
        value >>= 4;
    }
    result[8] = '\0';
    return;
}

void page_fault_handler(u32 interrupt_vector, u32 error_code) {
    static const u8 error_message[] = "Page Fault Occured At: 0x";
    (void)error_code;
    (void)interrupt_vector;
    u32 faulting_address;
    u8 address[9];
    __asm__ volatile ("mov %%cr2, %0" : "=r"(faulting_address));
    u32tohex(faulting_address, address);
    clear_screen(0x10);
    print_color(error_message, VGA_WIDTH/2 - strlen(error_message) + 8, VGA_HEIGHT/2, 0x1f);
    print_color(address, VGA_WIDTH/2 + 8, VGA_HEIGHT/2, 0x1f);
    halt();
}