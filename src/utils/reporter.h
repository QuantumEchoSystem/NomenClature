#ifndef NOMEN_REPORTER_H
#define NOMEN_REPORTER_H

#include <stdint.h>

/* Report a lint warning with location and optional suggestion */
void report_warning (const char *path, uint32_t line, const char *msg, const char *suggest);

#endif
