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
    for (u32 i = 0; i < count; i++) {
        *(u8*)(address + i) = byte;
    }
    return;
}

void *heapmap_init(heapmap_t *heapmap) {
    heapmap->start = heapmap->block_start = heapmap->end = &KERNEL_END;
    return heapmap->start;
}

void *allocate_bytes(heapmap_t *heapmap, u32 count) {
    heapmap->end += count;
    heapmap->block_start = heapmap->end - count;
    return heapmap->block_start;
}

void *allocate_single_page(heapmap_t *heapmap) {
    u32 aligned_bytes = ALIGNTOPAGE(1);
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



void memtest(const u8 *text1, const u8 *text2) {
    u8 text[] = "OVERWRITING";
    u8 *ptr = allocate_pages(1);
    u8 *ptr2 = allocate_pages(1);
    mmove(text2, ptr2, strlen(text2));
    mmove(text1, ptr, strlen(text1));
    print_centered(ptr, 19);
    print_centered(ptr2, 20);
    free_pages(1);
    u8 *newptr = allocate_pages(1);
    mmove(text, newptr, strlen(text));
    print_centered(newptr, 21);
    return;
}
