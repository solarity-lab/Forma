#include "ast.h"

struct Ast* AstInit(enum AST_TYPE type) {
    struct Ast* ast = smalloc(sizeof(struct Ast));
    ast->type = type;

    ast->line = 0;
    ast->column = 0;
    ast->file = "stdin";

    ast->cast_to_int = 0;
    ast->cast_to_char = 0;
    ast->cast_to_float = 0;

    if (type == AST_BLOCK) {
        ast->BLOCK.body = scalloc(MAX_BODY, sizeof(struct Ast*));
        ast->BLOCK.count = 0;
        ast->BLOCK.capacity = MAX_BODY;
    }

    else if (type == AST_FUNCTION) {
        ast->FUNCTION.args = scalloc(MAX_ARGS, sizeof(char*));
        ast->FUNCTION.argc = 0;
        ast->FUNCTION.argc_capacity = MAX_ARGS;
        ast->FUNCTION.body = AstInit(AST_BLOCK);
        ast->FUNCTION.name = NULL;
        ast->FUNCTION.type = TOKEN_NULL;
    }

    else if (type == AST_RETURN) {
        ast->RETURN.expression = NULL;
    }

    else if (type == AST_BINARY_EXPRESSION) {
        ast->BINARY_EXPR.left = NULL;
        ast->BINARY_EXPR.right = NULL;
        ast->BINARY_EXPR.op = TOKEN_NULL;
    }

    else if (type == AST_LITERAL) {
        ast->LITERAL.value = 0.0f;
    }

    else if (type == AST_FUNCTION_CALL) {
        ast->FUNCTION_CALL.callee = NULL;
        ast->FUNCTION_CALL.args = AstInit(AST_BLOCK);
        ast->FUNCTION_CALL.argc = 0;
    }

    else if (type == AST_IDENTIFIER) {
        ast->IDENTIFIER.value = NULL;
    }

    else if (type == AST_LET) {
        ast->LET.name = NULL;
        ast->LET.expression = NULL;
        ast->LET.type = TOKEN_NULL;
    }

    else if (type == AST_CHAR) {
        ast->CHAR.c = 0;
    }

    else if (type == AST_ASSIGN) {
        ast->ASSIGN.expression = NULL;
        ast->ASSIGN.name = NULL;
    }

    else if (type == AST_PROGRAM) {
        ast->PROGRAM.body = AstInit(AST_BLOCK);
    }

    return ast;
}

struct Ast* AstMakeLiteral(double value) {
    struct Ast* ast = AstInit(AST_LITERAL);
    ast->LITERAL.value = value;
    return ast;
}

struct Ast* AstMakeIdentifier(char* name) {
    struct Ast* ast = AstInit(AST_IDENTIFIER);
    ast->IDENTIFIER.value = name;
    return ast;
}

struct Ast* AstMakeChar(char c) {
    struct Ast* ast = AstInit(AST_CHAR);
    ast->CHAR.c = c;
    return ast;
}

struct Ast* AstMakeParam(char* name, enum TOKEN_TYPE type) {
    struct Ast* ast = AstInit(AST_LET);
    ast->LET.name = name;
    ast->LET.type = type;
    return ast;
}

void AstAdd_BLOCK(struct Ast* block, struct Ast* ast) {
    if (!block) return;

    if (block->type != AST_BLOCK) return;

    if (block->BLOCK.count == block->BLOCK.capacity) {
        block->BLOCK.capacity *= 2;
        block->BLOCK.body = srealloc(block->BLOCK.body, block->BLOCK.capacity * sizeof(struct Ast*));
    }

    block->BLOCK.body[block->BLOCK.count++] = ast;
}

void AstAddArgs_FUNCTION(struct Ast* function, char* arg, enum TOKEN_TYPE type) {
    if (!function) return;

    if (function->type != AST_FUNCTION) return;

    if (function->FUNCTION.argc == function->FUNCTION.argc_capacity) {
        function->FUNCTION.argc_capacity *= 2;
        function->FUNCTION.args = srealloc(function->FUNCTION.args, function->FUNCTION.argc_capacity * sizeof(char*));
    }

    struct Ast* param = AstMakeParam(arg, type);

    param->line = function->line;
    param->column = function->column;
    param->file = function->file;

    function->FUNCTION.args[function->FUNCTION.argc++] = param;
}

struct Ast* AstMakeBinaryExpression(struct Ast* left, struct Ast* right, enum TOKEN_TYPE op) {
    struct Ast* ast = AstInit(AST_BINARY_EXPRESSION);
    ast->BINARY_EXPR.left = left;
    ast->BINARY_EXPR.right = right;
    ast->BINARY_EXPR.op = op;
    return ast;
}

static void AstPrintHelper(struct Ast* ast, int indent) {
    if (!ast) {
        printf("%*sNULL\n", indent, "");
        return;
    }
    
    switch (ast->type) {
        case AST_PROGRAM:
            printf("%*sPROGRAM\n", indent, "");
            AstPrintHelper(ast->PROGRAM.body, indent + 2);
            break;
            
        case AST_FUNCTION:
            printf("%*sFUNCTION: %s\n", indent, "", ast->FUNCTION.name);
            printf("%*sargs (%d):\n", indent + 2, "", ast->FUNCTION.argc);
            printf("%*sbody:\n", indent + 2, "");
            AstPrintHelper(ast->FUNCTION.body, indent + 4);
            break;
            
        case AST_BLOCK:
            printf("%*sBLOCK (%d statements)\n", indent, "", ast->BLOCK.count);
            for (int i = 0; i < ast->BLOCK.count; i++) {
                AstPrintHelper(ast->BLOCK.body[i], indent + 2);
            }
            break;
            
        case AST_BINARY_EXPRESSION:
            printf("%*sBINARY_EXPR (op: %d)\n", indent, "", ast->BINARY_EXPR.op);
            printf("%*sleft:\n", indent + 2, "");
            AstPrintHelper(ast->BINARY_EXPR.left, indent + 4);
            printf("%*sright:\n", indent + 2, "");
            AstPrintHelper(ast->BINARY_EXPR.right, indent + 4);
            break;
            
        case AST_IDENTIFIER:
            printf("%*sIDENTIFIER: %s\n", indent, "", ast->IDENTIFIER.value);
            break;
            
        case AST_LITERAL:
            printf("%*sLITERAL: %lld\n", indent, "", 
                   (long long)ast->LITERAL.value);
            break;
            
        case AST_CHAR:
            printf("%*sCHAR: '%c'\n", indent, "", ast->CHAR.c);
            break;
            
        case AST_FUNCTION_CALL:
            printf("%*sFUNCTION_CALL (%d args)\n", indent, "", 
                   ast->FUNCTION_CALL.argc);
            printf("%*scallee:\n", indent + 2, "");
            AstPrintHelper(ast->FUNCTION_CALL.callee, indent + 4);
            printf("%*sargs:\n", indent + 2, "");
            AstPrintHelper(ast->FUNCTION_CALL.args, indent + 4);
            break;
            
        case AST_RETURN:
            printf("%*sRETURN\n", indent, "");
            AstPrintHelper(ast->RETURN.expression, indent + 2);
            break;
            
        case AST_LET:
            printf("%*sVAR_DECL: %s (type: %d)\n", indent, "", 
                   ast->LET.name, ast->LET.type);
            if (ast->LET.expression) {
                printf("%*sinitialization:\n", indent + 2, "");
                if (ast->LET.expression == NULL) {
                    printf("%*sNULL\n", indent + 4, "");
                } else {
                    AstPrintHelper(ast->LET.expression, indent + 4);
                }
            }
            break;
        
        case AST_ASSIGN:
            printf("%*sASSIGN: %s\n", indent, "", ast->ASSIGN.name);
            AstPrintHelper(ast->ASSIGN.expression, indent + 2);
            break;
            
        default:
            printf("%*sUNKNOWN AST TYPE: %d\n", indent, "", ast->type);
            break;
    }
}

void AstPrint(struct Ast* ast) {
    AstPrintHelper(ast, 0);
}

void AstSetLine(struct Ast* ast, int line, int column, char* file) {
    ast->line = line;
    ast->column = column;
    ast->file = file;
}

int IsAstExpression(struct Ast* ast) {
    switch (ast->type) {
        case AST_BINARY_EXPRESSION:
        case AST_IDENTIFIER:
        case AST_LITERAL:
        case AST_CHAR:
        case AST_FUNCTION_CALL:
            return 1;
        default:
            return 0;
    }
}

void AstAddArgs_FUNCTION_CALL(struct Ast* callee, struct Ast* ast) {
    if (!callee || !ast) return;
    
    if (callee->type != AST_FUNCTION_CALL) return;
    
    AstAdd_BLOCK(callee->FUNCTION_CALL.args, ast);

    callee->FUNCTION_CALL.argc++;
}