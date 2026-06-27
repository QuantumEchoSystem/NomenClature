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
  int len = strlen (name);
  int start = 0;
  for (int i = 0; i <= len; i++)
    {
      bool is_trans = (i > 0 && islower (name[i - 1]) && isupper (name[i]));
      bool is_bound = (name[i] == '_' || isdigit (name[i]) || name[i] == '\0' || is_trans);
      if (is_bound)
        {
          if (i > start)
            {
              char buf[64] = {0};
              int w_len = (i - start < 63) ? (i - start) : 63;
              for (int k = 0; k < w_len; k++)
                buf[k] = tolower (name[start + k]);
              if (!is_word_ok (buf)) return false;
            }
          start = is_trans ? i : (i + 1);
        }
    }
  return true;
}
