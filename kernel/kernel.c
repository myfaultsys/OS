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

void kernel(void) {
    idt_init();
    pic_remap(PIC_MASTER_OFFSET, PIC_SLAVE_OFFSET);
    pit_init(100);
    heapmap_init(&heapmap);
    ringbuffer_init(&ringbuffer);
    start_interrupts();

    last_key = ringbuffer.end;
    cursor.x_position = 0;
    cursor.y_position = 3;
    cursor_set_position(cursor.x_position, cursor.y_position);
                              

    print_centered((u8*)get_cpu_id(), VGA_HEIGHT/2);
    sleep(2001);
    print_centered(rand(100896), 4);

    memtest(cat, dog);

    while (1) {
        halt();
        u8 key = read_ringbuffer_end(&ringbuffer);
        if (last_key != ringbuffer.end) {
            handle_character(key);
            last_key = ringbuffer.end;
        }
        print_centered(ringbuffer.buffer, 22);
    }
}
