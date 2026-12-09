#include <stdio.h>

#include "lexer.h"
#include "parser.h"
#include "context.h"

int main() {
    char *source = "test.aec";
    Context ctx = context_init(source);
    Lexer lexer = (Lexer){ .ctx=&ctx, .position=(Position){ .begin=ctx.text, .end=ctx.text, .offset=ctx.text, .line=1, }, };
    Parser parser = (Parser){ .ctx=&ctx, .index=0, };
    lexer_tokenise(&lexer);
    //print_tokens(&ctx);
    parser_parse(&parser);
    print_ast(&ctx);
    return 0;
}
