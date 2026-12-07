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

void print_token(char *path, Token token, Position position) {
    switch (token) {
    case TOKEN_IDENTIFIER:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = \"%s\"\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token, position_to_string(position));
        break;
    case TOKEN_INTEGER:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = %s\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token, position_to_string(position));
        break;
    case TOKEN_EQUALS: 
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `=`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token); 
        break;
    case TOKEN_PLUS:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `+`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_MINUS:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `-`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_ASTERISK:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `*`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_SLASH:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `/`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_COMMA:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `,`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_SEMI_COLON:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `;`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_OPENED_PARENTHESE:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `(`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    case TOKEN_CLOSED_PARENTHESE:
        printf("Info: %zu:%zu:%s: Token: %s(%zu) = `)`\n", position.line, position_column(position), path, token_name[(size_t)token], (size_t)token);
        break;
    default:
        printf("Info: %zu:%zu:%s: Token: Unknown\n", position.line, position_column(position), path);
        break;
    }
}

void print_tokens(Context *ctx) {
    for (size_t i = 0; i < ctx->tokens.length; i++)
        print_token(ctx->path, ctx->tokens.buffer[i], ctx->positions.buffer[i]);
}
