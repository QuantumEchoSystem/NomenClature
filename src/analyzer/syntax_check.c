#include "syntax_check.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SyntaxResult
check_syntax (const char *lang, const char *filepath)
{
  SyntaxResult res = { .passed = false, .message = {0} };
  char cmd[1024];

  /* Build the syntax-check command for the given language */
  if (strcmp (lang, "php") == 0)
    snprintf (cmd, sizeof (cmd), "php -l %s 2>&1", filepath);
  else if (strcmp (lang, "python") == 0)
    snprintf (cmd, sizeof (cmd), "python3 -m py_compile %s 2>&1", filepath);
  else if (strcmp (lang, "javascript") == 0)
    snprintf (cmd, sizeof (cmd), "node --check %s 2>&1", filepath);
  else if (strcmp (lang, "c") == 0)
    snprintf (cmd, sizeof (cmd), "gcc -fsyntax-only %s 2>&1", filepath);
  else if (strcmp (lang, "go") == 0)
    snprintf (cmd, sizeof (cmd), "go vet %s 2>&1", filepath);
  else
    {
      snprintf (res.message, sizeof (res.message),
                "No syntax checker available for '%s'", lang);
      res.passed = true;  /* not a failure, just unsupported */
      return res;
    }

  FILE *fp = popen (cmd, "r");
  if (!fp)
    {
      snprintf (res.message, sizeof (res.message),
                "Failed to run syntax checker for '%s'", lang);
      return res;
    }

  /* Read the output */
  size_t total = 0;
  char line[256];
  while (fgets (line, sizeof (line), fp) && total < sizeof (res.message) - 1)
    {
      size_t len = strlen (line);
      if (total + len < sizeof (res.message))
        {
          memcpy (res.message + total, line, len);
          total += len;
        }
    }
  res.message[total] = '\0';

  /* Trim trailing newlines */
  while (total > 0 && (res.message[total - 1] == '\n' || res.message[total - 1] == '\r'))
    res.message[--total] = '\0';

  (void)pclose (fp);

  /* Check for success */
  if (strcmp (lang, "php") == 0)
    res.passed = (strstr (res.message, "No syntax errors") != NULL);
  else if (strcmp (lang, "python") == 0)
    res.passed = (total == 0);  /* py_compile is silent on success */
  else if (strcmp (lang, "javascript") == 0)
    res.passed = (total == 0);
  else if (strcmp (lang, "c") == 0)
    res.passed = (total == 0);
  else if (strcmp (lang, "go") == 0)
    res.passed = (total == 0);

  if (res.passed && total == 0)
    snprintf (res.message, sizeof (res.message), "Syntax OK");

  return res;
}
