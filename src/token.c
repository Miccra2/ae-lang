#include "token.h"

const char *token_name[] = {
#define TOKEN(name, ...) #name,
    TOKENS(TOKEN)
#undef TOKEN
    "COUNT",
};

size_t get_token_precedence(Token token) {
    switch (token) {
    case TOKEN_EQUALS:
        return 1;
    case TOKEN_PLUS:
    case TOKEN_MINUS:
        return 2;
    case TOKEN_ASTERISK:
    case TOKEN_SLASH:
        return 3;
    default:
        return 0;
    }
}
