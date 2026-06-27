#include "safe_string.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

int
safe_strcpy (char *dest, size_t dest_sz, const char *src)
{
  if (!dest || dest_sz == 0 || !src)
    return -1;
  size_t len = strlen (src);
  if (len >= dest_sz)
    {
      memcpy (dest, src, dest_sz - 1);
      dest[dest_sz - 1] = '\0';
      return 1; /* Truncated */
    }
  memcpy (dest, src, len + 1);
  return 0;
}

int
safe_strcat (char *dest, size_t dest_sz, const char *src)
{
  if (!dest || dest_sz == 0 || !src)
    return -1;
  size_t cur_len = strlen (dest);
  if (cur_len >= dest_sz)
    return -1;
  return safe_strcpy (dest + cur_len, dest_sz - cur_len, src);
}

int
safe_sprintf (char *dest, size_t dest_sz, const char *format, ...)
{
  if (!dest || dest_sz == 0 || !format)
    return -1;
  va_list args;
  va_start (args, format);
  int ret = vsnprintf (dest, dest_sz, format, args);
  va_end (args);
  if (ret < 0 || (size_t)ret >= dest_sz)
    return -1;
  return ret;
}
