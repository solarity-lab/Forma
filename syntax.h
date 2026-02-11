#ifndef SYNTAX_H
#define SYNTAX_H

#include "token.h"
#include <stdlib.h>
#include <string.h>

struct Syntax {
    char* syntax;
    enum TOKEN_TYPE token;
};

extern const struct Syntax syntaxes[];

enum TOKEN_TYPE SyntaxGetToken(char* syntax);

#endif // SYNTAX_H