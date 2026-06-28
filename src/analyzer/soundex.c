#include "soundex.h"
#include <ctype.h>
#include <string.h>

static char
get_digit (char c)
{
  static const char map[] = "01230120022455012623010202";
  unsigned char uc = (unsigned char)c;
  uc = tolower (uc);
  return (uc >= 'a' && uc <= 'z') ? map[uc - 'a'] : '0';
}

void
soundex (const char *src, char *dest)
{
  if (!src || src[0] == '\0')
    {
      strcpy (dest, "0000");
      return;
    }
  dest[0] = toupper ((unsigned char)src[0]);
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
      else if (tolower ((unsigned char)src[i]) != 'h' && tolower ((unsigned char)src[i]) != 'w')
        last = '0';
    }
  while (idx < 4) dest[idx++] = '0';
  dest[4] = '\0';
}
