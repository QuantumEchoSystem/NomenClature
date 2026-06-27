#include "reporter.h"
#include <stdio.h>

void
report_warning (const char *path, uint32_t line, const char *msg, const char *suggest)
{
  printf ("%s:%u: warning: %s\n", path, line, msg);
  if (suggest)
    printf ("    Suggested fix: %s\n", suggest);
}
