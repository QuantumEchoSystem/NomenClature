#include "reporter.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

static bool g_json = false;
static bool g_color = false;
static int  g_count = 0;
static bool g_first_json = true;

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
}

void
reporter_finish (void)
{
  if (g_json)
    printf ("\n]\n");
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
      printf ("    \"file\": \"%s\",\n", path);
      printf ("    \"line\": %u,\n", line);
      printf ("    \"kind\": \"%s\",\n", kind_str (kind));
      printf ("    \"message\": \"%s\"", msg);
      if (suggest)
        printf (",\n    \"suggestion\": \"%s\"", suggest);
      printf ("\n  }");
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
