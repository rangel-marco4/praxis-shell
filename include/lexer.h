#ifndef PSH_LEXER_H
#define PSH_LEXER_H

#include <stddef.h>

typedef struct {
    char **tokens; // dynamically allocated array of string pointers
    size_t count; // how many tokens are found
} token_list_t;

/* Splits a line into heap-allocated tokens separated by unquoted whitespace.
 * Returns 0 on success and populates *out; returns -1 on allocation or syntax error. */
int lexer_tokenize(const char *line, token_list_t *out);

/* Frees all token strings, the token array, and resets *list. */
void lexer_free(token_list_t *list);

#endif /* PSH_LEXER_H */