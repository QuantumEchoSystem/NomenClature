#include "analyzer.h"
#include "style_check.h"
#include "semantic_check.h"
#include "context_check.h"
#include "../suggester/name_generator.h"
#include "../utils/reporter.h"
#include <stdio.h>

void
nomen_analyze_identifier (const char *name, enum IdentifierType type,
                          uint32_t line, const char *path, const char *ctx,
                          const char *lang, bool no_context)
{
  if (!check_identifier_style (name, type, lang))
    {
      char msg[128];
      snprintf (msg, sizeof (msg), "Style violation in '%s'", name);
      report_warning (path, line, DIAG_STYLE, msg, NULL);
    }
  if (!check_identifier_semantics (name))
    {
      char msg[128], suggest[128] = {0};
      snprintf (msg, sizeof (msg), "Meaningless identifier '%s'", name);
      bool has_sug = generate_name_suggestion (name, suggest, sizeof (suggest));
      report_warning (path, line, DIAG_SEMANTIC, msg, has_sug ? suggest : NULL);
    }
  if (!no_context && !check_context_appropriateness (name, ctx))
    {
      char msg[192];
      snprintf (msg, sizeof (msg),
                "'%s' seems out of context for scope '%s'", name, ctx ? ctx : "<global>");
      report_warning (path, line, DIAG_CONTEXT, msg, NULL);
    }
}
