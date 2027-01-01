#include "types.h"
#include "drivers/vga.h"
#include "drivers/io.h"
#include "cpu/idt.h"
#include "string.h"
#include "memory/memory.h"
#include "std.h"
#include "drivers/io.h"

cursor_t cursor;
heapmap_t heapmap;
ringbuffer_t ringbuffer;
static u32 last_key;

const u8 cat[] = "I live at some position after the kernel!";
const u8 dog[] = "And I am one 4kb page further away!";
const u8 x_button_text[] = " OFF ";
const u8 reboot_button_text[] = " REBOOT ";

void kernel(void) {
    idt_init();
    pic_remap(PIC_MASTER_OFFSET, PIC_SLAVE_OFFSET);
    pit_init(100);
    heapmap_init(&heapmap);
    ringbuffer_init(&ringbuffer);
    init_virtual_memory();
    start_interrupts();

    cursor.x_position = 0;
    cursor.y_position = 3;
    cursor_set_position(cursor.x_position, cursor.y_position);

    print((u8*)get_cpu_id(), 0, VGA_HEIGHT - 1);

    while (1) {
        button(cursor, VGA_WIDTH-strlen(reboot_button_text)-strlen(x_button_text)-2, 0, reboot_button_text, 0x4b);
        button(cursor, VGA_WIDTH-strlen(x_button_text), 0, x_button_text, 0x4b);
        halt();
        u8 key = read_ringbuffer_end(&ringbuffer);
        if (last_key != ringbuffer.end) {
            handle_character(key);
            last_key = ringbuffer.end;
        }
    }
}
