#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include "types.h"

/* Reads source from fp, skips whitespace/comments, and prints classified tokens. */
int identify_tokens(FILE *fp);

/* Token classification helpers. */
int is_keyword(const char *word);
int is_operator_char(int ch);
int is_special_symbol(int ch);
int is_identifier(const char *word);
int is_constant(const char *word);
int is_string(const char *text);
int is_character(const char *text);
TokenType check_token(const char *token);
void print_token(const char *token, TokenType type);

#endif
