#ifndef SV_H
#define SV_H

#include <stddef.h>

#define SV_FMT "%.*s"
#define SV_ARGS(sv) (int)(sv).len, (sv).ptr

typedef struct sv_s
{
    const char *ptr;
    size_t len;
} sv_s;

#endif // !SV_H
