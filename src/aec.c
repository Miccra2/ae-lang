#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define CLEAR  "\033[0m"
#define RED    "\033[38;5;9m"
#define GREEN  "\033[38;5;10m"
#define YELLOW "\033[38;5;11m"
#define BLUE   "\033[38;5;12m"

#ifdef _WIN32
#define LEXER_NEWLINE "\r\n"
#else  // _WIN32
#define LEXER_NEWLINE "\n"
#endif // _WIN32

#define LEXER_WHITESPACE          " \r\n\t"
#define LEXER_LINE_COMMENT        "//"
#define LEXER_BLOCK_COMMENT_BEGIN "/*"
#define LEXER_BLOCK_COMMENT_END   "*/"
#define LEXER_DIGIT               "0123456789"
#define LEXER_UPPER               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LEXER_LOWER               "abcdefghijklmnopqrstuvwxyz"
#define LEXER_ALPHA               LEXER_UPPER LEXER_LOWER
#define LEXER_ALPHA_NUMERIC       "_" LEXER_DIGIT LEXER_ALPHA

typedef enum {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_INTEGER,
    TOKEN_EQUALS,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_ASTERISK,
    TOKEN_SLASH,
    TOKEN_SEMI_COLON,
    TOKEN_OPENED_PARENTHESE,
    TOKEN_CLOSED_PARENTHESE,
    TOKEN_COUNT,
} Token;

typedef struct {
    const char *path;
    FILE       *pf;
    char       *text;
    char       *eof;
} FileInfo;

typedef struct {
    char   *begin;
    char   *end;
    char   *offset;
    size_t line;
} Position;

typedef struct {
    FileInfo *file;
    Position position;
    Token    token;
} Lexer;

void read_entire_file(FileInfo *file);
size_t token_get_precedence(Token token);
void print_token(Lexer *lexer);
void print_tokens(Lexer *lexer);
bool lexer_ends(Lexer *lexer, ssize_t offset);
bool lexer_try_chars(Lexer *lexer, const char *chars);
bool lexer_is_string(Lexer *lexer, const char *string);
Token lexer_get_token(Lexer *lexer);

void read_entire_file(FileInfo *file) {
    file->pf = fopen(file->path, "r");
    if (file->pf == NULL) {
        fprintf(stderr, RED "Error:" GREEN " %s:" CLEAR " Could not open file!\n", file->path);
        exit(1);
    }
    fseek(file->pf, 0, SEEK_END);
    size_t size = ftell(file->pf);
    file->text = malloc(size);
    file->eof = file->text + size;
    if (file->text == NULL) {
        fprintf(stderr, RED "Error:" GREEN " %s:" CLEAR " Could not allocate text buffer!\n", file->path);
        exit(1);
    }
    rewind(file->pf);
    fread(file->text, sizeof(char), size, file->pf);
    fclose(file->pf);
    file->pf = NULL;
}

size_t token_get_precedence(Token token) {
    switch (token) {
    case TOKEN_PLUS:
    case TOKEN_MINUS:
        return 1;
    case TOKEN_ASTERISK:
    case TOKEN_SLASH:
        return 2;
    default: return 0;
    }
}

void print_token(Lexer *lexer) {
    const char *path = lexer->file->path;
    const char *text = lexer->position.begin;
    size_t len  = lexer->position.end - text;
    size_t line = lexer->position.line;
    size_t col  = text - lexer->position.offset + 1;
    switch (lexer->token) {
    case TOKEN_IDENTIFIER:        printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token=Identifier(%.*s)\n", line, col, path, (int)len, text); break;
    case TOKEN_INTEGER:           printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token=Integer(%.*s)\n",    line, col, path, (int)len, text); break;
    case TOKEN_EQUALS:            printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_PLUS:              printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_MINUS:             printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_ASTERISK:          printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_SLASH:             printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_SEMI_COLON:        printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_OPENED_PARENTHESE: printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    case TOKEN_CLOSED_PARENTHESE: printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token='%.*s'\n",           line, col, path, (int)len, text); break;
    default:                      printf(BLUE "Info: " GREEN "%zu:%zu:%s: " CLEAR "Token=Undefined\n",        line, col, path);                 break;
    }
}

void print_tokens(Lexer *lexer) {
    lexer_get_token(lexer);
    while (!lexer_ends(lexer, 0)) {
        print_token(lexer);
        lexer_get_token(lexer);
    }
}

bool lexer_ends(Lexer *lexer, ssize_t offset) {
    return lexer->position.end + offset >= lexer->file->eof;
}

bool lexer_try_chars(Lexer *lexer, const char *chars) {
    if (lexer_ends(lexer, 0))
        return false;
    while (*chars != 0)
        if (*lexer->position.end == *chars++)
            return true;
    return false;
}

bool lexer_is_string(Lexer *lexer, const char *string) {
    return !strncmp(lexer->position.end, string, strlen(string));
}

Token lexer_get_token(Lexer *lexer) {
    while (!lexer_ends(lexer, 0)) {
        if (lexer_try_chars(lexer, LEXER_WHITESPACE)) {
            if (lexer_is_string(lexer, LEXER_NEWLINE)) {
                lexer->position.offset = lexer->position.end + 1;
                lexer->position.line++;
#ifdef _WIN32
                lexer->position.end++;
#endif // _WIN32
            }
            lexer->position.end++;
        } else if (lexer_is_string(lexer, LEXER_LINE_COMMENT)) {
            while (!lexer_ends(lexer, 0) && !lexer_is_string(lexer, LEXER_NEWLINE))
                lexer->position.end++;
        } else if (lexer_is_string(lexer, LEXER_BLOCK_COMMENT_BEGIN)) {
            lexer->position.end += 2;
            while (!lexer_ends(lexer, 0) && !lexer_is_string(lexer, LEXER_BLOCK_COMMENT_END))
                lexer->position.end++;
            lexer->position.end += 2;
        } else {
            break;
        }
    }

    lexer->token = TOKEN_EOF;
    lexer->position.begin = lexer->position.end;
    if (lexer_ends(lexer, 0)) return lexer->token;
    else if (lexer_is_string(lexer, "=")) lexer->token = TOKEN_EQUALS;
    else if (lexer_is_string(lexer, "+")) lexer->token = TOKEN_PLUS;
    else if (lexer_is_string(lexer, "-")) lexer->token = TOKEN_MINUS;
    else if (lexer_is_string(lexer, "*")) lexer->token = TOKEN_ASTERISK;
    else if (lexer_is_string(lexer, "/")) lexer->token = TOKEN_SLASH;
    else if (lexer_is_string(lexer, ";")) lexer->token = TOKEN_SEMI_COLON;
    else if (lexer_is_string(lexer, "(")) lexer->token = TOKEN_OPENED_PARENTHESE;
    else if (lexer_is_string(lexer, ")")) lexer->token = TOKEN_CLOSED_PARENTHESE;
    else if (lexer_try_chars(lexer, LEXER_DIGIT)) {
        while (lexer_try_chars(lexer, LEXER_DIGIT))
            lexer->position.end++;
        return lexer->token = TOKEN_INTEGER;
    } else if (lexer_try_chars(lexer, LEXER_ALPHA_NUMERIC)) {
        while (lexer_try_chars(lexer, LEXER_ALPHA_NUMERIC))
            lexer->position.end++;
        return lexer->token = TOKEN_IDENTIFIER;
    }

    lexer->position.end++;
    return lexer->token;
}

int main() {
    FileInfo input  = { .path="test.aec" };
    //FileInfo output = { .path="test.asm" };
    read_entire_file(&input);
    Lexer lexer = { .file=&input, .position={ .begin=input.text, .end=input.text, .offset=input.text, .line=1 }, .token=TOKEN_EOF, };
    print_tokens(&lexer);
    return 0;
}
