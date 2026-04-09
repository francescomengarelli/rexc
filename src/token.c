#include "token.h"

#define AS_CASE(code, val, desc)                                                         \
    case TOKEN_##code:                                                                   \
        return desc;

char *token_t_tostr(token_type_e type) {
    switch (type) { TOKEN_TYPES(AS_CASE) }
}
