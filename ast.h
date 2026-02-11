#ifndef AST_H
#define AST_H

#include "token.h"
#include "alloc.h"
#include "tool.h"

#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#define MAX_ARGS 1024
#define MAX_BODY 1024

enum AST_TYPE {
    AST_PROGRAM,

    AST_FUNCTION,
    AST_LET,
    AST_ASSIGN,

    AST_RETURN,
    AST_BLOCK,

    AST_BINARY_EXPRESSION,
    AST_LITERAL,
    AST_CHAR,
    AST_FUNCTION_CALL,
    AST_IDENTIFIER,

    AST_INVALID
};

struct Ast {
    enum AST_TYPE type;

    int line, column;
    char* file;

    int cast_to_int;
    int cast_to_char;
    int cast_to_float;

    union {
        struct {
            struct Ast* body;
        } PROGRAM;

        struct {
            struct Ast* body;
            struct Ast** args;
            int argc;
            int argc_capacity;

            char* name;

            enum TOKEN_TYPE type;
        } FUNCTION;

        struct {
            struct Ast** body;
            int count;
            int capacity;
        } BLOCK;

        struct {
            struct Ast* left;
            struct Ast* right;
            enum TOKEN_TYPE op;
        } BINARY_EXPR;

        struct {
            char* value;
        } IDENTIFIER;

        struct {
            int64_t value;
        } LITERAL;

        struct {
            char c;
        } CHAR;

        struct {
            char* name;
            enum TOKEN_TYPE type;
        } PARAM;

        struct {
            struct Ast* callee;
            struct Ast* args;
            int argc;

            char* name;
        } FUNCTION_CALL;

        struct {
            char* name;
            struct Ast* expression;
        } ASSIGN;

        struct {
            struct Ast* expression;
        } RETURN;

        struct {
            struct Ast* expression;
            char* name;
            enum TOKEN_TYPE type;
        } LET;
    };
};

struct Ast* AstInit(enum AST_TYPE type);
struct Ast* AstMakeParam(char* name, enum TOKEN_TYPE type);
struct Ast* AstMakeBinaryExpression(struct Ast* left, struct Ast* right, enum TOKEN_TYPE op);
struct Ast* AstMakeLiteral(double value);
struct Ast* AstMakeIdentifier(char* name);
struct Ast* AstMakeParam(char* name, enum TOKEN_TYPE type);
struct Ast* AstMakeChar(char c);

void AstSetLine(struct Ast* ast, int line, int column, char* file);
void AstAdd_BLOCK(struct Ast* block, struct Ast* ast);
void AstAddArgs_FUNCTION(struct Ast* function, char* arg, enum TOKEN_TYPE type);
void AstPrint(struct Ast* ast);
void AstAddArgs_FUNCTION_CALL(struct Ast* callee, struct Ast* ast);

int IsAstExpression(struct Ast* ast);

#endif // AST_H