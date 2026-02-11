#include "lexer.h"

struct Lexer* LexerInit(char* buff, int len) {
    struct Lexer* lexer = smalloc(sizeof(struct Lexer));
    lexer->buff = buff;
    lexer->len = len;
    lexer->pos = 0;

    lexer->line = 1;
    lexer->column = 1;

    lexer->file = "stdin";

    lexer->c = (len > 0) ? buff[0] : '\0';  
    return lexer;
}

struct Lexer* LexerNextChar(struct Lexer* lexer) {
    if (lexer->pos >= lexer->len) {
        printf("Unexpected end of file at line %d, column %d, position %d, size: %d\n", lexer->line, lexer->column, lexer->pos, lexer->len);
        BREAK_POINT;
    }

    lexer->pos++;

    lexer->c = lexer->buff[lexer->pos];

    if (lexer->c == '\n') {
        lexer->line++;
        lexer->column = 0;
    }
    
    lexer->column++;

    return lexer;
}

struct Token* LexerNextToken(struct Lexer* lexer) {
    loop {
        if (is_alpha(lexer->c)) 
            return LexerTokenizeSyntax(lexer);
            
        else if (is_digit(lexer->c)) 
            return LexerTokenizeNumber(lexer);
            
        else if (is_symbol(lexer->c)) 
            return LexerTokenizeSymbol(lexer);
            
        else if (is_skipable(lexer->c)) {
            LexerNextChar(lexer);
            continue;
        }

        if (lexer->c == '\0') 
            break;

        printf("Unexpected character '%c' (ASCII: %d) at line %d, column %d\n", lexer->c, (int)lexer->c, lexer->line, lexer->column);
        BREAK_POINT;
    }

    return TokenInit(TOKEN_EOF, NULL, 0);
}

struct Token* LexerLookAhead(struct Lexer* lexer) {
    struct Lexer copy = *lexer;
    return LexerNextToken(&copy);
}

struct Token* LexerTokenizeNumber(struct Lexer* lexer) {
    const char* start = &lexer->buff[lexer->pos];
    char* end;

    double value = strtod(start, &end);

    if (is_alpha(*end) || *end == '_') {
        printf("Invalid number literal at line %d, column %d\n", lexer->line, lexer->column);
        BREAK_POINT;
    }

    if (end == start) {
        printf("Invalid number at line %d, column %d\n", lexer->line, lexer->column);
        BREAK_POINT;
    }

    int chars_consumed = end - start;

    for (int i = 0; i < chars_consumed; i++) {
        LexerNextChar(lexer);
    }

    return TokenSetNumber(value);
}

struct Token* LexerTokenizeSyntax(struct Lexer* lexer) {
    const char* start = &lexer->buff[lexer->pos];
    int length = 0;
    
    while (is_alpha(lexer->c) || is_digit(lexer->c) || lexer->c == '_') {
        length++;
        LexerNextChar(lexer);
    }
    
    char* identifier = smalloc(length + 1);
    strncpy(identifier, start, length);
    identifier[length] = '\0';
    
    return TokenSetSyntax(identifier);
}

struct Token* LexerTokenizeSymbol(struct Lexer* lexer) {
    char c1 = lexer->c;
    
    if (is_symbol(c1)) {
        char c2 = (lexer->pos + 1 < lexer->len) ? lexer->buff[lexer->pos + 1] : '\0';

        if (is_paired_symbol(c1, c2)) {
            
            LexerNextChar(lexer);
            LexerNextChar(lexer);

            return TokenGetTwoChar(c1, c2);
        }

        LexerNextChar(lexer);
        return TokenGetOneChar(c1);
    }

    LexerNextChar(lexer);
    return null_token;
}

void LexerFree(struct Lexer* lexer) {
    sfree(lexer);
}