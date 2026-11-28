#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"

#define TOKEN_CAPACITY 256

static const char *const keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned",
    "void", "volatile", "while", "_Bool", "_Alignas", "_Alignof",
    "_Atomic", "_Generic", "_Noreturn", "_Static_assert", "_Thread_local"
};

static const char *const operators[] = {
    ">>=", "<<=", "++", "--", "->", "&&", "||", "<=", ">=", "==", "!=",
    "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<", ">>",
    "+", "-", "*", "/", "%", "=", "<", ">", "!", "&", "|", "^", "~"
};

static int append_char(char *buffer, size_t capacity, size_t *length, int ch)
{
    if (*length + 1 >= capacity)
    {
        return 0;
    }

    buffer[(*length)++] = (char)ch;
    buffer[*length] = '\0';
    return 1;
}

static int is_operator_string(const char *text)
{
    size_t count = sizeof(operators) / sizeof(operators[0]);

    for (size_t i = 0; i < count; i++)
    {
        if (strcmp(text, operators[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static int is_operator_prefix(const char *text)
{
    size_t length = strlen(text);

    for (size_t i = 0; i < sizeof(operators) / sizeof(operators[0]); i++)
    {
        if (strncmp(operators[i], text, length) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static void scan_quoted_literal(FILE *fp, int quote, TokenType type)
{
    char token[TOKEN_CAPACITY];
    size_t length = 0;
    int ch;
    int closed = 0;
    int valid = append_char(token, sizeof(token), &length, quote);

    while ((ch = fgetc(fp)) != EOF)
    {
        if (!append_char(token, sizeof(token), &length, ch))
        {
            valid = 0;
        }

        if (ch == '\\')
        {
            int escaped = fgetc(fp);
            if (escaped == EOF)
            {
                break;
            }
            if (!append_char(token, sizeof(token), &length, escaped))
            {
                valid = 0;
            }
            continue;
        }

        if (ch == quote)
        {
            closed = 1;
            break;
        }

        if (ch == '\n')
        {
            break;
        }
    }

    if (valid && closed)
    {
        print_token(token, type);
    }
    else
    {
        print_token(valid ? token : "<literal-too-long>", UNKNOWN);
    }
}

static void skip_block_comment(FILE *fp)
{
    int previous = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (previous == '*' && ch == '/')
        {
            return;
        }
        previous = ch;
    }
}

static void scan_word_or_number(FILE *fp, int first)
{
    char token[TOKEN_CAPACITY];
    size_t length = 0;
    int ch;
    int too_long = 0;

    token[0] = '\0';
    if (!append_char(token, sizeof(token), &length, first))
    {
        too_long = 1;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalnum((unsigned char)ch) || ch == '_' || ch == '.')
        {
            if (!append_char(token, sizeof(token), &length, ch))
            {
                too_long = 1;
            }
        }
        else if ((ch == '+' || ch == '-') && length > 0 &&
                 (token[length - 1] == 'e' || token[length - 1] == 'E'))
        {
            if (!append_char(token, sizeof(token), &length, ch))
            {
                too_long = 1;
            }
        }
        else
        {
            ungetc(ch, fp);
            break;
        }
    }

    if (too_long)
    {
        print_token("<token-too-long>", UNKNOWN);
    }
    else
    {
        print_token(token, check_token(token));
    }
}

static void scan_operator(FILE *fp, int first)
{
    char candidate[4] = {(char)first, '\0', '\0', '\0'};
    char best[4] = {(char)first, '\0', '\0', '\0'};
    size_t length = 1;
    size_t best_length = is_operator_string(candidate) ? 1 : 0;
    int ch;

    while (length < 3)
    {
        ch = fgetc(fp);
        if (ch == EOF)
        {
            break;
        }

        candidate[length] = (char)ch;
        candidate[length + 1] = '\0';

        if (!is_operator_prefix(candidate))
        {
            ungetc(ch, fp);
            break;
        }

        length++;
        if (is_operator_string(candidate))
        {
            strcpy(best, candidate);
            best_length = length;
        }
    }

    while (length > best_length)
    {
        ungetc((unsigned char)candidate[length - 1], fp);
        length--;
    }

    if (best_length == 0)
    {
        print_token(candidate, UNKNOWN);
    }
    else
    {
        print_token(best, OPERATOR);
    }
}

int identify_tokens(FILE *fp)
{
    int ch;

    if (fp == NULL)
    {
        fprintf(stderr, "Error: invalid input stream.\n");
        return 0;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isspace((unsigned char)ch))
        {
            continue;
        }

        if (isalpha((unsigned char)ch) || ch == '_' || isdigit((unsigned char)ch))
        {
            scan_word_or_number(fp, ch);
            continue;
        }

        if (ch == '.')
        {
            int next = fgetc(fp);
            if (next != EOF && isdigit((unsigned char)next))
            {
                ungetc(next, fp);
                scan_word_or_number(fp, ch);
            }
            else
            {
                if (next != EOF)
                {
                    ungetc(next, fp);
                }
                print_token(".", SPECIAL_SYMBOL);
            }
            continue;
        }

        if (ch == '"')
        {
            scan_quoted_literal(fp, '"', STRING_LITERAL);
            continue;
        }

        if (ch == '\'')
        {
            scan_quoted_literal(fp, '\'', CHARACTER_LITERAL);
            continue;
        }

        if (ch == '/')
        {
            int next = fgetc(fp);
            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n')
                {
                    /* Skip line comment. */
                }
                continue;
            }
            if (next == '*')
            {
                skip_block_comment(fp);
                continue;
            }
            if (next != EOF)
            {
                ungetc(next, fp);
            }
            scan_operator(fp, '/');
            continue;
        }

        if (is_operator_char(ch))
        {
            scan_operator(fp, ch);
        }
        else if (is_special_symbol(ch))
        {
            char symbol[2] = {(char)ch, '\0'};
            print_token(symbol, SPECIAL_SYMBOL);
        }
        else
        {
            char unknown[2] = {(char)ch, '\0'};
            print_token(unknown, UNKNOWN);
        }
    }

    if (ferror(fp))
    {
        perror("Error while reading source file");
        return 0;
    }

    return 1;
}

int is_keyword(const char *word)
{
    size_t count = sizeof(keywords) / sizeof(keywords[0]);

    for (size_t i = 0; i < count; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int is_operator_char(int ch)
{
    return ch != EOF && strchr("+-*/%=<>!&|^~", ch) != NULL;
}

int is_special_symbol(int ch)
{
    return ch != EOF && strchr(";,(){}[]:.?#", ch) != NULL;
}

int is_identifier(const char *word)
{
    size_t i;

    if (word == NULL || word[0] == '\0' ||
        (!isalpha((unsigned char)word[0]) && word[0] != '_'))
    {
        return 0;
    }

    for (i = 1; word[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)word[i]) && word[i] != '_')
        {
            return 0;
        }
    }
    return 1;
}

int is_constant(const char *word)
{
    size_t i = 0;
    int digits_before = 0;
    int digits_after = 0;

    if (word == NULL || word[0] == '\0')
    {
        return 0;
    }

    while (isdigit((unsigned char)word[i]))
    {
        digits_before++;
        i++;
    }

    if (word[i] == '.')
    {
        i++;
        while (isdigit((unsigned char)word[i]))
        {
            digits_after++;
            i++;
        }
    }

    if (digits_before + digits_after == 0)
    {
        return 0;
    }

    if (word[i] == 'e' || word[i] == 'E')
    {
        int exponent_digits = 0;
        i++;
        if (word[i] == '+' || word[i] == '-')
        {
            i++;
        }
        while (isdigit((unsigned char)word[i]))
        {
            exponent_digits++;
            i++;
        }
        if (exponent_digits == 0)
        {
            return 0;
        }
    }

    if (word[i] == 'f' || word[i] == 'F')
    {
        i++;
    }

    return word[i] == '\0';
}

int is_string(const char *text)
{
    size_t length;

    if (text == NULL)
    {
        return 0;
    }
    length = strlen(text);
    return length >= 2 && text[0] == '"' && text[length - 1] == '"';
}

int is_character(const char *text)
{
    size_t length;

    if (text == NULL)
    {
        return 0;
    }
    length = strlen(text);
    return length >= 3 && text[0] == '\'' && text[length - 1] == '\'';
}

TokenType check_token(const char *token)
{
    if (is_keyword(token))
    {
        return KEYWORD;
    }
    if (is_constant(token))
    {
        return CONSTANT;
    }
    if (is_identifier(token))
    {
        return IDENTIFIER;
    }
    if (is_string(token))
    {
        return STRING_LITERAL;
    }
    if (is_character(token))
    {
        return CHARACTER_LITERAL;
    }
    return UNKNOWN;
}

void print_token(const char *token, TokenType type)
{
    static const char *const labels[] = {
        "KEYWORD", "IDENTIFIER", "OPERATOR", "CONSTANT",
        "SPECIAL SYMBOL", "STRING LITERAL", "CHARACTER LITERAL", "UNKNOWN"
    };

    if (type >= KEYWORD && type <= UNKNOWN)
    {
        printf("%-20s -> %s\n", token, labels[type]);
    }
}
