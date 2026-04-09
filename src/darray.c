#include "darray.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct darray_s {
    size_t size;
    int    el_count;
    size_t el_size;
} darray_s;

#define GROWTH_FACTOR 2

#define GET_HEADER(darr) (darray_s *) ((char *) (darr) - sizeof(darray_s))

int _darray_create(size_t el_size, void **out_darr) {
    size_t    initial_size = el_size * 2;
    darray_s *header       = calloc(1, sizeof(*header) + initial_size);

    if (!header)
        return 1;

    void *darr      = (char *) header + sizeof(*header);
    header->el_size = el_size;
    header->size    = initial_size;

    *out_darr = darr;
    return 0;
}

int _darray_push(void **darr, const void *el) {
    darray_s *hdr = GET_HEADER(*darr);

    size_t new_size = (hdr->el_count + 1) * hdr->el_size;

    if (new_size > hdr->size) {
        void *temp = realloc(hdr, sizeof(*hdr) + new_size);

        if (!temp)
            return 1;

        hdr       = temp;
        hdr->size = new_size;
        *darr     = (char *) hdr + sizeof(*hdr);
    }

    void *ptr = (char *) (*darr) + hdr->el_count * hdr->el_size;

    memcpy(ptr, el, hdr->el_size);
    hdr->el_count++;

    return 0;
}

int darray_count(const void *darr) {
    darray_s *hdr = GET_HEADER(darr);
    return hdr->el_count;
}

void _darray_destroy(void **darr) {
    darray_s *hdr = GET_HEADER(*darr);
    free(hdr);
}
