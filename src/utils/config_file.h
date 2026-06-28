#ifndef NOMEN_CONFIG_FILE_H
#define NOMEN_CONFIG_FILE_H

#include "../nomen_core.h"

/**
 * Load configuration from .nomenclature.toml file.
 * Searches up the directory tree from start_dir.
 * 
 * @param cfg Configuration structure to populate
 * @param start_dir Starting directory for search
 * @return 1 if config file found and loaded, 0 otherwise
 */
int load_config_file (struct NomenConfig *cfg, const char *start_dir);

#endif
