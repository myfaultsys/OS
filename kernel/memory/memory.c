#include "types.h"
#include "memory/memory.h"
#include "drivers/vga.h"
#include "drivers/io.h"
#include "string.h"

extern heapmap_t heapmap;

void memcpy(const void *restrict source, void *restrict destination, u32 size) {
    for (u32 i = 0; i < size; i++) {
        *(u8*)(destination + i) = *(u8*)(source + i);
    }
    return;
}

void mmove(const void *source, void *destination, u32 size) {
    for (u32 i = 0; i < size; i++) {
        *(u8*)(destination + i) = *(u8*)(source + i);
    }
    return;
}

void memset(void *address, u8 byte, u32 count) {
    for (u32 i = 0; i< count; i++) {
        *(u8*)(address + i) = byte;
    }
    return;
}

void *heapmap_init(heapmap_t *heapmap) {
    heapmap->start = heapmap->block_start = heapmap->end = KERNEL_END + 1;
    return heapmap->start;
}

void *allocate_bytes(heapmap_t *heapmap, u32 count) {
    heapmap->end += count;
    heapmap->block_start = heapmap->end - count;
    return heapmap->block_start;
}

void *allocate_single_page(heapmap_t *heapmap) {
    u32 aligned_bytes = PAGEBUFFERSIZE;
    return allocate_bytes(heapmap, aligned_bytes);
}

void *free_single_page(heapmap_t *heapmap) {
    heapmap->end -= PAGEBUFFERSIZE;
    return heapmap->end - PAGEBUFFERSIZE;
}

void *allocate_pages(u32 count) {
    u32 pagecount = count;
    u8 *page;
    u8 *retval;
    for (u32 i = 0; i < pagecount; i++) {
        page = allocate_single_page(&heapmap);
        if (i == 0) { retval = page; }
    }
    return retval;
}

void *free_pages(u32 count) {
    void *ptr;
    for (u32 i = 0; i < count; i++) {
        ptr = free_single_page(&heapmap);
    }  
    return ptr;
}

void memtest(void) {
    u8 test[] = "test string"; 
    u8 *ptr = allocate_pages(3);
    memcpy(test, ptr, sizeof(test));
    print_centered(ptr, 9);
    return;
}
