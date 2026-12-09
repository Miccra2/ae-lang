#include "lexer.h"

bool lexer_ends(Lexer *lexer, ssize_t offset) {
    return lexer->position.end + offset >= lexer->ctx->eof;
}

bool lexer_try_chars(Lexer *lexer, const char *chars) {
    if (lexer_ends(lexer, 0))
        return false;
    for (size_t i = 0; i < strlen(chars); i++)
        if (*lexer->position.end == chars[i])
            return true;
    return false;
}

bool lexer_is_string(Lexer *lexer, const char *string) {
    size_t len = strlen(string);
    if (lexer_ends(lexer, len))
        return false;
    for (size_t i = 0; i < len; i++)
        if (lexer->position.end[i] != string[i])
            return false;
    return true;
}

Token lexer_get_token(Lexer *lexer) {
    while (!lexer_ends(lexer, 0)) {
        if (lexer_try_chars(lexer, LEX_WHITESPACE)) {
            if (lexer_is_string(lexer, LEX_NEWLINE)) {
                lexer->position.offset = lexer->position.end + sizeof(LEX_NEWLINE) - 1;
                lexer->position.line++;
            }
            lexer->position.end++;
        } else if (lexer_is_string(lexer, LEX_LINE_COMMENT)) {
            while (!lexer_ends(lexer, 0) && !lexer_is_string(lexer, LEX_NEWLINE))
                lexer->position.end++;
        } else if (lexer_is_string(lexer, LEX_BEGIN_BLOCK_COMMENT)) {
            lexer->position.end += 2;
            while (!lexer_ends(lexer, 0) && !lexer_is_string(lexer, LEX_END_BLOCK_COMMENT)) {
                if (lexer_is_string(lexer, LEX_NEWLINE)) {
                    lexer->position.offset = lexer->position.end + sizeof(LEX_NEWLINE) - 1;
                    lexer->position.line++;
                }
                lexer->position.end++;
            }
            lexer->position.end += 2;
        } else {
            break;
        }
    }

    Token token = TOKEN_EOF;
    lexer->position.begin = lexer->position.end;
    if (lexer_ends(lexer, 0))
        return token;

    if (lexer_is_string(lexer, "=")) token = TOKEN_EQUALS;
    else if (lexer_is_string(lexer, "+")) token = TOKEN_PLUS;
    else if (lexer_is_string(lexer, "-")) token = TOKEN_MINUS;
    else if (lexer_is_string(lexer, "*")) token = TOKEN_ASTERISK;
    else if (lexer_is_string(lexer, "/")) token = TOKEN_SLASH;
    else if (lexer_is_string(lexer, ",")) token = TOKEN_COMMA;
    else if (lexer_is_string(lexer, ";")) token = TOKEN_SEMI_COLON;
    else if (lexer_is_string(lexer, "(")) token = TOKEN_OPENED_PARENTHESE;
    else if (lexer_is_string(lexer, ")")) token = TOKEN_CLOSED_PARENTHESE;
    else if (lexer_is_string(lexer, "{")) token = TOKEN_OPENED_BRACE;
    else if (lexer_is_string(lexer, "}")) token = TOKEN_CLOSED_BRACE;
    else if (lexer_try_chars(lexer, LEX_DIGIT)) {
        while (!lexer_ends(lexer, 0) && lexer_try_chars(lexer, LEX_DIGIT))
            lexer->position.end++;
        return TOKEN_INTEGER;
    } else if (lexer_try_chars(lexer, LEX_ALPHA_NUMERIC)) {
        while (!lexer_ends(lexer, 0) && lexer_try_chars(lexer, LEX_ALPHA_NUMERIC))
            lexer->position.end++;
        return TOKEN_IDENTIFIER;
    }

    lexer->position.end++;
    return token;
}

void lexer_tokenise(Lexer *lexer) {
    Token token = lexer_get_token(lexer);
    while (!lexer_ends(lexer, 0)) {
        DA_PUSH(lexer->ctx->tokens,    token);
        DA_PUSH(lexer->ctx->positions, lexer->position);
        token = lexer_get_token(lexer);
    }
}
