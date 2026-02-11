// ast parse

#include "parser.h"

void ErrorExpected(enum TOKEN_TYPE token, struct Parser* parser) {
    if (parser->token->type != token) {
        struct Error *error = ErrorInit(ParserFile(parser), ParserLine(parser), ParserColumn(parser), Stringf("Expected '%s'.", parser->token->lexeme));
        ErrorPrint(error);
        ErrorFree(error);
    }

    return;
}

struct Parser* ParserInit(struct Lexer* lexer) {
    struct Parser* parser = smalloc(sizeof(struct Parser));
    parser->lexer = lexer;
    parser->token = NULL;
    parser->next = NULL;
    return parser;
}

struct Ast* ParserParseProgram(struct Parser* parser) {
    struct Ast* program = AstInit(AST_PROGRAM);

    ParserNextToken(parser);

    while (parser->token->type != TOKEN_EOF) {
        struct Ast* statement = ParserParseStatement(parser);

        if (!statement) {
            ErrorSyntaxError("Expected statement.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));
            return NULL;
        }

        AstAdd_BLOCK(program->PROGRAM.body, statement);

        if (statement->type == AST_FUNCTION) {
            if (parser->token->type == TOKEN_SEMICOLON) {
                ParserNextToken(parser);
            }
        } else {
            ErrorExpected(TOKEN_SEMICOLON, parser);
            ParserNextToken(parser);
        }
    }

    return program;
}

struct Ast* ParserParseStatement(struct Parser* parser) {
    if (parser->token->type == TOKEN_INT || parser->token->type == TOKEN_FLOAT || parser->token->type == TOKEN_BOOL || parser->token->type == TOKEN_CHAR)
        return ParserParseLetStatement(parser);

    if (parser->token->type == TOKEN_IDENTIFIER)    
        return ParserParseCheckAndParseAssignment(parser);
        
    if (parser->token->type == TOKEN_LBRACE)        
        return ParserParseBlockStatement(parser);
        
    if (parser->token->type == TOKEN_DEFINE)        
        return ParserParseFunctionStatement(parser);

    if (parser->token->type == TOKEN_RETURN)        
        return ParserParseReturnStatement(parser);

    return ParserParseExpression(parser);
}

struct Ast* ParserParseExpression(struct Parser* parser) {
    struct Ast* node = ParserParseAdditiveExpression(parser);
    if (!node)
        ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    ParserSetAstLine(node, parser);

    return node;
}

struct Ast* ParserParsePostfixExpression(struct Parser* parser) {
    if (parser->token->type == TOKEN_LPAREN) {
        return ParserParseFunctionCallExpression(parser, NULL);
    }

    return ParserParseSecondaryPrimaryExpression(parser);
}

struct Ast* ParserParsePrimaryExpression(struct Parser* parser) {
    struct Ast* node = NULL;

    if (parser->token->type == TOKEN_LPAREN) {
        ParserNextToken(parser);
        node = ParserParseStatement(parser);

        if (!node)
            ErrorSyntaxError("Expected expression in parenthesis.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        if (!IsAstExpression(node))
            ErrorSyntaxError("Expected expression in parenthesis.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        ErrorExpected(TOKEN_RPAREN, parser);
        ParserNextToken(parser);
     
        return node;
    }

    if (parser->token->type == TOKEN_NUMBER) {
        node = AstMakeLiteral(parser->token->value);
        ParserNextToken(parser);
     
        return node;
    }

    else if (parser->token->type == TOKEN_IDENTIFIER) {
        node = AstMakeIdentifier(parser->token->lexeme);
        ParserNextToken(parser);

        return node;
    }

    ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));
    return node;
}

struct Ast* ParserParseSecondaryPrimaryExpression(struct Parser* parser) {
    struct Ast* node = ParserParsePrimaryExpression(parser);

    if (!node)
        ErrorSyntaxError("Expected primary expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    if (parser->token->type == TOKEN_LPAREN) {
        if (node->type == AST_LITERAL)
            ErrorSyntaxError("Expected function call expression, calle must not be literal.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        if (node->type == AST_BINARY_EXPRESSION)
            ErrorSyntaxError("Expected function call expression, calle must not be binary expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        if (!node) 
            ErrorSyntaxError("Expected function call expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        return ParserParseFunctionCallExpression(parser, node);
    }

    return node;
}

struct Ast* ParserParseAdditiveExpression(struct Parser* parser) {
    struct Ast* left = ParserParseMultiplicativeExpression(parser);

    if (!left)ErrorSyntaxError("Expected multiplicative expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    ParserSetAstLine(left, parser);

    while (parser->token->type == TOKEN_PLUS || parser->token->type == TOKEN_MINUS) {
        enum TOKEN_TYPE op = parser->token->type;

        ParserNextToken(parser);

        struct Ast* right = ParserParseMultiplicativeExpression(parser);

        if (!left || !right) ErrorSyntaxError("Expected multiplicative expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        ParserSetAstLine(right, parser);

        left = AstMakeBinaryExpression(left, right, op);
    }

    return left;
}

struct Ast* ParserParseMultiplicativeExpression(struct Parser* parser) {
    struct Ast* left = ParserParseSecondaryPrimaryExpression(parser);

    if (!left) ErrorSyntaxError(Stringf("Expected primary expression before '%s'", parser->token->lexeme), ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    ParserSetAstLine(left, parser);

    while (parser->token->type == TOKEN_MULTIPLY || parser->token->type == TOKEN_DIVIDE) {
        enum TOKEN_TYPE op = parser->token->type;

        ParserNextToken(parser);

        struct Ast* right = ParserParseSecondaryPrimaryExpression(parser);

        if (!left || !right) ErrorSyntaxError(Stringf("Expected primary expression before '%s'", parser->token->lexeme), ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        ParserSetAstLine(right, parser);

        left = AstMakeBinaryExpression(left, right, op);
    }

    return left;
}

struct Ast* ParserParseLetStatement(struct Parser* parser) {
    struct Ast* node = AstInit(AST_LET);

    node->LET.type = parser->token->type;

    ParserSetAstLine(node, parser);

    ParserNextToken(parser);

    ErrorExpected(TOKEN_IDENTIFIER, parser);

    node->LET.name = parser->token->lexeme;

    ParserNextToken(parser);

    ErrorExpected(TOKEN_ASSIGN, parser);

    ParserNextToken(parser);

    node->LET.expression = ParserParseStatement(parser);

    if (!IsAstExpression(node->LET.expression))
        ErrorSyntaxError("Expected expression in assignment.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    if (!node->LET.expression)
        ErrorSyntaxError("Expected expression in assignment.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    return node;
}

struct Ast* ParserParseFunctionStatement(struct Parser* parser) {
    struct Ast* node = AstInit(AST_FUNCTION);

    ParserSetAstLine(node, parser);

    ErrorExpected(TOKEN_DEFINE, parser);

    ParserNextToken(parser);

    ErrorExpected(TOKEN_IDENTIFIER, parser);

    node->FUNCTION.name = parser->token->lexeme;

    ParserNextToken(parser);

    ErrorExpected(TOKEN_LPAREN, parser);

    char* param;
    enum TOKEN_TYPE type;

    ParserNextToken(parser);

    while (parser->token->type != TOKEN_RPAREN) {
        if (parser->token->type != TOKEN_INT && parser->token->type != TOKEN_BOOL && parser->token->type != TOKEN_CHAR && parser->token->type != TOKEN_FLOAT)
            ErrorSyntaxError("Expected type.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        type = parser->token->type;

        ParserNextToken(parser);

        ErrorExpected(TOKEN_IDENTIFIER, parser);

        param = parser->token->lexeme;

        ParserNextToken(parser);
        
        if (parser->token->type != TOKEN_RPAREN && parser->token->type != TOKEN_COMMA) 
            ErrorSyntaxError("Expected ',' or ')'.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        AstAddArgs_FUNCTION(node, param, type);

        if (parser->token->type == TOKEN_COMMA)
            ParserNextToken(parser);
    }

    ParserNextToken(parser);

    ErrorExpected(TOKEN_ARROW, parser);

    ParserNextToken(parser);
    
    if (parser->token->type != TOKEN_INT && parser->token->type != TOKEN_BOOL && parser->token->type != TOKEN_CHAR && parser->token->type != TOKEN_FLOAT)
        ErrorSyntaxError("Expected type.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    node->FUNCTION.type = parser->token->type;

    ParserNextToken(parser);

    node->FUNCTION.body = ParserParseBlockStatement(parser);

    return node;
}

struct Ast* ParserParseAssignStatement(struct Parser* parser) {
    struct Ast* node = AstInit(AST_ASSIGN);

    ParserSetAstLine(node, parser);

    ErrorExpected(TOKEN_IDENTIFIER, parser);

    node->ASSIGN.name = parser->token->lexeme;

    ParserNextToken(parser);

    ErrorExpected(TOKEN_ASSIGN, parser);

    ParserNextToken(parser);

    node->ASSIGN.expression = ParserParseStatement(parser);

    if (!IsAstExpression(node->ASSIGN.expression))
        ErrorSyntaxError("Expected expression in assignment.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    if (!node->ASSIGN.expression)
        ErrorSyntaxError("Expected expression in assignment.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    return node;
}

struct Ast* ParserParseBlockStatement(struct Parser* parser) {
    struct Ast* node = AstInit(AST_BLOCK);

    ParserSetAstLine(node, parser);

    ErrorExpected(TOKEN_LBRACE, parser);

    ParserNextToken(parser);

    while (parser->token->type != TOKEN_RBRACE) {
        struct Ast* statement = ParserParseStatement(parser);

        if (!statement)
            ErrorSyntaxError("Expected statement.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        AstAdd_BLOCK(node, statement);

        ErrorExpected(TOKEN_SEMICOLON, parser);

        ParserNextToken(parser);
    }

    ParserNextToken(parser);

    return node;
}

struct Ast* ParserParseCheckAndParseAssignment(struct Parser* parser) {
    parser->next = LexerLookAhead(parser->lexer);
    
    if (parser->next->type == TOKEN_ASSIGN) 
        return ParserParseAssignStatement(parser);

    return ParserParseExpression(parser);
}

struct Ast* ParserParseReturnStatement(struct Parser* parser) {
    struct Ast* node = AstInit(AST_RETURN);

    ParserSetAstLine(node, parser);

    ErrorExpected(TOKEN_RETURN, parser);

    ParserNextToken(parser);

    node->RETURN.expression = ParserParseStatement(parser);

    if (!node->RETURN.expression)
        ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    if (!IsAstExpression(node->RETURN.expression))
        ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

    return node;
}

struct Ast* ParserParseFunctionCallExpression(struct Parser* parser, struct Ast* callee) {
    struct Ast* node = AstInit(AST_FUNCTION_CALL);

    ParserSetAstLine(node, parser);

    node->FUNCTION_CALL.callee = callee;

    if (callee->type == AST_IDENTIFIER) {
        node->FUNCTION_CALL.name = callee->IDENTIFIER.value;
    }

    ErrorExpected(TOKEN_LPAREN, parser);

    ParserNextToken(parser);

    while (parser->token->type != TOKEN_RPAREN) {
        struct Ast* arg = ParserParseStatement(parser);
        if (!IsAstExpression(arg)) ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        if (!arg) ErrorSyntaxError("Expected expression.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        AstAddArgs_FUNCTION_CALL(node, arg);

        if (parser->token->type != TOKEN_RPAREN && parser->token->type != TOKEN_COMMA)
            ErrorSyntaxError("Expected ',' or ')'.", ParserLine(parser), ParserColumn(parser), ParserFile(parser));

        if (parser->token->type == TOKEN_COMMA)
            ParserNextToken(parser);
    }

    ParserNextToken(parser);
    return node;
}