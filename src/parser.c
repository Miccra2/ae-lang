#include "parser.h"

bool parser_ends(Parser *parser, ssize_t offset) {
    return parser->index + offset >= parser->ctx->tokens.length;
}

bool parser_try_tokens(Parser *parser, Token tokens[], size_t length) {
    if (parser_ends(parser, 0))
        return false;
    for (size_t i = 0; i < length; i++)
        if (DA_GET(parser->ctx->tokens, parser->index) == tokens[i])
            return true;
    return false;
}

bool parser_expect_token(Parser *parser, Token token) {
    return !parser_ends(parser, 0) && DA_GET(parser->ctx->tokens, parser->index) == token;
}

bool parser_expect_tokens(Parser *parser, Token tokens[], size_t length) {
    if (parser_ends(parser, length))
        return false;
    for (size_t i = 0; i < length; i++)
        if (DA_GET(parser->ctx->tokens, parser->index + i) != tokens[i])
            return false;
    return true;
}

Expression *parser_parse_value_expression(Parser *parser) {
    Expression *expr = malloc(sizeof(Expression));
    Position pos = DA_GET(parser->ctx->positions, parser->index);
    
    ssize_t value = 0;
    for (char *c = pos.begin; c < pos.end; c++) {
        value *= 10;
        value += *c - '0';
    }
    
    *expr = (Expression){
        .kind  = EXPRESSION_VALUE,
        .begin = parser->index,
        .end   = ++parser->index,
        .value = value,
    };
    
    return expr;
}

Expression *parser_parse_variable_expression(Parser *parser) {
    Expression *expr = malloc(sizeof(Expression));
    Position pos = DA_GET(parser->ctx->positions, parser->index);
    
    *expr = (Expression){
        .kind     = EXPRESSION_VARIABLE,
        .begin    = parser->index,
        .end      = ++parser->index,
        .variable = position_to_string(pos),
    };
    
    return expr;
}

Expression *parser_parse_infix_expression(Parser *parser, InfixOperator op, Expression *lhs, size_t index) {
    size_t prec = get_token_precedence(DA_GET(parser->ctx->tokens, parser->index));
    parser->index++;
    Expression *expr = malloc(sizeof(Expression));
    Expression *rhs  = parser_parse_expression(parser, prec);
    
    *expr = (Expression){
        .kind  = EXPRESSION_INFIX,
        .begin = index,
        .end   = parser->index,
        .infix = (InfixExpression){ .op=op, .lhs=lhs, .rhs=rhs, },
    };
    
    return expr;
}

Expression *parser_parse_call_expression(Parser *parser) {
    size_t index = parser->index;
    Arguments args = (Arguments)DA_EMPTY;
    Expression *expr = malloc(sizeof(Expression));
    parser->index += 2;

    while (!parser_ends(parser, 0) && !parser_expect_token(parser, TOKEN_CLOSED_PARENTHESE)) {
        DA_PUSH(args, parser_parse_expression(parser, 0));
        if (!parser_expect_token(parser, TOKEN_COMMA))
            break;
        parser->index++;
    }
    
    if (!parser_expect_token(parser, TOKEN_CLOSED_PARENTHESE)) {
        Token    tok  = DA_GET(parser->ctx->tokens,    parser->index);
        Position pos = DA_GET(parser->ctx->positions, parser->index);
        fprintf(
            stderr, 
            "Error: %zu:%zu:%s: Expected token `%s` at end of call expression but got `%s` token!\n", 
            pos.line, position_column(pos), parser->ctx->path, 
            token_name[(size_t)TOKEN_CLOSED_PARENTHESE], token_name[(size_t)tok]
        );
        exit(1);
    }
    
    parser->index++;
    *expr = (Expression){
        .kind = EXPRESSION_CALL,
        .begin = index,
        .end = parser->index,
        .call = (CallExpression){ .name=position_to_string(DA_GET(parser->ctx->positions, index)), .arguments=args, },
    };
    
    return expr;
}

Expression *parser_parse_expression(Parser *parser, size_t precedence) {
    Expression *expr;
    size_t index = parser->index;
    
    Token tok = DA_GET(parser->ctx->tokens, parser->index);
    switch (tok) {
    case TOKEN_INTEGER: expr = parser_parse_value_expression(parser); break;
    case TOKEN_IDENTIFIER:
        if (parser_expect_tokens(parser, (Token[]){TOKEN_IDENTIFIER, TOKEN_OPENED_PARENTHESE}, 2))
            expr = parser_parse_call_expression(parser);
        else
            expr = parser_parse_variable_expression(parser);
        break;
    default:
        Position pos = DA_GET(parser->ctx->positions, parser->index);
        fprintf(
            stderr, 
            "Error: %zu:%zu:%s: Expected expression but got `%s`!\n", 
            pos.line, position_column(pos), parser->ctx->path, 
            token_name[(size_t)tok]
        );
        exit(1);
        break;
    }
    
    while (!parser_ends(parser, 0) && get_token_precedence(DA_GET(parser->ctx->tokens, parser->index)) > precedence) {
        switch (DA_GET(parser->ctx->tokens, parser->index)) {
        case TOKEN_EQUALS:   expr = parser_parse_infix_expression(parser, INFIX_EQUALS,   expr, index); break;
        case TOKEN_PLUS:     expr = parser_parse_infix_expression(parser, INFIX_PLUS,     expr, index); break;
        case TOKEN_MINUS:    expr = parser_parse_infix_expression(parser, INFIX_MINUS,    expr, index); break;
        case TOKEN_ASTERISK: expr = parser_parse_infix_expression(parser, INFIX_ASTERISK, expr, index); break;
        case TOKEN_SLASH:    expr = parser_parse_infix_expression(parser, INFIX_SLASH,    expr, index); break;
        default:             return expr;
        }
    }

    return expr;
}

Statement *parser_parse_expression_statement(Parser *parser) {
    size_t     index = parser->index;
    Statement  *stmt = malloc(sizeof(Statement));
    Expression *expr = parser_parse_expression(parser, 0);
    
    if (!parser_expect_token(parser, TOKEN_SEMI_COLON)) {
        Token    tok = DA_GET(parser->ctx->tokens,    parser->index);
        Position pos = DA_GET(parser->ctx->positions, parser->index);
        fprintf(
            stderr, 
            "Error: %zu:%zu:%s: Expected `%s` token at end of expression but got `%s` token!\n", 
            pos.line, position_column(pos), parser->ctx->path, 
            token_name[(size_t)TOKEN_SEMI_COLON], token_name[(size_t)tok]
        );
        exit(1);
    }
    
    parser->index++;
    *stmt = (Statement){
        .kind       = STATEMENT_EXPRESSION,
        .begin      = index,
        .end        = parser->index,
        .expression = expr,
    };
    
    return stmt;
}

Statement *parser_parse_block_statement(Parser *parser) {
    size_t         index = parser->index++;
    Statement      *stmt = malloc(sizeof(Statement));
    BlockStatement block = (BlockStatement)DA_EMPTY;
    
    while (!parser_ends(parser, 0) && !parser_expect_token(parser, TOKEN_CLOSED_BRACE)) {
        DA_PUSH(block, parser_parse_statement(parser));
    }

    if (!parser_expect_token(parser, TOKEN_CLOSED_BRACE)) {
        Token    tok = DA_GET(parser->ctx->tokens,    parser->index);
        Position pos = DA_GET(parser->ctx->positions, parser->index);
        fprintf(
            stderr, 
            "Error: %zu:%zu:%s: Expected `%s` toekn at end of block statement but got `%s` token!\n",
            pos.line, position_column(pos), parser->ctx->path,
            token_name[(size_t)TOKEN_CLOSED_BRACE], token_name[(size_t)tok]
        );
        exit(1);
    }

    parser->index++;
    *stmt = (Statement){
        .kind  = STATEMENT_BLOCK,
        .begin = index,
        .end   = parser->index,
        .block = block,
    };

    return stmt;
}

Statement *parser_parse_statement(Parser *parser) {
    Statement *stmt = NULL;
    
    switch (DA_GET(parser->ctx->tokens, parser->index)) {
    case TOKEN_OPENED_BRACE: stmt = parser_parse_block_statement(parser);      break;
    default:                 stmt = parser_parse_expression_statement(parser); break;
    }
    
    return stmt;
}

void parser_parse(Parser *parser) {
    parser->ctx->statement = parser_parse_statement(parser);
}
