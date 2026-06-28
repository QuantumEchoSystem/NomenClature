#include "file_reader.h"
#include <stdio.h>
#include <stdlib.h>

char *
read_entire_file (const char *path, size_t *out_sz)
{
  FILE *f = fopen (path, "rb");
  if (!f)
    return NULL;
  if (fseek (f, 0, SEEK_END) != 0)
    {
      fclose (f);
      return NULL;
    }
  long sz = ftell (f);
  if (sz < 0)
    {
      fclose (f);
      return NULL;
    }
  /* Guard against integer overflow in sz+1 and unreasonably large files */
  if ((size_t)sz > (size_t)-2)
    {
      fclose (f);
      return NULL;
    }
  rewind (f);
  char *buf = malloc ((size_t)sz + 1);
  if (!buf)
    {
      fclose (f);
      return NULL;
    }
  size_t read_bytes = fread (buf, 1, sz, f);
  buf[read_bytes] = '\0';
  fclose (f);
  if (out_sz)
    *out_sz = read_bytes;
  return buf;
}
