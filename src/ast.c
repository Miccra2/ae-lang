#include "ast.h"

const char *infix_operator[] = {
#define INFIX(name, ...) #name,
    INFIXS(INFIX)
#undef INFIX
    "COUNT",
};

const char *expression_name[] = {
#define EXPRESSION(name, ...) #name,
    EXPRESSIONS(EXPRESSION)
#undef EXPRESSION
    "COUNT",
};

const char *statement_name[] = {
#define STATEMENT(name, ...) #name,
    STATEMENTS(STATEMENT)
#undef STATEMENT
    "COUNT",
};

void expression_delete(Expression *expression) {
    switch (expression->kind) {
    case EXPRESSION_VALUE:
        break;
    case EXPRESSION_VARIABLE:
        free(expression->variable);
        break;
    case EXPRESSION_INFIX:
        expression_delete(expression->infix.lhs);
        expression_delete(expression->infix.rhs);
        free(expression->infix.lhs);
        free(expression->infix.rhs);
        break;
    case EXPRESSION_CALL:
        free(expression->call.name);
        for (size_t i = 0; i < expression->call.arguments.length; i++)
            expression_delete(DA_GET(expression->call.arguments, i));
        DA_FREE(expression->call.arguments);
        break;
    default:
        fprintf(stderr, "Error: Could not delete expression: %zu!\n", (size_t)expression->kind);
        break;
    }
}

void statement_delete(Statement *statement) {
    switch (statement->kind) {
    case STATEMENT_EXPRESSION:
        expression_delete(statement->expression);
        break;
    case STATEMENT_BLOCK:
        for (size_t i = 0; i < statement->block.length; i++)
            statement_delete(DA_GET(statement->block, i));
        DA_FREE(statement->block);
        break;
    default: 
        fprintf(stderr, "Error: Cannot delete statement: %zu!\n", (size_t)statement->kind); 
        break;
    }
}
