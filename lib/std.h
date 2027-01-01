#ifndef H_STD
#define H_STD

#include "drivers/vga.h"

#define RINGBUFFERSIZE (VGA_WIDTH*2)

typedef struct {
    u32 start;
    u32 end;
    u8 buffer[RINGBUFFERSIZE];
} ringbuffer_t;

void ringbuffer_init(ringbuffer_t *ringbuffer);
void rotate_array_left(ringbuffer_t *ringbuffer, u32 steps);
void ringbuffer_push(ringbuffer_t *ringbuffer, u8 character);
u8 read_ringbuffer_end(ringbuffer_t *ringbuffer);
void handle_character(u8 key);
i32 min(i32 a, i32 b);
u8 reboot_button(cursor_t cursor);
u8 button(cursor_t cursor, u32 x_position, u32 y_position, const u8* text, u8 color);

/*
u32 bintodec(u8 *bin);
char *dectohex(int n)
*/
#endif 