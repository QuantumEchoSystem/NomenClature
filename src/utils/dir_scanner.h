#ifndef NOMEN_DIR_SCANNER_H
#define NOMEN_DIR_SCANNER_H

#include "../nomen_core.h"

/* Callback type for custom file processing */
typedef void (*FileCallback)(struct NomenConfig *cfg, const char *filepath, void *userdata);

/* Recursively scan a directory and call run_nomen_parser on each
   recognized source file.  Returns number of files processed, or -1 on
   error. */
int scan_directory (struct NomenConfig *cfg, const char *dirpath);

/* Recursively scan a directory and call the callback on each recognized
   source file.  Returns number of files processed, or -1 on error.
   Respects cfg->language filter. */
int scan_directory_cb (struct NomenConfig *cfg, const char *dirpath,
                       FileCallback cb, void *userdata);

/* Returns 1 if path is a regular file, 0 if directory, -1 if unknown. */
int path_type (const char *path);

#endif
