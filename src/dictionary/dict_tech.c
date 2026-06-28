#include "dictionary.h"
#include <string.h>

static const char *const tech_words[] = {
  "api", "app", "args", "buf", "buffer", "cfg", "config", "db", "env", "err",
  "id", "impl", "info", "init", "json", "len", "msg", "num", "ok", "param",
  "path", "pkg", "ref", "res", "req", "self", "src", "std", "str", "sys",
  "this", "txt", "url", "val"
};

bool
in_tech_dict (const char *word)
{
  int low = 0, high = sizeof (tech_words) / sizeof (tech_words[0]) - 1;
  while (low <= high)
    {
      int mid = low + (high - low) / 2;
      int cmp = strcmp (tech_words[mid], word);
      if (cmp == 0) return true;
      if (cmp < 0) low = mid + 1;
      else high = mid - 1;
    }
  return false;
}
