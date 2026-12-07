#ifndef __CONTEXT_H__
#define __CONTEXT_H__ 1

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "array.h"
#include "token.h"
#include "position.h"

typedef struct {
    size_t length;
    char   *buffer;
} String;

typedef struct {
    char           *path;
    char           *text;
    char           *eof;
    TokenBuffer    tokens;
    PositionBuffer positions;
} Context;

Context context_init(char *path);
void print_token(char *path, Token token, Position position);
void print_tokens(Context *ctx);

#endif // __CONTEXT_H__
