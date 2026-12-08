#define _POSIX_C_SOURCE 200809L

#include "lexer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  char *line = NULL;
  size_t cap = 0;

  for (;;)
  {
    fputs("psh> ", stdout);
    fflush(stdout);

    ssize_t nread = getline(&line, &cap, stdin);
    if (nread < 0)
    {
      putchar('\n');
      break;
    }

    if (nread > 0 && line[nread - 1] == '\n')
    {
      line[nread - 1] = '\0';
    }

    token_list_t tokens = {0};
    if (lexer_tokenize(line, &tokens) != 0)
    {
      fprintf(stderr, "psh: parse or allocation error\n");
      continue;
    }

    for (size_t i = 0; i < tokens.count; ++i) 
    {
      printf(" argv[%zu] = [%s]\n", i, tokens.tokens[i]);
    }

    lexer_free(&tokens);
  }

  free(line);
  return 0;
}