#include "str_utils.h"
#include <ctype.h>
#include <stdlib.h>

/* Регистронезависимое равенство строк. */
bool str_ieq(const char *a, const char *b) {
    if (!a || !b) return false;
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return false;
        a++;
        b++;
    }
    return *a == *b;
}

/* Парсит double; запятая считается десятичным разделителем.
 * true — успех, значение записано в *out. */
bool str_parse_double(const char *s, double *out) {
    if (!s || !out) return false;

    char buf[64];
    size_t i = 0;
    while (s[i] && i + 1 < sizeof(buf)) {
        buf[i] = (s[i] == ',') ? '.' : s[i];
        i++;
    }
    if (s[i] != '\0') return false;   /* не влезло */
    buf[i] = '\0';

    char *end;
    double v = strtod(buf, &end);
    if (end == buf || *end != '\0') return false;
    *out = v;
    return true;
}