#ifndef PARSER_H
#define PARSER_H

#include "ast.h"

typedef struct parser_s parser_s;

int parser_create(parser_s **out_prs);
void parser_destroy(parser_s **prs);

ast_s parser_parse(parser_s *prs, const char *source_buf);

#endif // !PARSER_H
