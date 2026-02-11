#include "scope.h"

struct Symbol* SymbolInit(char* name, int type) {
    struct Symbol* symbol = smalloc(sizeof(struct Symbol));
    symbol->name = name;
    symbol->type = type;
    symbol->argc = 0;
    symbol->argc_capacity = 0;
    symbol->args = NULL;
    return symbol;
}

void SymbolAddArg(struct Symbol* symbol, int type) {
    if (!symbol->args) {
        symbol->argc_capacity = MAX_SYMBOLS;
        symbol->args = scalloc(MAX_SYMBOLS, sizeof(int));
    }

    if (symbol->argc == symbol->argc_capacity) {
        symbol->argc_capacity *= 2;
        symbol->args = srealloc(symbol->args, symbol->argc_capacity * sizeof(int));
    }

    symbol->args[symbol->argc++] = type;
}

struct Scope* ScopeNew(void) {
    struct Scope* scope = smalloc(sizeof(struct Scope));
    scope->symbols = scalloc(MAX_SYMBOLS, sizeof(struct Symbol*));
    scope->capacity = MAX_SYMBOLS;
    scope->size = 0;
    scope->parent = NULL;
    scope->global = NULL;
    scope->type = 0;
    return scope;
}

struct Scope* ScopeNewGlobal(void) {
    struct Scope* scope = ScopeNew();
    scope->global = scope;
    return scope;
}


void ScopeStore(struct Scope* scope, struct Symbol* symbol) {
    if (scope->size == scope->capacity) {
        scope->capacity *= 2;
        scope->symbols = srealloc(scope->symbols, scope->capacity * sizeof(struct Symbol*));
    }

    scope->symbols[scope->size++] = symbol;
}


struct Symbol* ScopeLookup(struct Scope* scope, char* name) {
    while (scope) {
        for (int i = 0; i < scope->size; i++) {
            if (strcmp(scope->symbols[i]->name, name) == 0) {
                return scope->symbols[i];
            }
        }
        scope = scope->parent;
    }

    return NULL;
}

void ScopeFree(struct Scope* scope) {
    sfree(scope);
}

int SymbolAlreadyExists(struct Scope* scope, char* name) {
    return ScopeLookup(scope, name) != NULL;
}