#include "context.h"

Context context_init(char *path) {
    FILE *pf = fopen(path, "r");
    if (!pf) {
        fprintf(stderr, "Error: %s: Could not open file!\n", path);
        exit(1);
    }
    fseek(pf, 0, SEEK_END);
    size_t size = ftell(pf);
    char *buffer = malloc(size);
    if (!buffer) {
        fprintf(stderr, "Error: %s: Could not allocate text buffer!\n", path);
        exit(1);
    }
    rewind(pf);
    fread(buffer, 1, size, pf);
    fclose(pf);
    return (Context){
        .path      = path,
        .text      = buffer,
        .eof       = buffer + size,
        .tokens    = (TokenBuffer)DA_EMPTY,
        .positions = (PositionBuffer)DA_EMPTY,
    };
}

void context_delete(Context *ctx) {
    DA_FREE(ctx->tokens);
    DA_FREE(ctx->positions);
}

void print_token(char *path, Token token, Position position) {
    switch (token) {
    case TOKEN_IDENTIFIER:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = \"%s\"\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token, position_to_string(position));
        break;
    case TOKEN_INTEGER:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = %s\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token, position_to_string(position));
        break;
#define TOKEN(name, tok) case TOKEN_##name: printf("Info: %zu:%zu:%s: Token: %s(%zu)=`%s`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token, tok); break;
    CHARACTER_TOKENS(TOKEN)
#undef TOKEN
    default:
        printf("Info: %zu:%zu:%s: Token: Unknown\n", position.line, position_column(position), path);
        break;
    }
}

void print_tokens(Context *ctx) {
    for (size_t i = 0; i < ctx->tokens.length; i++)
        print_token(ctx->path, DA_GET(ctx->tokens, i), DA_GET(ctx->positions, i));
}

void print_expression(Context *ctx, Expression *expression, int level) {
    Position pos = DA_GET(ctx->positions, expression->begin);
    switch (expression->kind) {
    case EXPRESSION_VALUE: 
        printf(
            "Info: %zu:%zu:%s: %*sExpression: %s(%zu) = `%zi`\n", 
            pos.line, position_column(pos), ctx->path, 
            level * 4, "", 
            expression_name[(size_t)expression->kind], 
            (size_t)expression->kind, 
            expression->value
        );
        break;
    case EXPRESSION_VARIABLE: 
        printf(
            "Info: %zu:%zu:%s: %*sExpression: %s(%zu) = `%s`\n",
            pos.line, position_column(pos), ctx->path,
            level * 4, "",
            expression_name[(size_t)expression->kind],
            (size_t)expression->kind, 
            expression->variable
        );
        break;
    case EXPRESSION_INFIX:
        printf(
            "Info: %zu:%zu:%s: %*sExpression: %s(%zu) = `%s`\n", 
            pos.line, position_column(pos), ctx->path, 
            level * 4, "", 
            expression_name[(size_t)expression->kind], 
            (size_t)expression->kind,
            infix_operator[(size_t)expression->infix.op]
        );
        print_expression(ctx, expression->infix.lhs, level + 1);
        print_expression(ctx, expression->infix.rhs, level + 1);
        break;
    case EXPRESSION_CALL:
        printf(
            "Info: %zu:%zu:%s: %*sExpression: %s(%zu) = `%s`\n",
            pos.line, position_column(pos), ctx->path,
            level * 4, "",
            expression_name[(size_t)expression->kind],
            (size_t)expression->kind,
            expression->call.name
        );
        for (size_t i = 0; i < expression->call.arguments.length; i++)
            print_expression(ctx, DA_GET(expression->call.arguments, i), level + 1);
        break;
    default:
        printf("Info: %zu:%zu:%s: %*sExpression: Unknown\n", pos.line, position_column(pos), ctx->path, level * 4, "");
        break;
    }
}

void print_statement(Context *ctx, Statement *statement, int level) {
    Position pos = DA_GET(ctx->positions, statement->begin);
    switch (statement->kind) {
    case STATEMENT_EXPRESSION:
        printf(
            "Info: %zu:%zu:%s: %*sStatement: %s(%zu)\n", 
            pos.line, position_column(pos), ctx->path, 
            level * 4, "", 
            statement_name[(size_t)statement->kind], 
            (size_t)statement->kind
        );
        print_expression(ctx, statement->expression, level + 1);
        break;
    case STATEMENT_BLOCK:
        printf(
            "Info: %zu:%zu:%s: %*sStatement: %s(%zu)\n",
            pos.line, position_column(pos), ctx->path,
            level * 4, "",
            statement_name[(size_t)statement->kind],
            (size_t)statement->kind
        );
        for (size_t i = 0; i < statement->block.length; i++)
            print_statement(ctx, DA_GET(statement->block, i), level + 1);
        break;
    default:
        printf("Info: %zu:%zu:%s: %*sStatement: Unknown\n", pos.line, position_column(pos), ctx->path, level * 4, "");
        break;
    }
}

void print_ast(Context *ctx) {
    print_statement(ctx, ctx->statement, 0);
}
