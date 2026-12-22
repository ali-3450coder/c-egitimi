/* strutil.c - M18'de build/test altindaki kucucuk kutuphanenin gerceklestirimi. */

#include "strutil.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>

char *str_trim(char *s)
{
    if (s == NULL)
        return NULL;

    /* bastaki bosluklari gec */
    while (*s != '\0' && isspace((unsigned char)*s))
        s++;

    if (*s == '\0')
        return s;                     /* tumu bosluk -> bos string */

    /* sonu bul, sonra sondaki bosluklarin uzerinden geri git */
    char *end = s;
    while (*end != '\0')
        end++;
    do {
        end--;
    } while (end > s && isspace((unsigned char)*end));
    end[1] = '\0';

    return s;
}

size_t str_split_count(const char *s, char delim)
{
    if (s == NULL || *s == '\0')
        return 0;

    size_t fields = 1;
    for (; *s != '\0'; s++) {
        if (*s == delim)
            fields++;
    }
    return fields;
}

int str_parse_u32(const char *s, uint32_t *out)
{
    if (s == NULL || out == NULL || *s == '\0')
        return -1;

    /* Bastaki bosluk ve isaret karakterlerini ('+', '-') reddet. */
    if (!isdigit((unsigned char)s[0]))
        return -1;

    errno = 0;
    char *end;
    unsigned long v = strtoul(s, &end, 10);

    if (errno != 0 || end == s || *end != '\0' || v > 0xFFFFFFFFUL)
        return -1;

    *out = (uint32_t)v;
    return 0;
}
