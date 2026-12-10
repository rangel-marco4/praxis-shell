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
    free(list->tokens[i]); // every individual word's memory is released
  }
  // once all individual tokens are free, free the array of char* pointers itself
  // then zero fields to prevent stale reuse
  free(list->tokens); // release the array that holds the char* pointers
  list->tokens = NULL;
  list->count = 0;
}

// Helper function to append one byte to a growable token buffer;
// returns 0 on success, -1 on OOM
static int buf_push(char **buf, size_t *len, size_t *cap, char ch)
{
  // Reserve +1 byte slot so caller can always write '\0' at (*buf)[*len]
  if (*len + 1 >= *cap)
  {
    size_t next_cap = (*cap == 0) ? 32 : (*cap * 2);
    char *grown = realloc(*buf, next_cap);
    if (!grown)
    {
      return -1;
    }
    *buf = grown;
    *cap = next_cap;
  }

  (*buf)[(*len)++] = ch;
  return 0;
}

// Scans 'line' and populates 'out' with heap-allocated tokens
// lexer_tokenize only READS the line which is why it is const,
// and splits the string into tokens and puts them into a token_list_t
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

    // Handle single/double/unterminated quotes
    char *buff= NULL; // utilize a helper buffer
    size_t len = 0;
    size_t cap = 0;
    char quote = 0; // 0: unquoted, '\'': single quote, '"': double quote

    // Scan the characters until unquoted whitespace or EOL
    while (*p != '\0')
    {
      char c = *p; // create temp char to use, set it to pointer *p

      // if we hit a single or double quote
      if (c == '\'' || c == '"')
      {
        if (quote == 0) 
        {
          quote = c; // enter quote mode without storing opening quote 
        } 
        else if (quote == c)
        {
          quote = 0; // exit quote mode without storing closing quote
        }
        else 
        {
          // opposite quote inside active quote is treated as literal text
          if (buf_push(&buff, &len, &cap, c) != 0)
          {
            free(buff);
            lexer_free(out);
            return -1;
          } 
        }
        ++p;
      }
      else if(quote == 0 && isspace((unsigned char)c))
      {
        break; // unquoted whitespace ends the current token
      }
      else
      {
        // normal character or whitespace inside active quotes
        if (buf_push(&buff, &len, &cap, c) != 0)
        {
          free(buff);
          lexer_free(out);
          return -1;
        }
        ++p;
      }
    }

    // Handle unclosed quotes
    if (quote != 0)
    {
      free(buff);
      lexer_free(out);
      return -1;
    }

    // Null-terminate the assembled token string
    if (buf_push(&buff, &len, &cap, '\0') != 0)
    {
      free(buff);
      lexer_free(out);
      return -1;
    }

    // Transfer ownership of 'buff' directly into out->tokens
    char **grown = realloc(out->tokens, (out->count + 1) * sizeof(*grown));
    if (!grown)
    {
      free(buff);
      lexer_free(out);
      return -1;
    }

    out->tokens = grown;
    out->tokens[out->count] = buff;
    out->count += 1;

  }

  return 0;
}