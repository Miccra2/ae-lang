#ifndef __TOKEN_H__
#define __TOKEN_H__ 1

#include <stddef.h>

#define TOKENS(X)               \
    X(EOF,               "")    \
    X(IDENTIFIER,        "")    \
    X(INTEGER,           "")    \
    X(EQUALS,            "=")   \
    X(PLUS,              "+")   \
    X(MINUS,             "-")   \
    X(ASTERISK,          "*")   \
    X(SLASH,             "/")   \
    X(COMMA,             ",")   \
    X(SEMI_COLON,        ";")   \
    X(OPENED_PARENTHESE, "(")   \
    X(CLOSED_PARENTHESE, ")")

typedef enum {
#define TOKEN(name, ...) TOKEN_##name,
    TOKENS(TOKEN)
#undef TOKEN
    TOKEN_COUNT,
} Token;

typedef struct {
    size_t capacity;
    size_t length;
    Token *buffer;
} TokenBuffer;

extern const char *token_name[];

size_t get_token_precedence(Token token);

#endif // __TOKEN_H__
