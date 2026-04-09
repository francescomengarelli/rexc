#ifndef TOKEN_H
#define TOKEN_H

#include "sv.h"

#define TOKEN_TYPES(X)                                                         \
    X(PAREN_OPEN, = '(', "Paren open")                                         \
    X(PAREN_CLOSE, = ')', "Paren close")                                       \
    X(BRACKET_OPEN, = '{', "Bracket open")                                     \
    X(BRACKET_CLOSE, = '}', "Bracket close")                                   \
    X(ENDL, = '\n', "End line")                                                \
    X(ARROW, = 255, "Arrow")                                                   \
    X(KW_FN, , "Keyword: fn")                                                  \
    X(KW_RET, , "Keyword: ret")                                                \
    X(LIT_INT, , "Literal: int")                                               \
    X(TYPE, , "Type")                                                          \
    X(IDEN, , "Identifier")                                                    \
    X(EOF, , "End of file")                                                    \
    X(INVALID, , "Invalid")

#define AS_ENUM(code, val, desc) TOKEN_##code val,
typedef enum token_type_e
{
    TOKEN_TYPES(AS_ENUM)
} token_type_e;
#undef AS_ENUM

typedef struct token_s
{
    sv_s sv;
    token_type_e type;
} token_s;

#define TKN_FMT SV_FMT " (%s)"
#define TKN_ARGS(tkn) SV_ARGS(tkn.sv), token_t_tostr((tkn).type)

char *token_t_tostr(token_type_e type);

#endif // !TOKEN_H
