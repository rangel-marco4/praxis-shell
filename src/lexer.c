#include "lexer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

void lexer_free(token_list_t *list) 
{
  // if list is empty then return
  if (!list) return;

  // iterate through the list and free each individual token
  for (size_t i = 0; i < list->count; i++)
  {
    free(list->tokens[i]);
  }
  // once all individual tokens are free, then free
  // the tokens pointer
  free(list->tokens);
  list->tokens = NULL;
  list->count = 0;
}

static int append_token(token_list_t *list, const char *start, size_t len)
{
  char *copy = malloc(len + 1);
  if (!copy) return -1;

  memcpy(copy, start, len);
  copy[len] = '\0';

  char **grown = realloc(list->tokens, (list->count + 1) * sizeof(*grown));
  if (!grown) 
  {
    free(copy);
    return -1;
  }

  list->tokens = grown;
  list->tokens[list->count] = copy;
  list->count += 1;
  return 0;
}

int lexer_tokenize(const char *line, token_list_t *out)
{
  if (!line || !out) return -1;

  out->tokens = NULL;
  out->count = 0;

  const char *p = line;
  while(*p != '\0')
  {
    while (*p != '\0' && isspace((unsigned char)*p))
    {
      ++p;
    }
    if (*p == '\0')
    {
      break;
    }

    const char *start = p;
    while (*p != '\0' && !isspace((unsigned char)*p))
    {
      ++p;
    }

    size_t len = (size_t)(p - start);
    if (append_token(out, start, len) != 0)
    {
      lexer_free(out);
      return -1;
    }
  }

  return 0;
}