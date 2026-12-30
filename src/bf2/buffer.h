#ifndef _bf2_buffer_h
#define _bf2_buffer_h

#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>

#include "error.h"

struct bf2_buffer_t {
    char *data;
    size_t length;
    size_t capacity;
};

bf2_error_t bf2_buffer_init(struct bf2_buffer_t*);
void bf2_buffer_free(struct bf2_buffer_t);
char *bf2_buffer_get_data(struct bf2_buffer_t buffer);
size_t bf2_buffer_get_length(struct bf2_buffer_t buffer);
size_t bf2_buffer_get_capacity(struct bf2_buffer_t buffer);
void bf2_buffer_clear(struct bf2_buffer_t*);
bf2_error_t bf2_buffer_reserve(struct bf2_buffer_t*, size_t);
bf2_error_t bf2_buffer_append(struct bf2_buffer_t*, const void*, size_t);
bf2_error_t bf2_buffer_append_char(struct bf2_buffer_t*, char);
bf2_error_t bf2_buffer_append_string(struct bf2_buffer_t*, const char*);
bf2_error_t bf2_buffer_append_raw_file(struct bf2_buffer_t*, FILE*);
bf2_error_t bf2_buffer_append_file(struct bf2_buffer_t*, const char*);
bf2_error_t bf2_buffer_append_format_va(struct bf2_buffer_t*, const char*, va_list);
bf2_error_t bf2_buffer_append_format(struct bf2_buffer_t*, const char*, ...);
bf2_error_t bf2_buffer_prepend(struct bf2_buffer_t*, const void*, size_t);
bf2_error_t bf2_buffer_prepend_char(struct bf2_buffer_t*, char);
bf2_error_t bf2_buffer_prepend_string(struct bf2_buffer_t*, const char*);
bf2_error_t bf2_buffer_prepend_raw_file(struct bf2_buffer_t*, FILE*);
bf2_error_t bf2_buffer_prepend_file(struct bf2_buffer_t*, const char*);
bf2_error_t bf2_buffer_prepend_format_va(struct bf2_buffer_t*, const char*, va_list);
bf2_error_t bf2_buffer_prepend_format(struct bf2_buffer_t*, const char*, ...);

#endif
