#ifndef NOMEN_CLI_H
#define NOMEN_CLI_H

#include "../nomen_core.h"

/* Parse CLI options into config.
   Returns:  0 on success (paths stored in cfg->paths[])
            -1 on error
            -2 on --help or --version (print and exit) */
int parse_arguments (struct NomenConfig *config, int argc, char **argv);

#endif
