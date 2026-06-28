#include "reporter.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

static bool g_json = false;
static bool g_color = false;
static int  g_count = 0;
static bool g_first_json = true;

/* Escape a string for JSON output; returns bytes written (excluding NUL). */
static int
json_escape (const char *src, char *dest, size_t dest_sz)
{
  size_t j = 0;
  if (dest_sz == 0)
    return 0;
  for (size_t i = 0; src[i] != '\0'; i++)
    {
      char c = src[i];
      const char *repl = NULL;
      char ubuf[7];
      if (c == '"' || c == '\\')
        {
          ubuf[0] = '\\';
          ubuf[1] = c;
          ubuf[2] = '\0';
          repl = ubuf;
        }
      else if (c == '\n')
        repl = "\\n";
      else if (c == '\r')
        repl = "\\r";
      else if (c == '\t')
        repl = "\\t";
      if (repl)
        {
          for (size_t k = 0; repl[k] != '\0'; k++)
            {
              if (j + 1 >= dest_sz)
                {
                  dest[j] = '\0';
                  return (int)j;
                }
              dest[j++] = repl[k];
            }
        }
      else
        {
          if (j + 1 >= dest_sz)
            {
              dest[j] = '\0';
              return (int)j;
            }
          dest[j++] = c;
        }
    }
  dest[j] = '\0';
  return (int)j;
}

static void
json_print_string (const char *key, const char *value)
{
  char escaped[512];
  json_escape (value, escaped, sizeof (escaped));
  printf ("    \"%s\": \"%s\"", key, escaped);
}

/* ANSI color codes */
#define COL_RESET  "\033[0m"
#define COL_BOLD   "\033[1m"
#define COL_YELLOW "\033[33m"
#define COL_CYAN   "\033[36m"
#define COL_GRAY   "\033[90m"

static const char *kind_str (DiagKind k)
{
  switch (k)
    {
    case DIAG_STYLE:    return "style";
    case DIAG_SEMANTIC: return "semantic";
    case DIAG_CONTEXT:  return "context";
    }
  return "unknown";
}

static const char *kind_icon (DiagKind k)
{
  switch (k)
    {
    case DIAG_STYLE:    return "⚠";
    case DIAG_SEMANTIC: return "✗";
    case DIAG_CONTEXT:  return "⊘";
    }
  return "?";
}

void
reporter_init (bool json_mode, bool force_color)
{
  g_json  = json_mode;
  g_color = force_color || (!json_mode && isatty (STDOUT_FILENO));
  g_count = 0;
  g_first_json = true;
  if (g_json)
    printf ("[\n");
  fflush (stdout);
}

void
reporter_finish (void)
{
  if (g_json)
    printf ("\n]\n");
  fflush (stdout);
}

void
report_warning (const char *path, uint32_t line, DiagKind kind,
                const char *msg, const char *suggest)
{
  g_count++;

  if (g_json)
    {
      if (!g_first_json) printf (",\n");
      g_first_json = false;
      printf ("  {\n");
      json_print_string ("file", path);
      printf (",\n");
      printf ("    \"line\": %u,\n", line);
      printf ("    \"kind\": \"%s\",\n", kind_str (kind));
      json_print_string ("message", msg);
      if (suggest)
        {
          printf (",\n");
          json_print_string ("suggestion", suggest);
        }
      printf ("\n  }");
      fflush (stdout);
    }
  else if (g_color)
    {
      printf ("%s%s%s:%s%u%s: %s%s %s%s%s\n",
              COL_BOLD, path, COL_RESET,
              COL_CYAN, line, COL_RESET,
              COL_YELLOW, kind_icon (kind), msg, COL_RESET, "");
      if (suggest)
        printf ("  %s→ %s%s\n", COL_GRAY, suggest, COL_RESET);
    }
  else
    {
      printf ("%s:%u: [%s] %s\n", path, line, kind_str (kind), msg);
      if (suggest)
        printf ("    → %s\n", suggest);
    }
}

int
reporter_warning_count (void)
{
  return g_count;
}
