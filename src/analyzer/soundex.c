#include "soundex.h"
#include <ctype.h>
#include <string.h>

static char
get_digit (char c)
{
  static const char map[] = "01230120022455012623010202";
  c = tolower (c);
  return (c >= 'a' && c <= 'z') ? map[c - 'a'] : '0';
}

void
soundex (const char *src, char *dest)
{
  if (!src || src[0] == '\0')
    {
      strcpy (dest, "0000");
      return;
    }
  dest[0] = toupper (src[0]);
  int idx = 1;
  char last = get_digit (src[0]);
  for (int i = 1; src[i] && idx < 4; i++)
    {
      char d = get_digit (src[i]);
      if (d != '0')
        {
          if (d != last) dest[idx++] = d;
          last = d;
        }
      else if (tolower (src[i]) != 'h' && tolower (src[i]) != 'w')
        last = '0';
    }
  while (idx < 4) dest[idx++] = '0';
  dest[4] = '\0';
}
