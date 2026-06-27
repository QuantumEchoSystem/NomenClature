#ifndef NOMEN_DICTIONARY_H
#define NOMEN_DICTIONARY_H

#include <stdbool.h>

/* Lookup functions for NomenClature dictionaries */
bool in_core_dict (const char *word);
bool in_tech_dict (const char *word);
bool in_anti_dict (const char *word);

#endif
