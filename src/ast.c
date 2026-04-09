#include "ast.h"
#include "node.h"
#include <stdio.h>

void ast_print(ast_s *ast) {
    node_print(ast->prog_off, ast->ar, 0);
}
