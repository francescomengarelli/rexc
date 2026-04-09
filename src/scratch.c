#include "scratch.h"
#include "arena.h"
#include "arena_impl.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct scratch_s {
    arena_s *ar;
    size_t   element_size;
};

int scratch_create(scratch_s **out_scr, size_t element_size) {
    scratch_s *s = NULL;
    arena_s   *a = NULL;

    s             = calloc(1, sizeof(*s));
    int arena_res = arena_create(&a);

    if (!s || arena_res != 0)
        goto cleanup;

    s->ar           = a;
    s->element_size = element_size;
    *out_scr        = s;
    return 0;

cleanup:
    free(s);
    arena_destroy(&a);
    return 1;
}

arena_off scratch_copy(scratch_s *scr, void *src) {
    arena_off dest_off = arena_alloc_packed(scr->ar, scr->element_size);
    void     *dest     = arena_get(scr->ar, dest_off, scr->element_size);

    memcpy(dest, src, scr->element_size);

    return dest_off;
}

arena_off scratch_checkpoint(const scratch_s *scr) {

    scr->ar->used = ALIGN_UP(scr->ar->used);

    return scr->ar->used;
}

int scratch_getcount(const scratch_s *scr, arena_off checkpoint) {
    return (scr->ar->used - checkpoint) / scr->element_size;
}

void *scratch_get(const scratch_s *scr, arena_off off) {
    return arena_get(scr->ar, off, scr->element_size);
}

void scratch_reset(scratch_s *scr, arena_off checkpoint) {
    scr->ar->used = checkpoint;
}

void scratch_destroy(scratch_s **scr) {
    if (!(*scr))
        return;

    arena_destroy(&(*scr)->ar);

    free(*scr);

    *scr = NULL;
}
