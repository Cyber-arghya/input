#ifndef INPUT_H
#define INPUT_H

/*
 * input.h
 * Simple header-only input helpers for C (C11).
 * - Call `input(var)` with a scalar variable and the function will prompt
 *   "Enter var: ", parse your input, and keep asking until a valid value is entered.
 * - Call `input_str(buf)` for char arrays to read a full line into the buffer.
 *
 * The implementation is safe (fgets + strto*) and performs validation so callers
 * don't get partially-parsed values like scanf can produce. Works for int, float,
 * double, char, unsigned types, etc. Uses static inline functions and _Generic so
 * it can be included directly (no separate input.c required).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <stddef.h>

/* Public macros */
#define input(var) _Generic((var),                                  \
    int: _is_input_int,                                              \
    long: _is_input_long,                                            \
    long long: _is_input_ll,                                         \
    unsigned int: _is_input_uint,                                    \
    unsigned long: _is_input_ulong,                                  \
    short: _is_input_short,                                          \
    unsigned short: _is_input_ushort,                                \
    float: _is_input_float,                                          \
    double: _is_input_double,                                        \
    long double: _is_input_ldbl,                                     \
    char: _is_input_char,                                            \
    default: _is_input_unknown                                        \
)((void *)&(var), #var)

#define input_str(buf) _is_input_string((buf), sizeof(buf), #buf)
#define input_str_size(buf,size) _is_input_string((buf),(size),#buf)

/* Small helper: read a line into buf, strip newline, return 1 on success */
static inline int _is_read_line(char *buf, size_t size) {
    if (!buf || size == 0) return 0;
    if (!fgets(buf, (int)size, stdin)) return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len-1] == '\n') buf[len-1] = '\0';
    return 1;
}

static inline void _is_prompt(const char *name) {
    printf("Enter %s: ", name);
    fflush(stdout);
}

static inline void _is_input_string(char *buf, size_t bufsize, const char *name) {
    if (!buf || bufsize == 0) return;
    _is_prompt(name);
    if (!_is_read_line(buf, bufsize)) {
        buf[0] = '\0';
        return;
    }
    printf("You entered %s = %s\n", name, buf);
}

/* integer parse helper */
static inline int _is_parse_int(const char *s, long long *out) {
    if (!s || !*s) return 0;
    errno = 0;
    char *end;
    long long v = strtoll(s, &end, 10);
    if (end == s || errno != 0) return 0;
    *out = v;
    return 1;
}

/* helper: are remaining chars only whitespace? */
static inline int _is_all_trailing_space(const char *p) {
    while (p && *p) {
        if (!isspace((unsigned char)*p)) return 0;
        p++;
    }
    return 1;
}

/* implementations for scalar types */
static inline void _is_input_int(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter an integer\n"); continue; }
        errno = 0;
        char *end;
        long long v = strtoll(line, &end, 10);
        if (end == line || errno != 0 || ! _is_all_trailing_space(end)) {
            printf("Invalid integer — please try again\n");
            continue;
        }
        *(int *)ptr = (int)v;
        printf("You entered %s = %d\n", name, *(int *)ptr);
        break;
    }
}

static inline void _is_input_long(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        long v = strtol(line, &end, 10);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(long *)ptr = v;
        printf("You entered %s = %ld\n", name, *(long *)ptr);
        break;
    }
}

static inline void _is_input_ll(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        long long v = strtoll(line, &end, 10);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(long long *)ptr = v;
        printf("You entered %s = %lld\n", name, *(long long *)ptr);
        break;
    }
}

static inline void _is_input_uint(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        unsigned long v = strtoul(line, &end, 10);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(unsigned int *)ptr = (unsigned int)v;
        printf("You entered %s = %u\n", name, *(unsigned int *)ptr);
        break;
    }
}

static inline void _is_input_ulong(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        unsigned long v = strtoul(line, &end, 10);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(unsigned long *)ptr = v;
        printf("You entered %s = %lu\n", name, *(unsigned long *)ptr);
        break;
    }
}

static inline void _is_input_short(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        long long v;
        if (!_is_parse_int(line, &v)) { printf("Invalid number — please try again\n"); continue; }
        *(short *)ptr = (short)v;
        printf("You entered %s = %hd\n", name, *(short *)ptr);
        break;
    }
}

static inline void _is_input_ushort(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        unsigned long v = strtoul(line, &end, 10);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(unsigned short *)ptr = (unsigned short)v;
        printf("You entered %s = %hu\n", name, *(unsigned short *)ptr);
        break;
    }
}

static inline void _is_input_float(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        float v = strtof(line, &end);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid float — please try again\n"); continue; }
        *(float *)ptr = v;
        printf("You entered %s = %g\n", name, *(float *)ptr);
        break;
    }
}

static inline void _is_input_double(void *ptr, const char *name) {
    if (!ptr) return;
    char line[256];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        double v = strtod(line, &end);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid double — please try again\n"); continue; }
        *(double *)ptr = v;
        printf("You entered %s = %g\n", name, *(double *)ptr);
        break;
    }
}

static inline void _is_input_ldbl(void *ptr, const char *name) {
    if (!ptr) return;
    char line[512];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a number\n"); continue; }
        errno = 0; char *end;
        long double v = strtold(line, &end);
        if (end == line || errno != 0 || !_is_all_trailing_space(end)) { printf("Invalid number — please try again\n"); continue; }
        *(long double *)ptr = v;
        printf("You entered %s = %Lg\n", name, *(long double *)ptr);
        break;
    }
}

static inline void _is_input_char(void *ptr, const char *name) {
    if (!ptr) return;
    char line[8];
    for (;;) {
        _is_prompt(name);
        if (!_is_read_line(line, sizeof(line))) return;
        if (line[0] == '\0') { printf("Empty input — please enter a character\n"); continue; }
        char c = line[0];
        *(char *)ptr = c;
        printf("You entered %s = %c\n", name, *(char *)ptr);
        break;
    }
}

static inline void _is_input_unknown(void *ptr, const char *name) {
    (void)ptr;
    char buf[256];
    _is_prompt(name);
    if (!_is_read_line(buf, sizeof(buf))) return;
    printf("You entered %s = %s\n", name, buf);
}

#endif /* INPUT_SINGLE_H */
