#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "parser.h"
#include "source.h"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source_file>\n", argv[0]);
        return 1;
    }

    const char *src_path = argv[1];

    source_s *source;
    parser_s *prs;

    if (source_create(src_path, &source) != 0 || parser_create(&prs) != 0) {
        fprintf(stderr, "Error creating source (%s) or parser\n", src_path);
        return 1;
    }

    ast_s ast = parser_parse(prs, source_get_buf(source));

    ast_print(&ast);

    parser_destroy(&prs);
    return 0;
}
