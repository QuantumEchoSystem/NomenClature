#include "style_check.h"
#include <ctype.h>
#include <string.h>

static bool
is_all_lowercase (const char *s)
{
  for (int i = 0; s[i]; i++)
    if (isupper (s[i]) || s[i] == '-') return false;
  return true;
}

static bool
is_camel_or_pascal (const char *s, bool pascal)
{
  if (!s || s[0] == '\0') return false;
  if (pascal && !isupper (s[0])) return false;
  if (!pascal && !islower (s[0])) return false;
  return strchr (s, '_') == NULL;
}

bool
check_identifier_style (const char *name, enum IdentifierType type, const char *lang)
{
  (void)lang;
  if (type == ID_CONSTANT)
    {
      for (int i = 0; name[i]; i++)
        if (islower (name[i])) return false;
      return true;
    }
  if (type == ID_CLASS)
    return is_camel_or_pascal (name, true);
  if (type == ID_FUNCTION || type == ID_VARIABLE)
    return is_all_lowercase (name);
  return true;
}
