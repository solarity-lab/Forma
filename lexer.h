#ifndef LEXER_H
#define LEXER_H

#define loop for (;;)

#include "token.h"
#include "alloc.h"
#include "forma.h"
#include "tool.h"
#include "syntax.h"

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

struct Lexer {
    char* buff;
    int len;
    int pos;

    int line;
    int column;

    char* file;

    char c;
};

#define next_char(l) (l)->c = (l)->buff[(l)->pos++]
#define peek_char(l) (l)->buff[(l)->pos]
#define peek_char_to(l, n) (l)->buff[(l)->pos + (n)]

struct Lexer* LexerInit(char* buff, int len);

struct Lexer* LexerNextChar(struct Lexer* lexer);

struct Token* LexerNextToken(struct Lexer* lexer);
struct Token* LexerLookAhead(struct Lexer* lexer);

struct Token* LexerTokenizeNumber(struct Lexer* lexer);
struct Token* LexerTokenizeSyntax(struct Lexer* lexer);
struct Token* LexerTokenizeSymbol(struct Lexer* lexer);

void LexerFree(struct Lexer* lexer);

#endif // LEXER_H