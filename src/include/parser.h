#ifndef __PARSER_H__
#define __PARSER_H__ 1

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#include "ast.h"
#include "token.h"
#include "context.h"
#include "position.h"

typedef struct {
    Context *ctx;
    size_t  index;
} Parser;

bool parser_ends(Parser *parser, ssize_t offset);
bool parser_try_tokens(Parser *parser, Token tokens[], size_t length);
bool parser_expect_token(Parser *parser, Token token);
bool parser_expect_tokens(Parser *parser, Token tokens[], size_t length);
Expression *parser_parse_value_expression(Parser *parser);
Expression *parser_parse_variable_expression(Parser *parser);
Expression *parser_parse_infix_expression(Parser *parser, InfixOperator op, Expression *lhs, size_t index);
Expression *parser_parse_call_expression(Parser *parser);
Expression *parser_parse_expression(Parser *parser, size_t precedence);
Statement *parser_parse_expression_statement(Parser *parser);
Statement *parser_parse_block_statement(Parser *parser);
Statement *parser_parse_statement(Parser *parser);
void parser_parse(Parser *parser);

#endif // __PARSER_H__
