#include "lexer.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

// Verifies that 'input' tokenizes into 'expected_count' tokens matching 'expected', 
// then frees all allocated memory and confirms the list struct is reset
static void assert_tokens(const char *input, const char *const *expected, size_t expected_count) 
{
    token_list_t list = {0};
    int rc = lexer_tokenize(input, &list);

    // Confirm tokenization succeeded and produced the expected number of tokens
    if (rc != 0 || list.count != expected_count) {
        fprintf(stderr, "Input [%s]: got rc=%d count=%zu, expected rc=0 count=%zu\n",
                input, rc, list.count, expected_count);
    }

    assert(rc == 0);
    assert(list.count == expected_count);

    // Compare every token one by one and print exact details on any mismatch
    for (size_t i = 0; i < expected_count; ++i) {
        assert(list.tokens[i] != NULL);
        if (strcmp(list.tokens[i], expected[i]) != 0)
        {
          fprintf(stderr, "Mismatch at index %zu: got [%s], expected [%s]\n", i, list.tokens[i], expected[i]);
        }
        assert(strcmp(list.tokens[i], expected[i]) == 0);
    }

    // Release heap memory and verify pointers/counts are zeroed out
    lexer_free(&list);
    assert(list.tokens == NULL);
    assert(list.count == 0);
}

// Verifies that invalid input (such as an unclosed quote) returns an error
// and leaves no partial allocations behind
static void assert_tokenize_error(const char *input) 
{
    token_list_t list = {0};
    int rc = lexer_tokenize(input, &list);

    assert(rc != 0);
    assert(list.tokens == NULL);
    assert(list.count == 0);
}

int main(void) 
{
    /* Whitespace and multiple spaces */
    {
        const char *expected[] = {"echo", "hello", "world"};
        assert_tokens("   echo    hello   world  ", expected, 3);
    }

    /* Empty or whitespace-only input */
    {
        assert_tokens("", NULL, 0);
        assert_tokens("    \t  ", NULL, 0);
    }

    /* Double and single quotes preserving inner spaces */
    {
        const char *expected[] = {"echo", "hello   world", "single 'quotes' inside"};
        assert_tokens("echo \"hello   world\" \"single 'quotes' inside\"", expected, 3);
    }

    /* Adjacent / combined quoted and unquoted segments */
    {
        const char *expected[] = {"foobar"};
        assert_tokens("\"foo\"'bar'", expected, 1);
    }

    /* Unclosed quotes should fail cleanly without leaking */
    assert_tokenize_error("echo \"unterminated");
    assert_tokenize_error("echo 'unterminated");

    printf("All lexer tests passed!\n");
    return 0;
}