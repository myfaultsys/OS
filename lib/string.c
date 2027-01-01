#include "types.h"
#include "drivers/vga.h"
#include "string.h"
#include "std.h"

extern cursor_t cursor;

void print(const u8 *text, u8 x, u8 y) {
    u32 offset = 0;
    while (1) {
        if (*text == '\0') break;
        if (cursor.x_position == VGA_WIDTH - 1 && cursor.y_position == VGA_HEIGHT - 1) { cursor.x_position = cursor.y_position = 0;} 
        if (cursor.x_position == VGA_WIDTH - 1) { cursor.x_position = 0, cursor.y_position++;}
        spawn_char_vga(x+offset++, y, *text++, 0x0f);
    }
    return;
}

void print_color(const u8 *text, u8 x, u8 y, u8 color) {
    u32 offset = 0;
    while (1) {
        if (*text == '\0') break;
        if (cursor.x_position == VGA_WIDTH - 1 && cursor.y_position == VGA_HEIGHT - 1) { cursor.x_position = cursor.y_position = 0;} 
        if (cursor.x_position == VGA_WIDTH - 1) { cursor.x_position = 0, cursor.y_position++;}
        spawn_char_vga(x+offset++, y, *text++, color);
    }
    return;
}

void print_centered(const u8 *text, u8 height) {
    u16 length = 0;
    const u8 *ptr = text;
    while (*(ptr++) != '\0' && length <= VGA_WIDTH*VGA_HEIGHT) {
        length++;
    }

    u8 x_offset = (VGA_WIDTH - length) / 2;
    if (length >= VGA_WIDTH) {
        length = 0;
        x_offset += 80;
        print(text, x_offset, height++);
        return;
    }
    print(text, x_offset, height);

    return;
}

void nprint(u8 *text, u32 x, u32 y, u32 count) {
    u32 offset = 0;
    for (u32 i = 0; i < count; i++) {
        //if (*text == '\0') break;
        if (cursor.x_position == VGA_WIDTH - 1 && cursor.y_position == VGA_HEIGHT - 1) { cursor.x_position = cursor.y_position = 0;} 
        if (cursor.x_position == VGA_WIDTH - 1) { cursor.x_position = 0, cursor.y_position++;}
        spawn_char_vga(x+offset++, y, text[i], 0x0f);
    }
    return;
}

u32 strlen(const u8 *text) {
    u32 length = 0;
    while (*(text++) != '\0') {
        length++;
    }
    return length;
}
