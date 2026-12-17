#ifndef STR_UTILS_H
#define STR_UTILS_H

#include <stdbool.h>

bool str_ieq(const char *a, const char *b);
bool str_parse_double(const char *s, double *out);

#endif