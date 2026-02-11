#ifndef ERROR_H
#define ERROR_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

#define BREAK_POINT for(;;)

struct Error {
    char* file;
    int line;
    int column;
    char* message;
};

struct Error* ErrorInit(char* file, int line, int column, char* message);

void ErrorPrint(struct Error* error);
void ErrorFree(struct Error* error);

void ErrorMessage(char* message);

void ErrorSyntaxError(char* message, int line, int column, char* file);

#endif // ERROR_H