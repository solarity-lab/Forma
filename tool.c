#include "tool.h"

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_alpha(char c) {
    return ((c >= 'a' && c <= 'z') 
    || (c >= 'A' && c <= 'Z'));
}

int is_alnum(char c) {
    return is_digit(c) 
    || is_alpha(c);
}

int is_symbol(char c) {
    return c == '+' 
    || c == '-' 
    || c == '*' 
    || c == '/' 
    || c == '=' 
    || c == '!' 
    || c == '<' 
    || c == '>' 
    || c == '(' 
    || c == ')' 
    || c == ',' 
    || c == ';' 
    || c == '{' 
    || c == '}' 
    || c == '[' 
    || c == ']' 
    || c == '.' 
    || c == ':' 
    || c == '_' 
    || c == '#' 
    || c == '@' 
    || c == '$' 
    || c == '%' 
    || c == '^' 
    || c == '&' 
    || c == '|' 
    || c == '~' 
    || c == '?';
}

int is_skipable(char c) {
    return c == ' ' 
    || c == '\t' 
    || c == '\r'
    || c == '\v'
    || c == '\f'
    || c == '\b'
    || c == '\n';
}

int is_paired_symbol(char c1, char c2) {
    if (c1 == '=' && c2 == '=') return 1;
    if (c1 == '!' && c2 == '=') return 1;
    if (c1 == '<' && c2 == '=') return 1;
    if (c1 == '>' && c2 == '=') return 1;
    if (c1 == '-' && c2 == '>') return 1;
    return 0;
}

char* Stringf(char* format, ...) {
    va_list args;
    va_start(args, format);
    int len = vsnprintf(NULL, 0, format, args) + 1;
    va_end(args);
    char* buff = smalloc(len);
    va_start(args, format);
    vsnprintf(buff, len, format, args);
    va_end(args);
    return buff;
}