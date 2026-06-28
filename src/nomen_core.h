#ifndef NOMEN_CORE_H
#define NOMEN_CORE_H

#include <stdbool.h>

/* Global configuration structure for NomenClature */
struct NomenConfig {
  char *language;
  bool fix;
  bool json;
  bool strict;
  bool no_context;
  bool verbose;
};

/* Cleanup function for configuration */
void nomen_config_cleanup(struct NomenConfig *cfg);

#endif
