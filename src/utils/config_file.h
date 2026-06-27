#ifndef NOMEN_CONFIG_FILE_H
#define NOMEN_CONFIG_FILE_H

#include "../nomen_core.h"

/* Search for .nomenclature.toml starting from 'start_dir', walking up to /.
   Apply found settings to cfg.  Returns 1 if a config file was found and
   applied, 0 if not found. */
int load_config_file (struct NomenConfig *cfg, const char *start_dir);

#endif
