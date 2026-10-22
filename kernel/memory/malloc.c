#include "types.h"
#include "memory/malloc.h"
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
    return heapmap->block_start;
}

void *allocate_single_page(heapmap_t *heapmap) {
    page_t *page = allocate_bytes(heapmap, sizeof(page_t));
    heapmap->block_start = heapmap->end - PAGEBUFFERSIZE;
    if (((page_t *)(heapmap->start))->next == nullptr) {
        page->used = 0;
        page->flags = 0;
        page->index = 1;
        page->blocks = 0;
        page->previous = page;
    } else {
        page->used = 0;
        page->previous = (page_t *)(heapmap->block_start);
        page->index = ((page_t*)(heapmap->block_start))->index + 1;
        page->previous->next = page;
        page->next = nullptr;
        heapmap->block_start += sizeof(page_t);
    }
    return heapmap->block_start;
}

void *free_single_page(heapmap_t *heapmap) {
    heapmap->end -= PAGEBUFFERSIZE;
    return heapmap->end - PAGEBUFFERSIZE;
}

void *allocate_pages(u32 count) {
    u32 page_buffer_count = ALIGN(count)/PAGEBUFFERSIZE;
    void *page;
    for (u32 i = 0; i < page_buffer_count; i++) {
        page = allocate_single_page(&heapmap);
    }
    return page;
}

void *free_pages(u32 count) {
    void *ptr;
    for (u32 i = 0; i < count; i++) {
        ptr = free_single_page(&heapmap);
    }  
    return ptr;
}

void memtest(void) {
    u8 buff[10];
    u8 *buff2 = (u8*)allocate_pages(9000);
    (void)buff;
    u8 *buffi = allocate_pages(1);
    u8 txt[] = "test1 text";
    u8 txt2[] = "test2 text";
    
    (void)txt;
    mmove(txt2, buff2, sizeof(txt2));
    print_centered(buff2, 20);
    
    mmove( &(((page_t*)((&heapmap)->block_start))->index), buffi, sizeof(u32));
    memset(&buffi[11], '\0', 1);
    for (u32 i = 0; i < 11; i++) {
        buffi[i] += 0;;
    }
    print_centered(buffi, 18);
}
