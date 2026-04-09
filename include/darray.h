#ifndef DARRAY_H
#define DARRAY_H

#include <stddef.h>
#define darray_create(type, out_darr_ptr_ptr)                                  \
    _darray_create(sizeof(type), (void **)(out_darr_ptr_ptr))

#define darray_push(darr_ptr, el_ptr)                                          \
    _darray_push((void **)&(darr_ptr), (el_ptr))
#define darray_destroy(darr_ptr_ptr) _darray_destroy((void **)(darr_ptr_ptr))

int _darray_create(size_t element_size, void **out_darr);
int _darray_push(void **darr, const void *el);

int darray_count(const void *darr);

void _darray_destroy(void **darr);

#endif // !DARRAY_H
