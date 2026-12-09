#ifndef __TOKEN_H__
#define __TOKEN_H__ 1

#include <stddef.h>

#define SINGLE_CHARACTER_TOKENS(X)  \
    X(EQUALS,            "=")       \
    X(PLUS,              "+")       \
    X(MINUS,             "-")       \
    X(ASTERISK,          "*")       \
    X(SLASH,             "/")       \
    X(COMMA,             ",")       \
    X(SEMI_COLON,        ";")       \
    X(OPENED_PARENTHESE, "(")       \
    X(CLOSED_PARENTHESE, ")")       \
    X(OPENED_BRACE,      "{")       \
    X(CLOSED_BRACE,      "}")

#define DOUBLE_CHARACTER_TOKENS(X)

#define TRIPPLE_CHARACTER_TOKENS(X)

#define CHARACTER_TOKENS(X)         \
    TRIPPLE_CHARACTER_TOKENS(X)     \
    DOUBLE_CHARACTER_TOKENS(X)      \
    SINGLE_CHARACTER_TOKENS(X)

#define KEYWORD_TOKENS(X)

#define TOKENS(X)                   \
    X(EOF,               "")        \
    X(IDENTIFIER,        "")        \
    X(INTEGER,           "")        \
    CHARACTER_TOKENS(X)             \
    KEYWORD_TOKENS(X)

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
