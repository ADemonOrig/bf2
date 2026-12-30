#ifndef _bf2_h
#define _bf2_h

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>

#include "error.h"
#include "buffer.h"

struct bf2_t;

typedef bf2_error_t (*bf2_handler_t)(struct bf2_t*, size_t);

struct bf2_t {
    struct bf2_buffer_t output;
    bf2_handler_t handlers[8];
};

bf2_error_t bf2_init(struct bf2_t*);
void bf2_free(struct bf2_t);

char *bf2_output_get_data(struct bf2_t);
size_t bf2_output_get_length(struct bf2_t);
size_t bf2_output_get_capacity(struct bf2_t);
void bf2_output_clear(struct bf2_t*);
bf2_error_t bf2_output_reserve(struct bf2_t*, size_t);
bf2_error_t bf2_output_append(struct bf2_t*, const void*, size_t);
bf2_error_t bf2_output_append_char(struct bf2_t*, char);
bf2_error_t bf2_output_append_string(struct bf2_t*, const char*);
bf2_error_t bf2_output_append_raw_file(struct bf2_t*, FILE*);
bf2_error_t bf2_output_append_file(struct bf2_t*, const char*);
bf2_error_t bf2_output_append_format_va(struct bf2_t*, const char*, va_list);
bf2_error_t bf2_output_append_format(struct bf2_t*, const char*, ...);
bf2_error_t bf2_output_prepend(struct bf2_t*, const void*, size_t);
bf2_error_t bf2_output_prepend_char(struct bf2_t*, char);
bf2_error_t bf2_output_prepend_string(struct bf2_t*, const char*);
bf2_error_t bf2_output_prepend_raw_file(struct bf2_t*, FILE*);
bf2_error_t bf2_output_prepend_file(struct bf2_t*, const char*);
bf2_error_t bf2_output_prepend_format_va(struct bf2_t*, const char*, va_list);
bf2_error_t bf2_output_prepend_format(struct bf2_t*, const char*, ...);

uint64_t bf2_get_handler_index(char);
void bf2_delete_handler(struct bf2_t*, char);
void bf2_set_handler(struct bf2_t*, char, bf2_handler_t);

bool bf2_is_bf_haver(char, char);
bool bf2_is_bf_clear(const char*);
char *bf2_optimize_bf_code(const char*);
bf2_error_t bf2_translate(struct bf2_t*, const char*);

#endif
