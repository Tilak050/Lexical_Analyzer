int main(void)
{
    int count = 12;
    float value = .5;
    char letter = '\n';
    char *message = "hello \\\"lexer\\\"";
    count += 2;
    count <<= 1;
    // This fakeCommentToken should not appear
    /* Neither should fakeCommentToken */
    return count;
}
