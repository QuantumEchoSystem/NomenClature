#include "style_check.h"
#include <ctype.h>
#include <string.h>

static bool
is_lower_snake_case (const char *s)
{
  if (!s || s[0] == '\0') return false;
  for (int i = 0; s[i]; i++)
    if (isupper ((unsigned char)s[i]) || s[i] == '-') return false;
  return true;
}

static bool
is_lower_camel_case (const char *s)
{
  if (!s || s[0] == '\0') return false;
  if (!islower ((unsigned char)s[0])) return false;
  return strchr (s, '_') == NULL;
}

static bool
is_pascal_case (const char *s)
{
  if (!s || s[0] == '\0') return false;
  if (!isupper ((unsigned char)s[0])) return false;
  return strchr (s, '_') == NULL;
}

static bool
is_upper_snake_case (const char *s)
{
  if (!s || s[0] == '\0') return false;
  for (int i = 0; s[i]; i++)
    if (islower ((unsigned char)s[i])) return false;
  return true;
}

bool
check_identifier_style (const char *name, enum IdentifierType type, const char *lang)
{
  if (!name || !*name)
    return true;

  if (type == ID_CONSTANT)
    return is_upper_snake_case (name);

  if (type == ID_CLASS)
    return is_pascal_case (name);

  if (lang && (strcmp (lang, "javascript") == 0 || strcmp (lang, "php") == 0))
    return is_lower_camel_case (name) || is_lower_snake_case (name);

  if (lang && strcmp (lang, "go") == 0)
    return strchr (name, '_') == NULL;

  /* Default Python-style rules */
  if (type == ID_FUNCTION || type == ID_VARIABLE)
    return is_lower_snake_case (name);
  return true;
}
