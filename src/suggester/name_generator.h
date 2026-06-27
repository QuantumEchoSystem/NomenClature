#ifndef NOMEN_NAME_GENERATOR_H
#define NOMEN_NAME_GENERATOR_H

#include <stddef.h>
#include <stdbool.h>

/* Proposes a corrected name for an identifier. Returns true if suggestion found. */
bool generate_name_suggestion (const char *orig_name, char *suggest_buf, size_t buf_sz);

#endif
