#ifndef NODE_H
#define NODE_H

#include "arena.h"
#include "sv.h"


#define NODE_TYPES(X)                                                          \
    X(PROG, "Program")                                                         \
    X(SCOPE, "Scope")                                                          \
    X(EXPR, "Expression")                                                      \
    X(FUNC_DECL, "Function Declaration")                                       \
    X(BLOCK, "Block")                                                          \
    X(RET, "Return")

#define AS_ENUM(code, desc) NODE_##code,
typedef enum node_type_e
{

    NODE_TYPES(AS_ENUM)
} node_type_e;
#undef AS_ENUM

typedef struct node_block_s
{
    arena_off first_stmt;
    int count;

} node_block_s;

typedef struct node_scope_s
{
    arena_off list_off;
} node_scope_s;

typedef struct node_prog_s
{
    arena_off list_off;
} node_prog_s;

typedef struct node_expr_s
{
    sv_s lit_int;
} node_expr_s;

typedef struct node_func_decl_s
{
    sv_s iden;
    arena_off list_off;

} node_func_decl_s;

typedef struct node_ret_s
{
    arena_off expr_off;
} node_ret_s;

typedef struct node_s
{
    node_type_e type;
    union
    {
        node_prog_s prog;
        node_scope_s scope;
        node_expr_s expr;
        node_func_decl_s func_decl;
        node_ret_s ret;
        node_block_s block;
    } as;

} node_s;

void node_print(arena_off node_off, const arena_s *ar, int indent);
const char *node_type_tostr(node_type_e type);

#endif // !NODE_H
