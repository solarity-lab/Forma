#include "semantic.h"

int SemanticCheckAndGetType(struct Ast* ast, struct Scope* scope) {
    switch (ast->type) {
        case AST_IDENTIFIER: return ScopeLookup(scope, ast->IDENTIFIER.value)->type;
        case AST_FUNCTION_CALL: return ScopeLookup(scope, ast->FUNCTION_CALL.name)->type;
        case AST_BINARY_EXPRESSION: {
            int left = SemanticCheckAndGetType(ast->BINARY_EXPR.left, scope);
            int right = SemanticCheckAndGetType(ast->BINARY_EXPR.right, scope);

            if (left == FLOAT_T || right == FLOAT_T)
                return FLOAT_T;

            return INT_T;
        }
        case AST_LITERAL: return INT_T;
    }
}

void SemanticCheck(struct Ast* ast, struct Scope* scope) {
    switch (ast->type) {
        case AST_BLOCK: SemanticCheckBlockStatement(ast, scope); return;
        case AST_BINARY_EXPRESSION: SemanticCheckBinaryExpression(ast, scope); return;
        case AST_FUNCTION_CALL: SemanticCheckFunctionCallExpression(ast, scope); return;
        case AST_IDENTIFIER: SemanticCheckIdentifierExpression(ast, scope); return;
        case AST_LITERAL: SemanticCheckLiteralExpression(ast, scope); return;
        case AST_RETURN: SemanticCheckReturnStatement(ast, scope); return;
        case AST_FUNCTION: SemanticCheckFunctionStatement(ast, scope); return;
        case AST_ASSIGN: SemanticCheckAssignmentStatement(ast, scope); return;
        case AST_LET: SemanticCheckLetStatement(ast, scope); return;
    }

    ErrorSyntaxError(Stringf("Expected ast type: %d", ast->type), ast->line, ast->column, ast->file);
    return;
}

void SemanticCheckProgram(struct Ast* ast, struct Scope* scope) {
    if (!ast) ErrorSyntaxError("Expected program.", ast->line, ast->column, ast->file);
    if (ast->type != AST_PROGRAM) ErrorSyntaxError("Expected type program.", ast->line, ast->column, ast->file);

    struct Ast* block = ast->PROGRAM.body;
    if (!block) ErrorSyntaxError("Expected block.", ast->line, ast->column, ast->file);
    if (block->type != AST_BLOCK) ErrorSyntaxError("Expected type block.", ast->line, ast->column, ast->file);

    for (int i = 0; i < block->BLOCK.count; i++) {
        struct Ast* statement = block->BLOCK.body[i];

        if (statement->type != AST_FUNCTION && statement->type != AST_LET)
            ErrorSyntaxError("Only declarations allowed at global scope.", statement->line, statement->column, statement->file);

        SemanticCheck(statement, scope);
    }
}

void SemanticCheckBlockStatement(struct Ast* ast, struct Scope* scope) {
    for (int i = 0; i < ast->BLOCK.count; i++) {
        SemanticCheck(ast->BLOCK.body[i], scope);
    }
}

void SemanticCheckBinaryExpression(struct Ast* ast, struct Scope* scope) {
    SemanticCheck(ast->BINARY_EXPR.left, scope);
    SemanticCheck(ast->BINARY_EXPR.right, scope);
}

void SemanticCheckFunctionCallExpression(struct Ast* ast, struct Scope* scope) {
    struct Ast* args = ast->FUNCTION_CALL.args;
    int argc = ast->FUNCTION_CALL.argc;

    char* name = ast->FUNCTION_CALL.name;

    if (!ScopeLookup(scope, name)) ErrorSyntaxError("Function does not exist.", ast->line, ast->column, ast->file);

    struct Symbol* symbol = ScopeLookup(scope, name);

    if (argc != symbol->argc) ErrorSyntaxError("Expected size of arguments.", ast->line, ast->column, ast->file);

    for (int i = 0; i < argc; i++) {
        struct Ast* arg = args->BLOCK.body[i];

        SemanticCheck(arg, scope);

        int type = SemanticCheckAndGetType(arg, scope);
        int argType = symbol->args[i];

        if (argType == FLOAT_T) arg->cast_to_float = 1;
        if (argType == INT_T) arg->cast_to_int = 1;
        if (argType == CHAR_T) arg->cast_to_char = 1;
    }
}

void SemanticCheckIdentifierExpression(struct Ast* ast, struct Scope* scope) {
    char* name = ast->IDENTIFIER.value;
    if (!ScopeLookup(scope, name)) ErrorSyntaxError("Variable does not exist.", ast->line, ast->column, ast->file);
}

void SemanticCheckLiteralExpression(struct Ast* ast, struct Scope* scope) {
    return;
}

void SemanticCheckReturnStatement(struct Ast* ast, struct Scope* scope) {
    SemanticCheck(ast->RETURN.expression, scope);
    int type = SemanticCheckAndGetType(ast->RETURN.expression, scope);
    int returnType = scope->type;

    if (type != returnType) ErrorSyntaxError("Type mismatch.", ast->line, ast->column, ast->file);
}

void SemanticCheckFunctionStatement(struct Ast* ast, struct Scope* scope) {
    struct Scope* newScope = ScopeNew();

    newScope->parent = scope;
    newScope->global = scope->global;

    char* name = ast->FUNCTION.name;
    int type = ast->FUNCTION.type;

    newScope->type = type;

    struct Symbol* symbol = ScopeLookup(scope, name);
    if (symbol) ErrorSyntaxError("Function already exists.", ast->line, ast->column, ast->file);

    symbol = SymbolInit(name, type);

    for (int i = 0; i < ast->FUNCTION.argc; i++) {
        struct Ast* arg = ast->FUNCTION.args[i];
        char* name = arg->LET.name;
        int type = arg->LET.type;

        if (SymbolAlreadyExists(newScope, name)) ErrorSyntaxError("Argument already exists.", arg->line, arg->column, arg->file);

        struct Symbol* argument = SymbolInit(name, type);
        ScopeStore(newScope, argument);

        SymbolAddArg(symbol, type);
    }

    ScopeStore(scope, symbol);

    struct Ast* block = ast->FUNCTION.body;

    SemanticCheckBlockStatement(block, newScope);
}

void SemanticCheckAssignmentStatement(struct Ast* ast, struct Scope* scope) {
    char* name = ast->ASSIGN.name;

    struct Symbol* symbol = ScopeLookup(scope, name);
    if (!symbol)
        ErrorSyntaxError("Variable does not exist.", ast->line, ast->column, ast->file);

    SemanticCheck(ast->ASSIGN.expression, scope);

    int type = SemanticCheckAndGetType(ast->ASSIGN.expression, scope);
    int realType = symbol->type;

    if (realType == FLOAT_T) ast->ASSIGN.expression->cast_to_float = 1;
    if (realType == INT_T) ast->ASSIGN.expression->cast_to_int = 1;
    if (realType == CHAR_T) ast->ASSIGN.expression->cast_to_char = 1;
}

void SemanticCheckLetStatement(struct Ast* ast, struct Scope* scope) {
    char* name = ast->LET.name;

    SemanticCheck(ast->LET.expression, scope);
    int exprType = SemanticCheckAndGetType(ast->LET.expression, scope);
    int realType = ast->LET.type;

    if (realType == FLOAT_T) ast->LET.expression->cast_to_float = 1;
    if (realType == INT_T) ast->LET.expression->cast_to_int = 1;
    if (realType == CHAR_T) ast->LET.expression->cast_to_char = 1;

    if (SymbolAlreadyExists(scope, name))
        ErrorSyntaxError("Variable already exists.", ast->line, ast->column, ast->file);

    ScopeStore(scope, SymbolInit(name, realType));
}
