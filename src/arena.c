#include "arena.h"

#include "arena_impl.h"
#include <stddef.h>
#include <stdlib.h>

int arena_create(arena_s **out_ar) {
    arena_s *ar = calloc(1, sizeof(*ar) + ARENA_ALIGN);

    if (!ar)
        return 1;

    ar->used = ARENA_ALIGN;
    ar->size = ARENA_ALIGN;
    *out_ar  = ar;
    return 0;
}

arena_off _arena_alloc(arena_s **ar, size_t size) {
    (*ar)->used = ALIGN_UP((*ar)->used);

    if (size > (*ar)->size - (*ar)->used) {

        size_t to_alloc = size > (*ar)->size ? size : (*ar)->size;

        arena_s *temp = realloc(*ar, sizeof(**ar) + ((*ar)->size + to_alloc));

        if (!temp)
            return ARENA_OFF_NULL;

        *ar = temp;
        (*ar)->size += to_alloc;
    }

    arena_off off = (*ar)->used;
    (*ar)->used += size;

    return off;
}

arena_off _arena_alloc_packed(arena_s **ar, size_t size) {

    if (size > (*ar)->size - (*ar)->used) {
        size_t   to_alloc = size > (*ar)->size ? size : (*ar)->size;
        arena_s *temp     = realloc(*ar, sizeof(**ar) + ((*ar)->size + to_alloc));

        if (!temp)
            return ARENA_OFF_NULL;

        *ar = temp;
        (*ar)->size += to_alloc;
    }

    arena_off off = (*ar)->used;
    (*ar)->used += size;

    return off;
}

void *_arena_get(const arena_s *ar, arena_off off, size_t size) {
    if (off + size > ar->used || off == ARENA_OFF_NULL)
        return NULL;

    return (void *) (ar->data + off);
}

void arena_destroy(arena_s **ar) {
    if (*ar)
        free(*ar);

    *ar = NULL;
}
