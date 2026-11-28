#ifndef TYPES_H
#define TYPES_H

typedef enum
{
    KEYWORD,
    IDENTIFIER,
    OPERATOR,
    CONSTANT,
    SPECIAL_SYMBOL,
    STRING_LITERAL,
    CHARACTER_LITERAL,
    UNKNOWN
} TokenType;

#endif
