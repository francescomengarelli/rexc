#include "source.h"
#include "fs.h"

#include <stdlib.h>

struct source_s {
    char       *buf;
    const char *path;
};

int source_create(const char *path, source_s **out_source) {
    source_s *source = NULL;
    char     *buf    = NULL;

    if (read_file(path, &buf) != 0)
        goto cleanup;

    source = calloc(1, sizeof(*source));

    if (!source)
        goto cleanup;

    source->buf  = buf;
    source->path = path;

    *out_source = source;
    return 0;

cleanup:
    free(source);
    free(buf);
    return 1;
}

const char *source_get_buf(const source_s *source) {
    return source->buf;
}

const char *source_get_path(const source_s *source) {
    return source->path;
}

void source_delete(source_s **source) {
    free((*source)->buf);
    free(*source);
    *source = NULL;
}
