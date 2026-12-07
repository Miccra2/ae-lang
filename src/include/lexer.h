#ifndef __LEXER_H__
#define __LEXER_H__ 1

#include <stddef.h>
#include <stdbool.h>

#include "context.h"
#include "position.h"

typedef struct {
    Context  *ctx;
    Position position;
} Lexer;

#ifndef _WIN32
#define LEX_NEWLINE "\r\n"
#else  // _WIN32
#define LEX_NEWLINE "\n"
#endif // _WIN32

#define LEX_WHITESPACE          " \r\n\t"
#define LEX_LINE_COMMENT        "//"
#define LEX_BEGIN_BLOCK_COMMENT "/*"
#define LEX_END_BLOCK_COMMENT   "*/"
#define LEX_DIGIT               "0123456789"
#define LEX_UPPER               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LEX_LOWER               "abcdefghijklmnopqrstuvwxyz"
#define LEX_ALPHA               LEX_UPPER LEX_LOWER
#define LEX_ALPHA_NUMERIC       "_" LEX_DIGIT LEX_ALPHA

bool lexer_ends(Lexer *lexer, ssize_t offset);
bool lexer_try_chars(Lexer *lexer, const char *chars);
bool lexer_is_string(Lexer *lexer, const char *string);
Token lexer_get_token(Lexer *lexer);
void lexer_tokenise(Lexer *lexer);

#endif // __LEXER_H__
