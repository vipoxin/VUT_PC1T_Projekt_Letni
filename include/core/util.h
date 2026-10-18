#include <cstdarg>
#include <cstdlib>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct {
        char  *s;
        size_t len;
} uti_string;

typedef struct {
        uti_string *s;
        size_t      offset;
        size_t      end;
} uti_string_slice;

static uti_string *new_uti_string(size_t a)
{
        uti_string *s = (uti_string *)malloc(sizeof(uti_string));
        if (!s)
                return NULL;
        char *c = (char *)malloc(a);
        if (!c) {
                free(s);
                return NULL;
        }
        s->len = a;
        s->s = c;
        return s;
}

static uti_string_slice *new_uti_string_slice(uti_string *s, ...)
{
        va_list argptr;
        va_start(argptr, s);
}
