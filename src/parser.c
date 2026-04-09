#include "parser.h"

#include "arena.h"
#include "node.h"
#include "scratch.h"
#include "token.h"

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct parser_s {
    const char *src_buf;
    const char *src_cur;

    token_s tkn_cur;
    token_s tkn_nxt;
    int     tkn_nxt_status;

    arena_s   *ar;
    scratch_s *scr;
};

int scan_tkn(parser_s *prs, token_s *out_tkn);
int advance(parser_s *prs);

arena_off parse_block(parser_s *prs, token_type_e delim);
arena_off parse_prog(parser_s *prs);
arena_off parse_func_decl(parser_s *prs);
arena_off parse_ret(parser_s *prs);
arena_off parse_expr(parser_s *prs);

arena_off alloc_node(parser_s *prs, node_type_e type, node_s **out_node);
node_s   *get_node(parser_s *prs, arena_off off);
arena_off scratch_to_arena(parser_s *prs, arena_off checkpoint);

bool check_cur_token(parser_s *prs, token_type_e expected, token_s *out_tkn);

int parser_create(parser_s **out_prs) {
    parser_s  *prs = NULL;
    arena_s   *ar  = NULL;
    scratch_s *scr = NULL;

    prs = calloc(1, sizeof(*prs));

    arena_create(&ar);
    scratch_create(&scr, sizeof(arena_off));

    if (!prs || !ar || !scr)
        goto cleanup;

    prs->ar  = ar;
    prs->scr = scr;

    *out_prs = prs;
    return 0;

cleanup:
    free(prs);
    return 1;
}

void parser_destroy(parser_s **prs) {
    if (!(*prs))
        return;

    arena_destroy(&(*prs)->ar);
    scratch_destroy(&(*prs)->scr);
    free(*prs);
}

ast_s parser_parse(parser_s *prs, const char *source_buf) {

    prs->src_buf        = source_buf;
    prs->src_cur        = source_buf;
    prs->tkn_nxt_status = 0;

    // setup next
    advance(prs);
    advance(prs);

    arena_off prog_off = parse_prog(prs);

    ast_s ast = {.ar = prs->ar, .prog_off = prog_off};

    return ast;
}

arena_off parse_prog(parser_s *prs) {
    arena_off block_off = parse_block(prs, TOKEN_EOF);

    node_s   *prog_node;
    arena_off prog_off = alloc_node(prs, NODE_PROG, &prog_node);

    prog_node->as.prog.list_off = block_off;

    return prog_off;
}

arena_off parse_func_decl(parser_s *prs) {

    if (!check_cur_token(prs, TOKEN_KW_FN, NULL))
        return ARENA_OFF_NULL;

    token_s iden, type;

    if (!check_cur_token(prs, TOKEN_IDEN, &iden))
        return ARENA_OFF_NULL;

    if (!check_cur_token(prs, TOKEN_PAREN_OPEN, NULL))
        return ARENA_OFF_NULL;

    if (!check_cur_token(prs, TOKEN_PAREN_CLOSE, NULL))
        return ARENA_OFF_NULL;

    if (!check_cur_token(prs, TOKEN_ARROW, NULL))
        return ARENA_OFF_NULL;

    if (!check_cur_token(prs, TOKEN_TYPE, &type))
        return ARENA_OFF_NULL;

    if (!check_cur_token(prs, TOKEN_BRACKET_OPEN, NULL))
        return ARENA_OFF_NULL;

    arena_off block_off = parse_block(prs, TOKEN_BRACKET_CLOSE);

    node_s   *func_decl_node;
    arena_off func_decl_off = alloc_node(prs, NODE_FUNC_DECL, &func_decl_node);
    func_decl_node->as.func_decl.list_off = block_off;

    return func_decl_off;
}

arena_off parse_ret(parser_s *prs) {

    if (!check_cur_token(prs, TOKEN_KW_RET, NULL))
        return ARENA_OFF_NULL;

    arena_off expr_off = parse_expr(prs);

    if (!check_cur_token(prs, TOKEN_ENDL, NULL))
        return ARENA_OFF_NULL;

    node_s   *ret_node;
    arena_off ret_off         = alloc_node(prs, NODE_RET, &ret_node);
    ret_node->as.ret.expr_off = expr_off;

    return ret_off;
}

arena_off parse_expr(parser_s *prs) {

    token_s int_lit;
    if (!check_cur_token(prs, TOKEN_LIT_INT, &int_lit))
        return ARENA_OFF_NULL;

    node_s   *expr_node;
    arena_off expr_off         = alloc_node(prs, NODE_EXPR, &expr_node);
    expr_node->as.expr.lit_int = int_lit.sv;

    return expr_off;
}

arena_off parse_block(parser_s *prs, token_type_e delim) {
    arena_off checkpoint = scratch_checkpoint(prs->scr);
    arena_off block_off  = ARENA_OFF_NULL;

    int advance_status = 0;
    while (prs->tkn_cur.type != delim) {

        if (advance_status != 0) {
            fprintf(stderr, "error: invalid token " TKN_FMT "\n", TKN_ARGS(prs->tkn_cur));
            continue;
        }

        arena_off off = ARENA_OFF_NULL;
        switch (prs->tkn_cur.type) {
        case TOKEN_ENDL: {
            advance(prs);
            continue;
        }
        case TOKEN_KW_FN: {
            off = parse_func_decl(prs);
            break;
        }
        case TOKEN_KW_RET: {
            off = parse_ret(prs);
            break;
        }
        default: {
            fprintf(stderr, "error: statement cannot start with token " TKN_FMT "\n",
                    TKN_ARGS(prs->tkn_cur));
            goto end;
        }
        }

        if (off != 0) {
            scratch_copy(prs->scr, &off);
        } else {
            fprintf(stderr, "error: failed to parse valid statement\n");
        }
    }
    advance(prs);

end:

    block_off = scratch_to_arena(prs, checkpoint);
    scratch_reset(prs->scr, checkpoint);

    return block_off;
}

arena_off alloc_node(parser_s *prs, node_type_e type, node_s **out_node) {

    arena_off off = arena_alloc_type(prs->ar, node_s);

    node_s *node = get_node(prs, off);
    node->type   = type;

    if (out_node)
        *out_node = node;

    return off;
}

node_s *get_node(parser_s *prs, arena_off off) {
    return arena_get_type(prs->ar, node_s, off);
}

arena_off scratch_to_arena(parser_s *prs, arena_off checkpoint) {

    arena_off *first_stmt = scratch_get(prs->scr, checkpoint);
    int        count      = scratch_getcount(prs->scr, checkpoint);

    arena_off slice_off = arena_alloc(prs->ar, sizeof(arena_off) * count);

    node_s       *list_node;
    arena_off     list_off = alloc_node(prs, NODE_BLOCK, &list_node);
    node_block_s *block    = &list_node->as.block;

    arena_off *dest = arena_get(prs->ar, slice_off, sizeof(arena_off) * count);
    memcpy(dest, first_stmt, sizeof(*first_stmt) * count);

    block->first_stmt = slice_off;
    block->count      = count;

    return list_off;
}

bool check_cur_token(parser_s *prs, token_type_e expected, token_s *out_tkn) {
    bool check = prs->tkn_cur.type == expected;

    if (out_tkn)
        *out_tkn = prs->tkn_cur;

    if (check)
        advance(prs);

    return check;
}

int advance(parser_s *prs) {
    prs->tkn_cur        = prs->tkn_nxt;
    int tkn_cur_status  = prs->tkn_nxt_status;
    prs->tkn_nxt_status = scan_tkn(prs, &prs->tkn_nxt);
    return tkn_cur_status;
}

#define TOKEN_INIT(t, sv_ptr, sv_len)                                                    \
    ((token_s) {.type = (t), .sv = {.len = (sv_len), .ptr = (sv_ptr)}})

int scan_tkn(parser_s *prs, token_s *out_tkn) {
    while (isspace(prs->src_cur[0]) != 0 && prs->src_cur[0] != '\n') {
        prs->src_cur++;
    }

    const char *start_ptr = prs->src_cur;

    if (prs->src_cur[0] == '\0') {
        *out_tkn = TOKEN_INIT(TOKEN_EOF, NULL, 0);
        return 0;
    }

    unsigned char c = prs->src_cur[0];

    if (isalnum(c) != 0 || c == '_') {
        bool is_digit = isdigit(c);

        while (isalnum(prs->src_cur[0]) != 0 || prs->src_cur[0] == '_') {
            if (is_digit && isdigit(prs->src_cur[0]) == 0)
                goto invalid_number;

            prs->src_cur++;
        }

        token_type_e type = TOKEN_INVALID;
        size_t       len  = prs->src_cur - start_ptr;

        if (is_digit)
            type = TOKEN_LIT_INT;
        else if (strncmp(start_ptr, "fn", len) == 0)
            type = TOKEN_KW_FN;
        else if (strncmp(start_ptr, "ret", len) == 0)
            type = TOKEN_KW_RET;
        else if (strncmp(start_ptr, "int", len) == 0) {
            type = TOKEN_TYPE;
        } else {
            type = TOKEN_IDEN;
        }

        *out_tkn = TOKEN_INIT(type, start_ptr, len);
        return 0;

    invalid_number:
        *out_tkn = TOKEN_INIT(TOKEN_INVALID, start_ptr, prs->src_cur - start_ptr);
        return 1;
    }

    // its a symbol for sure

    unsigned char next = prs->src_cur[1];
    if (c == '-' && next == '>') {
        prs->src_cur += 2;
        *out_tkn = TOKEN_INIT(TOKEN_ARROW, start_ptr, 2);
        return 0;
    }

    // its a single character symbol for sure

    prs->src_cur++;
    switch (c) {
    case '(':
    case ')':
    case '{':
    case '}':
    case '\n': {
        *out_tkn = TOKEN_INIT((token_type_e) c, start_ptr, 1);
        return 0;
    }
    default: {
        *out_tkn = TOKEN_INIT(TOKEN_INVALID, start_ptr, 1);
        return 1;
    }
    }
}
