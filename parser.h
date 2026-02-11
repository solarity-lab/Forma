#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "lexer.h"
#include "token.h"
#include "error.h"


struct Parser {
    struct Token* token;
    struct Token* next;
    struct Lexer* lexer;
};

#define ParserNextToken(parser) (parser)->token = LexerNextToken((parser)->lexer)
#define ParserSetAstLine(ast, parser) AstSetLine((ast), (parser)->lexer->line, (parser)->lexer->column, (parser)->lexer->file)
#define ParserLine(parser) (parser)->lexer->line
#define ParserColumn(parser) (parser)->lexer->column
#define ParserFile(parser) (parser)->lexer->file

void ErrorExpected(enum TOKEN_TYPE token, struct Parser* parser);

struct Parser* ParserInit(struct Lexer* lexer);

struct Ast* ParserParseProgram(struct Parser* parser);
struct Ast* ParserParseStatement(struct Parser* parser);
struct Ast* ParserParseExpression(struct Parser* parser);

struct Ast* ParserParseSecondaryPrimaryExpression(struct Parser* parser);

struct Ast* ParserParsePrimaryExpression(struct Parser* parser);
struct Ast* ParserParseAdditiveExpression(struct Parser* parser);
struct Ast* ParserParseMultiplicativeExpression(struct Parser* parser);

struct Ast* ParserParseCheckAndParseAssignment(struct Parser* parser);
struct Ast* ParserParseLetStatement(struct Parser* parser);
struct Ast* ParserParseAssignStatement(struct Parser* parser);

struct Ast* ParserParseBlockStatement(struct Parser* parser);
struct Ast* ParserParseFunctionStatement(struct Parser* parser);
struct Ast* ParserParseReturnStatement(struct Parser* parser);

struct Ast* ParserParseFunctionCallExpression(struct Parser* parser, struct Ast* callee);

#endif // PARSER_H
