#include "node.h"
#include "arena.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

#define get_node(node_off) (arena_get_type(ar, node_s, node_off))

__attribute__((format(printf, 2, 3))) static inline void printm(int mgn, const char *fmt,
                                                                ...) {
    if (mgn > 0)
        printf("%*c| ", mgn, ' ');

    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

#define AS_ENUM(code, desc)                                                              \
    case NODE_##code:                                                                    \
        return desc;
const char *node_type_tostr(node_type_e type) {
    switch (type) { NODE_TYPES(AS_ENUM) }
}
#undef AS_ENUM

void print_prog(const node_prog_s *prog, const arena_s *ar, int indent);
void print_func_decl(const node_func_decl_s *func_decl, const arena_s *ar, int indent);
void print_ret(const node_ret_s *ret, const arena_s *ar, int indent);
void print_expr(const node_expr_s *expr, const arena_s *ar, int indent);
void print_block(const node_block_s *block, const arena_s *ar, int indent);

void node_print(arena_off node_off, const arena_s *ar, int indent) {
    const node_s *node = get_node(node_off);

    switch (node->type) {
    case NODE_PROG:
        print_prog(&node->as.prog, ar, indent);
        break;
    case NODE_FUNC_DECL:
        print_func_decl(&node->as.func_decl, ar, indent);
        break;
    case NODE_RET:
        print_ret(&node->as.ret, ar, indent);
        break;
    case NODE_EXPR:
        print_expr(&node->as.expr, ar, indent);
        break;
    default:
        printm(indent, "%s: Node print not implemented yet\n",
               node_type_tostr(node->type));
        break;
    }
}

void print_prog(const node_prog_s *prog, const arena_s *ar, int indent) {

    printm(indent, "Program\n");

    const node_block_s *block = &get_node(prog->list_off)->as.block;

    print_block(block, ar, indent + 2);
}

void print_func_decl(const node_func_decl_s *func_decl, const arena_s *ar, int indent) {

    printm(indent, "Func Decl\n");
    const node_block_s *block = &get_node(func_decl->list_off)->as.block;

    print_block(block, ar, indent + 2);
}

void print_ret(const node_ret_s *ret, const arena_s *ar, int indent) {
    printm(indent, "Return\n");

    const node_expr_s *expr = &get_node(ret->expr_off)->as.expr;

    print_expr(expr, ar, indent + 2);
}
void print_expr(const node_expr_s *expr, const arena_s *ar, int indent) {
    (void) ar;
    printm(indent, SV_FMT "\n", SV_ARGS(expr->lit_int));
}

void print_block(const node_block_s *block, const arena_s *ar, int indent) {
    arena_off *node_offs =
        arena_get(ar, block->first_stmt, sizeof(arena_off) * block->count);

    for (int i = 0; i < block->count; i++) {
        node_print(node_offs[i], ar, indent);
    }
}
