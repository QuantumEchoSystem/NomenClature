#include "semantic_check.h"
#include "../dictionary/dictionary.h"
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

static bool
is_word_ok (const char *word)
{
  if (strlen (word) <= 1) return false;
  if (in_anti_dict (word)) return false;
  return in_core_dict (word) || in_tech_dict (word);
}

bool
check_identifier_semantics (const char *name)
{
  if (!name || !name[0]) return true;
  int len = strlen (name);
  /* Skip leading underscores (common in __construct, __init, etc.) */
  int start = 0;
  while (start < len && name[start] == '_') start++;
  if (start >= len) return true;  /* all underscores or empty */
  /* Skip trailing underscores (dunder methods like __init__) */
  int end = len;
  while (end > start && name[end - 1] == '_') end--;
  /* If only underscores remain (like __x__), skip entirely */
  if (end <= start) return true;
  for (int i = start; i <= end; i++)
    {
      bool is_trans = (i > start && islower ((unsigned char)name[i - 1]) && isupper ((unsigned char)name[i]));
      bool is_bound = (i == end || name[i] == '_' || isdigit ((unsigned char)name[i]) || is_trans);
      if (is_bound)
        {
          if (i > start)
            {
              char buf[64] = {0};
              int w_len = (i - start < 63) ? (i - start) : 63;
              for (int k = 0; k < w_len; k++)
                buf[k] = tolower ((unsigned char)name[start + k]);
              if (!is_word_ok (buf)) return false;
            }
          start = is_trans ? i : (i + 1);
        }
    }
  return true;
}
