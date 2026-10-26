#ifndef H_MEMORY
#define H_MEMORY

#include "types.h"
#include "std.h"
#include "memory/memory.h"

#define PAGEBUFFERSIZE    (u32)4096
#define ALIGNTOPAGE(n) ((n + PAGEBUFFERSIZE - 1) & ~(PAGEBUFFERSIZE - 1))

typedef struct page {
    i32 used;
    u8 flags;
    u32 index;
    u32 blocks;
    struct page *next;
    struct page *previous;
    u8 buffer[PAGEBUFFERSIZE];
} page_t;

typedef struct {
    u32 *start;
    u32 *block_start;
    u32 *end;
} heapmap_t;

void memcpy(const void *source, void *destination, u32 size);
void mmove(const void *source, void *destination, u32 size);
void memset(void *address, u8 byte, u32 count);
void *heapmap_init(heapmap_t *heapmap);
void *allocate_single_page(heapmap_t *heapmap);
void *free_single_page(heapmap_t *heapmap);
void *allocate_pages(u32 count);
void *free_pages(u32 count);
void memtest(void);

#endif