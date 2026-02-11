#include "forma.h"

int main(int argc, char* argv[]) {
    if (argc < 2) return 0;

    char* file = argv[1];

    struct ZIO* zio = ZIOFindFile(file);

    struct Lexer* lexer = LexerInit(zio->buffer, zio->size);
    struct Parser* parser = ParserInit(lexer);

    struct Ast* ast = ParserParseProgram(parser);
    struct Scope* scope = ScopeNewGlobal();
    SemanticCheckProgram(ast, scope);

    char* code = Compile(ast);

    struct ZIO* bytecode = ZIOCreateFile("a.out");
    ZIOWriteData(bytecode, code, strlen(code));

    return 0;
}