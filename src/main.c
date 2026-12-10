// Request POSIX.1-2008 declarations so getline() is available under strict C compiler flags
#define _POSIX_C_SOURCE 200809L

#include "lexer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  // 'line' points to a heap buffer managed by getline; 'cap' tracks its allocated capacity
  char *line = NULL;
  size_t cap = 0;

  // Main Read-Eval-Print Loop (REPL): exits on EOF (Ctrl+D) or read error
  for (;;)
  {
    fputs("psh> ", stdout);
    // Flush stdout so "psh> " appears immediately even without a trailing newline
    fflush(stdout);

    // getline() grows 'line' automatically for arbitrary-length input lines
    ssize_t nread = getline(&line, &cap, stdin);
    if (nread < 0)
    {
      putchar('\n'); // keep terminal formatting clean after Ctrl+D
      break;
    }

    // Strip the trailing '\n' so the last token does not accidentally include it
    if (nread > 0 && line[nread - 1] == '\n')
    {
      line[nread - 1] = '\0';
    }

    // Zero-initiated so all fields start clean before lexer_tokenize runs
    token_list_t tokens = {0};
    if (lexer_tokenize(line, &tokens) != 0)
    {
      fprintf(stderr, "psh: parse or allocation error\n");
      continue; // skip printing and loop back for the next command line
    }

    // Print each parsed token with its index for Phase 1 verification
    for (size_t i = 0; i < tokens.count; ++i) 
    {
      printf(" argv[%zu] = [%s]\n", i, tokens.tokens[i]);
    }

    // Release all the heap memory allocated for this line's tokens before next iteration
    lexer_free(&tokens);
  }

  // Free the reusable line buffer once when exiting the loop (getline allocates on heap)
  free(line);
  return 0;
}