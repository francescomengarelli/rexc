#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdint.h>

typedef uint32_t arena_off;
#define ARENA_OFF_NULL 0

typedef struct arena_s arena_s;

int arena_create(arena_s **out_ar);

#define arena_alloc(ar_ptr, size) _arena_alloc(&(ar_ptr), (size))
#define arena_alloc_type(ar_ptr, type) _arena_alloc(&(ar_ptr), sizeof(type))
arena_off _arena_alloc(arena_s **ar, size_t size);

#define arena_alloc_packed(ar_ptr, size) _arena_alloc_packed(&(ar_ptr), (size))
arena_off _arena_alloc_packed(arena_s **ar, size_t size);

#define arena_get(ar_ptr, off, size) (_arena_get((ar_ptr), (off), (size)))
#define arena_get_type(ar_ptr, type, off)                                      \
    ((type *)_arena_get((ar_ptr), (off), sizeof(type)))
void *_arena_get(const arena_s *ar, arena_off off, size_t size);

void arena_destroy(arena_s **ar);

#endif // !ARENA_H
