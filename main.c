#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    const char *filename = (argc > 1) ? argv[1] : "input.c";
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        perror("Unable to open source file");
        return 1;
    }

    printf("Lexical analysis of: %s\n\n", filename);
    if (!identify_tokens(fp))
    {
        fclose(fp);
        return 1;
    }

    if (fclose(fp) != 0)
    {
        perror("Unable to close source file");
        return 1;
    }

    return 0;
}
