#include "name_generator.h"
#include "../analyzer/phonetic_check.h"
#include "../dictionary/dictionary.h"
#include "../utils/safe_string.h"
#include <ctype.h>
#include <string.h>

static const char *
correct_w (const char *w, bool *changed)
{
  if (strlen (w) > 1 && !in_anti_dict (w) && (in_core_dict (w) || in_tech_dict (w)))
    return w;
  /* Skip phonetic suggestions for very short words — soundex is unreliable */
  if (strlen (w) <= 3)
    return w;
  const char *s = suggest_phonetic_correction (w);
  if (s && strcmp (s, w) != 0)
    {
      *changed = true;
      return s;
    }
  return w;
}

bool
generate_name_suggestion (const char *orig, char *buf, size_t buf_sz)
{
  buf[0] = '\0';
  int len = strlen (orig), start = 0;
  bool changed = false;
  for (int i = 0; i <= len; i++)
    {
      bool trans = (i > 0 && islower (orig[i - 1]) && isupper (orig[i]));
      bool bound = (orig[i] == '_' || isdigit (orig[i]) || orig[i] == '\0' || trans);
      if (bound && i > start)
        {
          char w[64] = {0}, final_w[64];
          int w_len = (i - start < 63) ? (i - start) : 63;
          for (int k = 0; k < w_len; k++) w[k] = tolower (orig[start + k]);
          safe_strcpy (final_w, sizeof (final_w), correct_w (w, &changed));
          if (isupper (orig[start])) final_w[0] = toupper (final_w[0]);
          safe_strcat (buf, buf_sz, final_w);
          if (orig[i] == '_' || isdigit (orig[i]))
            {
              char delim[2] = {orig[i], '\0'};
              safe_strcat (buf, buf_sz, delim);
            }
          start = trans ? i : (i + 1);
        }
    }
  return changed;
}
