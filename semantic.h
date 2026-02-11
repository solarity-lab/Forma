#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "scope.h"
#include "error.h"

#define CAST_TO_INT
#define CAST_TO_FLOAT
#define CAST_TO_CHAR

int SemanticCheckAndGetType(struct Ast* ast, struct Scope* scope);
void SemanticCheckAssignType(int target, struct Ast* expr, int line, int column, char* file, struct Scope* scope);

void SemanticCheck(struct Ast* ast, struct Scope* scope);

void SemanticCheckProgram(struct Ast* ast, struct Scope* scope);
void SemanticCheckBlockStatement(struct Ast* ast, struct Scope* scope);
void SemanticCheckBinaryExpression(struct Ast* ast, struct Scope* scope);
void SemanticCheckFunctionCallExpression(struct Ast* ast, struct Scope* scope);
void SemanticCheckIdentifierExpression(struct Ast* ast, struct Scope* scope);
void SemanticCheckLiteralExpression(struct Ast* ast, struct Scope* scope);
void SemanticCheckReturnStatement(struct Ast* ast, struct Scope* scope);
void SemanticCheckFunctionStatement(struct Ast* ast, struct Scope* scope);
void SemanticCheckAssignmentStatement(struct Ast* ast, struct Scope* scope);
void SemanticCheckLetStatement(struct Ast* ast, struct Scope* scope);

#endif // SEMANTIC_H