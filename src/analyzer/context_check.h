#ifndef NOMEN_CONTEXT_CHECK_H
#define NOMEN_CONTEXT_CHECK_H

#include <stdbool.h>

/* Returns true if the variable name is appropriate inside the context */
bool check_context_appropriateness (const char *name, const char *context);

#endif
