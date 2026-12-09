#ifndef __CONTEXT_H__
#define __CONTEXT_H__ 1

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "ast.h"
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
    Statement      *statement;
} Context;

Context context_init(char *path);
void context_delete(Context *ctx);
void print_token(char *path, Token token, Position position);
void print_tokens(Context *ctx);
void print_expression(Context *ctx, Expression *expression, int level);
void print_statement(Context *ctx, Statement *statement, int level);
void print_ast(Context *ctx);

#endif // __CONTEXT_H__
