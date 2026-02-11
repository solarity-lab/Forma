#include "compile.h"

char* TypeToIR(int type) {
    switch (type) {
        case TOKEN_INT:
            return "i32";
        case TOKEN_FLOAT:
            return "f64";
        default:
            return "void";
    }

    return "void";
}

struct Instruction* CompileProgram(struct Ast* ast);

static void CompileStatement(struct Ast* ast, struct IR* ir);
static void CompileBlockStatement(struct Ast* ast, struct IR* ir);

static int CompileExpression(struct Ast* ast, struct IR* ir);
static int CompileLiteral(struct Ast* ast, struct IR* ir);
static int CompileIdentifier(struct Ast* ast, struct IR* ir);
static int CompileFunctionCall(struct Ast* ast, struct IR* ir);
static int CompileBinaryExpression(struct Ast* ast, struct IR* ir);

static void CompileAssignmentStatement(struct Ast* ast, struct IR* ir);
static void CompileLetStatement(struct Ast* ast, struct IR* ir);
static void CompileReturnStatement(struct Ast* ast, struct IR* ir);

struct IR* CompileFunction(struct Ast* ast) {
    struct IR* ir = IRNew();

    char* type = TypeToIR(ast->FUNCTION.type);

    ir->ret_t = type;
    ir->name = strdup(ast->FUNCTION.name);
    ir->argc = ast->FUNCTION.argc;
    ir->file = strdup(ast->file);

    struct Ast** args = ast->FUNCTION.args;

    for (int i = 0; i < ast->FUNCTION.argc; i++) {
        struct Ast* arg = args[i];
        char* name = arg->LET.name;
        char* type = TypeToIR(arg->LET.type);

        InstructionEmit(ir->param, "   i32 %s\n", name);
    }

    struct Ast* block = ast->FUNCTION.body;
    for (int i = 0; i < block->BLOCK.count; i++) {
        CompileStatement(block->BLOCK.body[i], ir);
    }

    return ir;
}

static int temp_id;

static int NewTemp(void) {
    return temp_id++;
}

static void CompileBlockStatement(struct Ast* ast, struct IR* ir) {
    for (int i = 0; i < ast->BLOCK.count; i++) {
        CompileStatement(ast->BLOCK.body[i], ir);
    }
}

static void CompileStatement(struct Ast* ast, struct IR* ir) {
    switch (ast->type) {
        case AST_LET:
            CompileLetStatement(ast, ir);
            break;
        case AST_ASSIGN:
            CompileAssignmentStatement(ast, ir);
            break;
        case AST_RETURN:
            CompileReturnStatement(ast, ir);
            break;
        case AST_BLOCK:
            CompileBlockStatement(ast, ir);
            break;
        default:
            break;
    }
}

char* Compile(struct Ast* ast) {
    struct Instruction* program = CompileProgram(ast);
    return program->code;
}

struct Instruction* CompileProgram(struct Ast* ast) {
    struct Instruction* program = InstructionNew(); 

    struct Ast* block = ast->PROGRAM.body;

    for (int i = 0; i < block->BLOCK.count; i++) {
        struct Ast* statement = block->BLOCK.body[i];

        if (statement->type == AST_FUNCTION) {
            struct IR* ir = CompileFunction(statement);
            char* code = IRToString(ir);

            InstructionEmit(program, "%s\n", code);
        }
    }

    return program;
}

static int CompileExpression(struct Ast* ast, struct IR* ir) {
    switch (ast->type) {
        case AST_LITERAL:
            return CompileLiteral(ast, ir);
        case AST_IDENTIFIER:
            return CompileIdentifier(ast, ir);
        case AST_BINARY_EXPRESSION:
            return CompileBinaryExpression(ast, ir);
        case AST_FUNCTION_CALL:
            return CompileFunctionCall(ast, ir);
        default:
            return -1;
    }
}

static int CompileLiteral(struct Ast* ast, struct IR* ir) {
    int t = NewTemp();

    InstructionEmit(ir->local, "   i32 t%d\n", t);
    InstructionEmit(ir->entry, "   t%d = %d\n", t, ast->LITERAL.value);

    return t;
}

static int CompileIdentifier(struct Ast* ast, struct IR* ir) {
    int t = NewTemp();

    InstructionEmit(ir->local, "   i32 t%d\n", t);
    InstructionEmit(ir->entry, "   t%d = %s\n", t, ast->IDENTIFIER.value);

    return t;
}

static int CompileFunctionCall(struct Ast* ast, struct IR* ir) {
    int args_t[100];
    int argc = ast->FUNCTION_CALL.argc;
    struct Ast* args = ast->FUNCTION_CALL.args;

    for (int i = 0; i < argc; i++) {
        args_t[i] = CompileExpression(args->BLOCK.body[i], ir);
    }

    int ret = NewTemp();

    InstructionEmit(ir->local, "   i32 t%d\n", ret);
    InstructionEmit(ir->entry, "   t%d = call %s(", ret, ast->FUNCTION_CALL.name);

    for (int i = 0; i < argc; i++) {
        if (i > 0) InstructionEmit(ir->entry, ", ");
        InstructionEmit(ir->entry, "t%d", args_t[i]);
    }

    InstructionEmit(ir->entry, ")\n");

    return ret;
}

static void CompileReturnStatement(struct Ast* ast, struct IR* ir) {
    int t = CompileExpression(ast->RETURN.expression, ir);
    InstructionEmit(ir->entry, "   ret t%d\n", t);
}

static int CompileBinaryExpression(struct Ast* ast, struct IR* ir) {
    int l = CompileExpression(ast->BINARY_EXPR.left, ir);
    int r = CompileExpression(ast->BINARY_EXPR.right, ir);

    int t = NewTemp();
    InstructionEmit(ir->local, "   i32 t%d\n", t);

    switch (ast->BINARY_EXPR.op) {
        case TOKEN_PLUS:
            InstructionEmit(ir->entry, "   t%d = add t%d, t%d\n", t, l, r);
            break;

        case TOKEN_MINUS:
            InstructionEmit(ir->entry, "   t%d = sub t%d, t%d\n", t, l, r);
            break;

        case TOKEN_MULTIPLY:
            InstructionEmit(ir->entry, "   t%d = mul t%d, t%d\n", t, l, r);
            break;

        case TOKEN_DIVIDE:
            InstructionEmit(ir->entry, "   t%d = div t%d, t%d\n", t, l, r);
            break;

        default:
            break;
    }

    return t;
}

static void CompileAssignmentStatement(struct Ast* ast, struct IR* ir) {
    int value = CompileExpression(ast->ASSIGN.expression, ir);

    InstructionEmit(ir->entry, "   %s = t%d\n", ast->ASSIGN.name, value);
}

static void CompileLetStatement(struct Ast* ast, struct IR* ir) {
    int value = CompileExpression(ast->LET.expression, ir);

    InstructionEmit(ir->local, "   i32 %s\n", ast->LET.name);
    InstructionEmit(ir->entry, "   %s = t%d\n", ast->LET.name, value);
}