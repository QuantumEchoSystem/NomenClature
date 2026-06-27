#include "dictionary.h"
#include "dict_core_data.h"
#include <string.h>

bool
in_core_dict (const char *word)
{
  int low = 0, high = sizeof (core_words) / sizeof (core_words[0]) - 1;
  while (low <= high)
    {
      int mid = low + (high - low) / 2;
      int cmp = strcmp (core_words[mid], word);
      if (cmp == 0) return true;
      if (cmp < 0) low = mid + 1;
      else high = mid - 1;
    }
  return false;
}
