#ifndef TOKEN_H
#define TOKEN_H

#include <stdio.h>

#include "alloc.h"
#include "tool.h"

enum TOKEN_TYPE SyntaxGetToken(char* syntax);

#define null_token TokenInit(TOKEN_NULL, NULL, 0)

enum TOKEN_TYPE {
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_LPAREN,
    TOKEN_RPAREN,

    TOKEN_IDENTIFIER,
    TOKEN_SEMICOLON,
    TOKEN_COMMA,
    TOKEN_COLON,

    TOKEN_LET,

    TOKEN_FLOAT,
    TOKEN_INT,
    TOKEN_CHAR,
    TOKEN_BOOL,

    TOKEN_ASSIGN,

    TOKEN_LBRACKET,
    TOKEN_RBRACKET,
    TOKEN_LBRACE,
    TOKEN_RBRACE,

    TOKEN_ARROW,

    TOKEN_EQ,
    TOKEN_NEQ,
    TOKEN_GT,
    TOKEN_GTE,
    TOKEN_LT,
    TOKEN_LTE,

    TOKEN_DEFINE,
    TOKEN_RETURN,

    TOKEN_EOF,
    TOKEN_NULL
};

void TokenPrintType(enum TOKEN_TYPE type);

struct Token {
    enum TOKEN_TYPE type;
    char* lexeme;
    double value;
};

struct Token* TokenInit(enum TOKEN_TYPE type, char* lexeme, double value);

struct Token* TokenGetOneChar(char c);
struct Token* TokenGetTwoChar(char c1, char c2);

struct Token* TokenSetSyntax(char* syntax);
struct Token* TokenSetNumber(double value);

void TokenFree(struct Token* token);
void TokenPrint(struct Token* token);

int TokenToType(enum TOKEN_TYPE type);

#endif // TOKEN_H