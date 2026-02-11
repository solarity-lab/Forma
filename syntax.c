#include "syntax.h"

const struct Syntax syntaxes[] = {
    {"int", TOKEN_INT},
    // {"float", TOKEN_FLOAT},
    // {"bool", TOKEN_BOOL},
    // {"char", TOKEN_CHAR},
    {"return", TOKEN_RETURN},
    {"define", TOKEN_DEFINE},
    {NULL, TOKEN_NULL}
};

enum TOKEN_TYPE SyntaxGetToken(char* syntax) {
    for (int i = 0; syntaxes[i].syntax != NULL; i++) {
        if (strcmp(syntaxes[i].syntax, syntax) == 0) {
            return syntaxes[i].token;
        }
    }

    return TOKEN_IDENTIFIER;
}