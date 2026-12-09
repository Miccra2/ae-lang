#ifndef __AST_H__
#define __AST_H__ 1

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

#include "array.h"

#define INFIXS(X)       \
    X(EQUALS,   "=")    \
    X(PLUS,     "+")    \
    X(MINUS,    "-")    \
    X(ASTERISK, "*")    \
    X(SLASH,    "/")

#define EXPRESSIONS(X)  \
    X(VALUE)            \
    X(VARIABLE)         \
    X(INFIX)            \
    X(CALL)

#define STATEMENTS(X)   \
    X(EXPRESSION)       \
    X(BLOCK)

typedef struct _Expression Expression;
typedef struct _Statement  Statement;

typedef enum {
#define INFIX(name, ...) INFIX_##name,
    INFIXS(INFIX)
#undef INFIX
    INFIX_COUNT,
} InfixOperator;

extern const char *infix_operator[];

typedef struct {
    InfixOperator op;
    Expression    *lhs;
    Expression    *rhs;
} InfixExpression;

typedef struct {
    size_t     capacity;
    size_t     length;
    Expression **buffer;
} Arguments;

typedef struct {
    char      *name;
    Arguments arguments;
} CallExpression;

typedef enum {
#define EXPRESSION(name, ...) EXPRESSION_##name,
    EXPRESSIONS(EXPRESSION)
#undef EXPRESSION
    EXPRESSION_COUNT,
} ExpressionKind;

extern const char *expression_name[];

struct _Expression {
    ExpressionKind kind;
    size_t         begin;
    size_t         end;
    union {
        ssize_t         value;
        char            *variable;
        InfixExpression infix;
        CallExpression  call;
    };
};

typedef struct {
    size_t    capacity;
    size_t    length;
    Statement **buffer;
} BlockStatement;

typedef enum {
#define STATEMENT(name, ...) STATEMENT_##name,
    STATEMENTS(STATEMENT)
#undef STATEMENT
    STATEMENT_COUNT,
} StatementKind;

extern const char *statement_name[];

struct _Statement {
    StatementKind kind;
    size_t        begin;
    size_t        end;
    union {
        Expression     *expression;
        BlockStatement block;
    };
};

void expression_delete(Expression *expression);
void statement_delete(Statement *statement);

#endif // __AST_H__
