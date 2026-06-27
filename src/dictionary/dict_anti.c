#include "dictionary.h"
#include <string.h>

static const char *const anti_words[] = {
  "bar", "baz", "cnt", "data1", "foo", "temp", "test", "thing", "tmp", "usr"
};

bool
in_anti_dict (const char *word)
{
  int low = 0, high = sizeof (anti_words) / sizeof (anti_words[0]) - 1;
  while (low <= high)
    {
      int mid = low + (high - low) / 2;
      int cmp = strcmp (anti_words[mid], word);
      if (cmp == 0) return true;
      if (cmp < 0) low = mid + 1;
      else high = mid - 1;
    }
  return false;
}
