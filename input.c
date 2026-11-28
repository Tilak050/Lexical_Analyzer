#include <stdio.h>

int main(void)
{
    int count = 10;
    float ratio = 25.50;
    char grade = 'A';
    const char *name = "lexer demo";

    // Increment and compare.
    count++;
    if (count >= 10 && ratio != 0.0)
    {
        printf("%s: %c\n", name, grade);
    }

    /* A block comment should be ignored by the lexer. */
    return 0;
}
