#ifndef AST_H
#define AST_H

#include "arena.h"

typedef struct ast_s
{
    arena_off prog_off;
    const arena_s *ar;

} ast_s;

void ast_print(ast_s *ast);

#endif // !AST_H
