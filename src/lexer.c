#include "lexer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>


/* The lexer releases all memory owned by a token_list_t and 
resets it to a safe empty state */
void lexer_free(token_list_t *list) 
{
  // if list is empty then return; guards against a NULL pointer before dereferencing
  if (!list) return;

  // free each individual token string first so we do NOT LEAK heap blocks
  for (size_t i = 0; i < list->count; i++)
  {
    free(list->tokens[i]);
  }
  // once all individual tokens are free, free the array of char* pointers itself
  // then zero fields to prevent stale reuse
  free(list->tokens);
  list->tokens = NULL;
  list->count = 0;
}


// Copies [start, start + len) into a new heap string and appends it to list->tokens
static int append_token(token_list_t *list, const char *start, size_t len)
{
  // allocate len bytes for characters plus 1 byte for the C string null terminator '\0'
  char *copy = malloc(len + 1);
  if (!copy) return -1; // Out of memory: nothing allocated yet, safe to return failure

  memcpy(copy, start, len);
  copy[len] = '\0'; // here we <explicitly> terminate because memcpy does NOT add '\0'


  // We need to grow the dynamic pointer array by ONE slot. Keep the old pointer
  // until realloc succeeds
  char **grown = realloc(list->tokens, (list->count + 1) * sizeof(*grown));
  if (!grown) 
  {
    // Free 'copy' here because it is not yet stored in list->tokens for lexer_free to find
    free(copy); 
    return -1;
  }

  // Commit the resized array and store the new token at the old count index
  list->tokens = grown;
  list->tokens[list->count] = copy;
  list->count += 1;
  return 0;
}

// Scans 'line' and populates 'out' with heap-allocated tokens
int lexer_tokenize(const char *line, token_list_t *out)
{
  if (!line || !out) return -1;

  // Start from a clean slate in case the caller passed an uninitiated struct
  out->tokens = NULL;
  out->count = 0;

  // 'p' is a read-only cursor walking through the input string until '\0'
  const char *p = line;
  while(*p != '\0')
  {
    // Skip leading or between-token whitespace (cast to unsigned char for ctype safety)
    while (*p != '\0' && isspace((unsigned char)*p))
    {
      ++p;
    }
    if (*p == '\0')
    {
      break; // Reached the end of line after trailing whitespace
    }

    // TODO: Handle single/double quotes and fail on unclosed quotes
    const char *start = p; // Mark where this token begins
    while (*p != '\0' && !isspace((unsigned char)*p))
    {
      ++p;
    }

    // Pointer subtraction gives the exact number of bytes in this token
    size_t len = (size_t)(p - start);
    if (append_token(out, start, len) != 0)
    {
      // Clean up any tokens appended earlier in this call so no memory leaks on error
      lexer_free(out);
      return -1;
    }
  }

  return 0;
}