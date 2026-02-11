#include "token.h"

struct Token* TokenInit(enum TOKEN_TYPE type, char* lexeme, double value) {
    struct Token* token = smalloc(sizeof(struct Token));
    token->type = type;
    token->lexeme = lexeme;
    token->value = value;
    return token;
}

struct Token* TokenGetOneChar(char c) {
    struct Token* token = TokenInit(TOKEN_NULL, Stringf("%c", c), 0);

    switch (c) {
        case '+': token->type = TOKEN_PLUS; break;
        case '-': token->type = TOKEN_MINUS; break;
        case '*': token->type = TOKEN_MULTIPLY; break;
        case '/': token->type = TOKEN_DIVIDE; break;
        case '(': token->type = TOKEN_LPAREN; break;
        case ')': token->type = TOKEN_RPAREN; break;
        case ':': token->type = TOKEN_COLON; break;
        case ';': token->type = TOKEN_SEMICOLON; break;
        case ',': token->type = TOKEN_COMMA; break;
        case '{': token->type = TOKEN_LBRACE; break;
        case '}': token->type = TOKEN_RBRACE; break;
        case '[': token->type = TOKEN_LBRACKET; break;
        case ']': token->type = TOKEN_RBRACKET; break;
        case '=': token->type = TOKEN_ASSIGN; break;
        case '<': token->type = TOKEN_LT; break;
        case '>': token->type = TOKEN_GT; break;
        case '\0': token->type = TOKEN_EOF; break;
    }

    return token;
}

struct Token* TokenGetTwoChar(char c1, char c2) {
    struct Token* token = TokenInit(TOKEN_NULL, Stringf("%c%c", c1, c2), 0);

    switch (c1) {
        case '=': {
            switch (c2) {
                case '=': token->type = TOKEN_EQ; break;
                case '!': token->type = TOKEN_NEQ; break;
                default: token->type = TOKEN_ASSIGN; break;
            }

            break;
        }

        case '<': {
            switch (c2) {
                case '=': token->type = TOKEN_LTE; break;
                default: token->type = TOKEN_LT; break;
            }

            break;
        }

        case '>': {
            switch (c2) {
                case '=': token->type = TOKEN_GTE; break;
                default: token->type = TOKEN_GT; break;
            }

            break;
        }

        case '-': {
            switch (c2) {
                case '>': token->type = TOKEN_ARROW; break;
                default: token->type = TOKEN_MINUS; break;
            }

            break;
        }

        default: break;
    }

    return token;
}

struct Token* TokenSetSyntax(char* syntax) {
    enum TOKEN_TYPE token = SyntaxGetToken(syntax);
    return TokenInit(token, syntax, 0);
}

struct Token* TokenSetNumber(double value) {
    return TokenInit(TOKEN_NUMBER, Stringf("%lf", value), value);
}

void TokenFree(struct Token* token) {
    sfree(token);
    return;
}

void TokenPrint(struct Token* token) {
    printf("token(%d, %s, %lf)\n", token->type, token->lexeme, token->value);
}