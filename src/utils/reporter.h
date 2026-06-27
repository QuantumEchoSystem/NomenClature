#ifndef NOMEN_REPORTER_H
#define NOMEN_REPORTER_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
  DIAG_STYLE,
  DIAG_SEMANTIC,
  DIAG_CONTEXT
} DiagKind;

/* Initialise the reporter.  Call once before any report_warning calls.
   json: emit machine-readable JSON instead of human-readable text.
   compact: reserved for future use (pass false). */
void reporter_init (bool json, bool compact);

/* Report a lint warning with location, kind, and optional suggestion. */
void report_warning (const char *path, uint32_t line, DiagKind kind,
                     const char *msg, const char *suggest);

/* Flush / finalise output (e.g. close a JSON array).  Call once at exit. */
void reporter_finish (void);

/* Return total number of warnings emitted since reporter_init. */
int reporter_warning_count (void);

#endif
