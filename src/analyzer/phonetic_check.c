#include "phonetic_check.h"
#include "soundex.h"
#include "../dictionary/dict_core_data.h"
#include <string.h>

const char *
suggest_phonetic_correction (const char *word)
{
  char target[5];
  soundex (word, target);
  int n = sizeof (core_words) / sizeof (core_words[0]);
  for (int i = 0; i < n; i++)
    {
      char cand[5];
      soundex (core_words[i], cand);
      if (strcmp (target, cand) == 0)
        return core_words[i];
    }
  return NULL;
}
