#include "analyzer.h"
#include "style_check.h"
#include "semantic_check.h"
#include "../utils/reporter.h"
#include <stdio.h>

void
nomen_analyze_identifier (const char *name, enum IdentifierType type, uint32_t line, const char *path)
{
  if (!check_identifier_style (name, type, "python"))
    {
      char msg[128];
      snprintf (msg, sizeof (msg), "Style violation in '%s'", name);
      report_warning (path, line, msg, NULL);
    }
  if (!check_identifier_semantics (name))
    {
      char msg[128];
      snprintf (msg, sizeof (msg), "Meaningless identifier '%s'", name);
      report_warning (path, line, msg, NULL);
    }
}
