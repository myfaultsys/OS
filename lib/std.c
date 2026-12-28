#include "types.h"
#include "std.h"
#include "drivers/io.h"
#include "cpu/idt.h"

extern cursor_t cursor;

void ringbuffer_init(ringbuffer_t *buffer) {
    buffer->start = buffer->end = 0;
    return;
}

void rotate_array_left(ringbuffer_t *ringbuffer, u32 steps) {
    for (u32 step = 0; step < steps; step++) {
        u8 temp = ringbuffer->buffer[ringbuffer->end + step];
        for (u32 i = 0; i < ringbuffer->end - ringbuffer->start; i++) {
            ringbuffer->buffer[ringbuffer->end - i - step - 1] = temp;
            temp = ringbuffer->buffer[ringbuffer->end - i - step - 2];
        }
    }
}

void ringbuffer_push(ringbuffer_t *ringbuffer, u8 character) {
    u8 next = (ringbuffer->end + 1) % RINGBUFFERSIZE;
    if (next != ringbuffer->start) {
        ringbuffer->buffer[ringbuffer->end] = character;
        ringbuffer->end = next;
    } else {
        ringbuffer->start += 1;
        ringbuffer->end = ringbuffer->start;
    }
    return;
}

u8 read_ringbuffer_end(ringbuffer_t *ringbuffer) {
    stop_interrupts();
    u8 character = ringbuffer->buffer[ringbuffer->end - 1];
    start_interrupts();
    return character;
}

void handle_character(u8 key) {
    if (key == KEY_UP ||
        key == KEY_DOWN || 
        key == KEY_LEFT || 
        key == KEY_RIGHT || 
        key == KEY_ESCAPE || 
        key == KEY_LCTL || 
        key == KEY_BACK || 
        key == KEY_ENTER || 
        key == KEY_TAB) {
        switch(key) {
            case KEY_ESCAPE: {
                reboot();
                break;
            }
            case KEY_LCTL: {
                clear_screen();
                cursor.x_position = cursor.y_position = 0;
                cursor_set_position(cursor.x_position, cursor.y_position);
                break;
            }
            case KEY_UP: {
                if (cursor.y_position == 0) break;
                cursor_set_position(cursor.x_position, --cursor.y_position);
                break;
            }
            case KEY_DOWN: {
                if (cursor.y_position == VGA_HEIGHT - 1) break;
                cursor_set_position(cursor.x_position, ++cursor.y_position);
                break;
            }
            case KEY_RIGHT: {
                if (cursor.x_position == VGA_WIDTH - 1) break;
                cursor_set_position(++cursor.x_position, cursor.y_position);
                break;
            } 
            case KEY_LEFT: {
                if (cursor.x_position == 0) break;
                cursor_set_position(--cursor.x_position, cursor.y_position);
                break;
            }
            case KEY_BACK: {
                if (cursor.x_position == 0) break;
                spawn_char_vga(cursor.x_position--, cursor.y_position, ' ', BLACK);
                cursor_set_position(cursor.x_position, cursor.y_position);
                spawn_char_vga(cursor.x_position, cursor.y_position, ' ', BLACK);
                break;
            }
            case KEY_ENTER: {
                if (cursor.x_position == VGA_WIDTH-1 && cursor.y_position == 0) { shutdown(); }
                if (cursor.y_position == VGA_HEIGHT - 1) {cursor.x_position = 0; cursor.y_position = 0;}
                else {cursor.x_position = 0; cursor.y_position++;}
                cursor_set_position(cursor.x_position, cursor.y_position);
                break;
            }
            case KEY_TAB: {
                if (cursor.x_position >= VGA_WIDTH - 4) { 
                    cursor.x_position = 0;
                    cursor.y_position = (cursor.y_position + 1) % VGA_HEIGHT;
                    cursor_set_position(cursor.x_position, cursor.y_position); 
                } else {
                cursor.x_position += 4;
                cursor_set_position(cursor.x_position % VGA_WIDTH, cursor.y_position % VGA_HEIGHT);
                }
                break;
            }
            default:
                break;
        }
    } else {
        draw_keyboard_input(scancode_to_ascii[key]);
    }
    return;
}


i32 min(i32 a, i32 b) {
    return (a-b < 0) ? a : b;
}