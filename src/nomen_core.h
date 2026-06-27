#ifndef NOMEN_CORE_H
#define NOMEN_CORE_H

#include <stdbool.h>

/* Global configuration structure for NomenClature */
struct NomenConfig {
  const char *language;
  bool fix;
  bool json;
  bool strict;
  bool no_context;
  bool verbose;
};

#endif
