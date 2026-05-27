#include <stdio.h>
#include "allocator.h"

int main(void)
{
    init_heap();

    print_heap();

    void *p1 = smalloc(100);

    printf("\np1 = %p\n", p1);

    print_heap();

    void *p2 = smalloc(200);

    printf("\np2 = %p\n", p2);

    print_heap();

    sfree(p1);

    print_heap();

    return 0;
}