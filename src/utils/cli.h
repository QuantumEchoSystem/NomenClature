#ifndef NOMEN_CLI_H
#define NOMEN_CLI_H

#include "../nomen_core.h"

/* Parse CLI options into config, return index of first non-option arg or -1 */
int parse_arguments (struct NomenConfig *config, int argc, char **argv);

#endif
