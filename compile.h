#ifndef COMPILER_H
#define COMPILER_H

#include "ast.h"
#include "code.h"

char* Compile(struct Ast* ast);

#endif