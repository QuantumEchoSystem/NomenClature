#ifndef NOMEN_FILE_READER_H
#define NOMEN_FILE_READER_H

#include <stddef.h>

/* Read entire file into a heap-allocated buffer. Returns NULL on error. */
char *read_entire_file (const char *path, size_t *out_sz);

#endif
