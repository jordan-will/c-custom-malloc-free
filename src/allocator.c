#include <stdio.h>
#include "allocator.h"

static uint8_t heap[SIZE_HEAP];

static Block *heap_start = (Block*)heap;

void init_heap(void)
{
    heap_start->size = SIZE_HEAP - sizeof(Block);
    heap_start->free = 1;
}

void *smalloc(size_t n)
{
    Block *current = heap_start;
    uint8_t *heap_end = heap + SIZE_HEAP;

    while ((uint8_t*)current < heap_end)
    {
        if (current->free && current->size >= n)
        {
            size_t remaining =
                current->size - n;
            
            if (remaining > sizeof(Block))
            {
                Block *new_block =
                    (Block*)((uint8_t*)(current + 1) + n);

                new_block->size =
                    remaining - sizeof(Block);

                new_block->free = 1;

                current->size = n;
            }

            current->free = 0;

            return (void*)(current + 1);
        }//endif

        current =
            (Block*)((uint8_t*)(current + 1)
            + current->size);
    }

    return NULL;
}

void sfree(void *ptr)
{
    if (ptr == NULL)
        return;

    Block *block =
        (Block*)ptr - 1;

    block->free = 1;
}

void print_heap(void)
{
    Block *current = heap_start;

    uint8_t *heap_end = heap + SIZE_HEAP;

    int index = 0;

    printf("\n==================== HEAP ====================\n");

    while ((uint8_t*)current < heap_end)
    {
        printf(
            "Block %d | Addr: %p | Size: %zu | Free: %d\n",
            index,
            (void*)current,
            current->size,
            current->free
        );

        current =
            (Block*)((uint8_t*)(current + 1)
            + current->size);

        index++;
    }

    printf("==============================================\n");
}