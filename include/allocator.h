#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>
#include <stdint.h>

#define SIZE_HEAP 1024

typedef struct Block {
    size_t size;
    int free;
} Block;

void init_heap(void);

void *smalloc(size_t n);

void sfree(void *ptr);

void print_heap(void);

#endif