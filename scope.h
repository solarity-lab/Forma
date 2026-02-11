#ifndef SCOPE_H
#define SCOPE_H

#include "token.h"
#include "alloc.h"

#define MAX_SYMBOLS 1024

#define INT_T       TOKEN_INT
#define FLOAT_T     TOKEN_FLOAT
#define CHAR_T      TOKEN_CHAR
#define BOOL_T      TOKEN_BOOL

struct Symbol {
    char* name;
    int type;

    int* args;
    int argc;
    int argc_capacity;
};

struct Scope {
    struct Symbol** symbols;
    int capacity;
    int size;

    struct Scope* parent;
    struct Scope* global;

    int type;
};

struct Symbol* SymbolInit(char* name, int type);

void SymbolAddArg(struct Symbol* symbol, int type);

struct Scope* ScopeNew(void);
struct Scope* ScopeNewGlobal(void);

void ScopeStore(struct Scope* scope, struct Symbol* symbol);

struct Symbol* ScopeLookup(struct Scope* scope, char* name);

void ScopeFree(struct Scope* scope);

int SymbolAlreadyExists(struct Scope* scope, char* name);

#endif // SCOPE_H