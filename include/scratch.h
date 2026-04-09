#ifndef SCRATCH_H
#define SCRATCH_H

#include "arena.h"
#include <stddef.h>

typedef struct scratch_s scratch_s;

int scratch_create(scratch_s **out_scr, size_t element_size);

arena_off scratch_copy(scratch_s *scr, void *ptr);

arena_off scratch_checkpoint(const scratch_s *scr);

int scratch_getcount(const scratch_s *scr, arena_off checkpoint);

void *scratch_get(const scratch_s *scr, arena_off off);

void scratch_reset(scratch_s *scr, arena_off checkpoint);

void scratch_destroy(scratch_s **scr);

#endif // !SCRATCH_H
