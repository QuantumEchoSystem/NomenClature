#ifndef NOMEN_SAFE_STRING_H
#define NOMEN_SAFE_STRING_H

#include <stddef.h>

/* Bounded string copy: returns 0 on success, non-zero on truncation */
int safe_strcpy (char *dest, size_t dest_sz, const char *src);

/* Bounded string concat: returns 0 on success, non-zero on truncation */
int safe_strcat (char *dest, size_t dest_sz, const char *src);

/* Bounded string formatting: returns negative on error, or chars written */
int safe_sprintf (char *dest, size_t dest_sz, const char *format, ...);

#endif
