#include "fs.h"
#include <stdio.h>
#include <stdlib.h>

int read_file(const char *path, char **out_buf) {
    FILE *f     = fopen(path, "rb");
    *out_buf    = NULL;
    long length = 0;

    if (!f)
        goto cleanup;

    if (fseek(f, 0, SEEK_END) != 0)
        goto cleanup;

    if ((length = ftell(f)) < 0)
        goto cleanup;

    if (fseek(f, 0, SEEK_SET) != 0)
        goto cleanup;

    *out_buf = malloc(length + 1);
    if (!out_buf)
        goto cleanup;

    long read = fread(*out_buf, 1, length, f);
    if (read != length)
        goto cleanup;

    (*out_buf)[length] = '\0';

    return 0;

cleanup:
    if (f)
        fclose(f);
    free(*out_buf);
    return 1;
}
