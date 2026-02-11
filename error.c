#include "error.h"

struct Error* ErrorInit(char* file, int line, int column, char* message) {
    struct Error* error = smalloc(sizeof(struct Error));
    error->file = file;
    error->line = line;
    error->column = column;
    error->message = message;
    return error;
}

void ErrorPrint(struct Error* error) {
    char* file = error->file ? error->file : "unknown file";
    char* message = error->message ? error->message : "unknown error";

    printf("%s:%d:%d: %s\n", file, error->line, error->column, message);
    BREAK_POINT;
}

void ErrorFree(struct Error* error) {
    sfree(error);
}

void ErrorMessage(char* message) {
    printf("%s\n", message);
    BREAK_POINT;
}

void ErrorSyntaxError(char* message, int line, int column, char* file) {
    struct Error* error = ErrorInit(file, line, column, message);
    ErrorPrint(error);
    ErrorFree(error);
}