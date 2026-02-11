#ifndef TOOL_H
#define TOOL_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "alloc.h"

int is_digit(char c);
int is_alpha(char c);
int is_alnum(char c);
int is_symbol(char c);
int is_skipable(char c);
int is_paired_symbol(char c1, char c2);

char* Stringf(char* format, ...);

#endif // TOOL_H