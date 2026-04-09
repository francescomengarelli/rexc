#ifndef ARENA_IMPL_H
#define ARENA_IMPL_H

#include <stddef.h>

struct arena_s
{
    size_t size;
    size_t used;
    char data[];
};

#define ARENA_ALIGN 8

#define ALIGN_UP(n) (((n) + (ARENA_ALIGN) - 1) & ~((ARENA_ALIGN) - 1))

#endif // !ARENA_IMPL_H
