#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "error.h"
#include "buffer.h"
#include "main.h"

bf2_error_t bf2_init(struct bf2_t *bf2) {
    bf2_error_t error = bf2_buffer_init(&bf2->output);
    if (error != bf2_error_no) return error;
    memset(bf2->handlers, 0, 8 * sizeof(bf2_handler_t));
    return bf2_error_no;
}

void bf2_free(struct bf2_t bf2) {
    bf2_buffer_free(bf2.output);
}

char *bf2_output_get_data(struct bf2_t bf2) {
    return bf2_buffer_get_data(bf2.output);
}

size_t bf2_output_get_length(struct bf2_t bf2) {
    return bf2_buffer_get_length(bf2.output);
}

size_t bf2_output_get_capacity(struct bf2_t bf2) {
    return bf2_buffer_get_capacity(bf2.output);
}

void bf2_output_clear(struct bf2_t *bf2) {
    return bf2_buffer_clear(&bf2->output);
}

bf2_error_t bf2_output_reserve(struct bf2_t *bf2, size_t size) {
    return bf2_buffer_reserve(&bf2->output, size);
}

bf2_error_t bf2_output_append(struct bf2_t *bf2, const void *data, size_t size) {
    return bf2_buffer_append(&bf2->output, data, size);
}

bf2_error_t bf2_output_append_char(struct bf2_t *bf2, char data) {
    return bf2_buffer_append_char(&bf2->output, data);
}

bf2_error_t bf2_output_append_string(struct bf2_t *bf2, const char *data) {
    return bf2_buffer_append_string(&bf2->output, data);
}

bf2_error_t bf2_output_append_raw_file(struct bf2_t *bf2, FILE *file) {
    return bf2_buffer_append_raw_file(&bf2->output, file);
}

bf2_error_t bf2_output_append_file(struct bf2_t *bf2, const char *path) {
    return bf2_buffer_append_file(&bf2->output, path);
}

bf2_error_t bf2_output_append_format_va(struct bf2_t *bf2, const char *data, va_list args) {
    return bf2_buffer_append_format_va(&bf2->output, data, args);
}

bf2_error_t bf2_output_append_format(struct bf2_t *bf2, const char *data, ...) {
    va_list ap;
    va_start(ap, data);
    bf2_error_t error = bf2_output_append_format_va(bf2, data, ap);
    va_end(ap);
    return error;
}

bf2_error_t bf2_output_prepend(struct bf2_t *bf2, const void *data, size_t size) {
    return bf2_buffer_prepend(&bf2->output, data, size);
}

bf2_error_t bf2_output_prepend_char(struct bf2_t *bf2, char data) {
    return bf2_buffer_prepend_char(&bf2->output, data);
}

bf2_error_t bf2_output_prepend_string(struct bf2_t *bf2, const char *data) {
    return bf2_buffer_prepend_string(&bf2->output, data);
}

bf2_error_t bf2_output_prepend_raw_file(struct bf2_t *bf2, FILE *file) {
    return bf2_buffer_prepend_raw_file(&bf2->output, file);
}

bf2_error_t bf2_output_prepend_file(struct bf2_t *bf2, const char *path) {
    return bf2_buffer_prepend_file(&bf2->output, path);
}

bf2_error_t bf2_output_prepend_format_va(struct bf2_t *bf2, const char *data, va_list args) {
    return bf2_buffer_prepend_format_va(&bf2->output, data, args);
}

bf2_error_t bf2_output_prepend_format(struct bf2_t *bf2, const char *data, ...) {
    va_list ap;
    va_start(ap, data);
    bf2_error_t error = bf2_output_prepend_format_va(bf2, data, ap);
    va_end(ap);
    return error;
}

uint64_t bf2_get_handler_index(char cmd) {
    switch (cmd) {
        case '+': return 0;
        case '-': return 1;
        case '>': return 2;
        case '<': return 3;
        case '.': return 4;
        case ',': return 5;
        case '[': return 6;
        case ']': return 7;
        default: break;
    }
    return -1ull;
}

void bf2_delete_handler(struct bf2_t *bf2, char cmd) {
    uint64_t index = bf2_get_handler_index(cmd);
    if (index >= 8) return;
    bf2->handlers[index] = NULL;
}

void bf2_set_handler(struct bf2_t *bf2, char cmd, bf2_handler_t handler) {
    uint64_t index = bf2_get_handler_index(cmd);
    if (index >= 8) return;
    bf2->handlers[index] = handler;
}

bool bf2_is_bf_haver(char cmd1, char cmd2) {
    return ((cmd1 == '+') && (cmd2 == '-')) || ((cmd1 == '-') && (cmd2 == '+')) || ((cmd1 == '>') && (cmd2 == '<')) || ((cmd1 == '<') && (cmd2 == '>'));
}

bool bf2_is_bf_clear(const char *cmds) {
    return (cmds[0] == '[') && ((cmds[1] == '-') || (cmds[1] == '+')) && (cmds[2] == ']');
}

char *bf2_optimize_bf_code(const char *bf_code) {
    size_t len = strlen(bf_code);
    char *code = (char*)malloc(len + 1);
    if (!code) return NULL;
    memmove(code, bf_code, len + 1);
    uint64_t w = 0;
    uint64_t r = 0;
    for (; code[r]; r++) {
        if (w && (bf2_is_bf_haver(code[w - 1], code[r]))) w--;
        else code[w++] = code[r];
    }
    code[w] = '\0';
    return code;
}

bf2_error_t bf2_translate(struct bf2_t *bf2, const char *bf_code) {
    char *code = bf2_optimize_bf_code(bf_code);
    if (!code) return bf2_error_allocate_memory;
    for (uint64_t i = 0; code[i];) {
        if ((code[i] == '+') && bf2->handlers[0]) {
            size_t count = 0;
            while (code[i] && (code[i] == '+')) { count++; i++; }
            bf2_error_t error = bf2->handlers[0](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == '-') && bf2->handlers[1]) {
            size_t count = 0;
            while (code[i] && (code[i] == '-')) { count++; i++; }
            bf2_error_t error = bf2->handlers[1](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == '>') && bf2->handlers[2]) {
            size_t count = 0;
            while (code[i] && (code[i] == '>')) { count++; i++; }
            bf2_error_t error = bf2->handlers[2](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == '<') && bf2->handlers[3]) {
            size_t count = 0;
            while (code[i] && (code[i] == '<')) { count++; i++; }
            bf2_error_t error = bf2->handlers[3](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == '.') && bf2->handlers[4]) {
            size_t count = 0;
            while (code[i] && (code[i] == '.')) { count++; i++; }
            bf2_error_t error = bf2->handlers[4](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == ',') && bf2->handlers[5]) {
            size_t count = 0;
            while (code[i] && (code[i] == ',')) { count++; i++; }
            bf2_error_t error = bf2->handlers[5](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == '[') && bf2->handlers[6]) {
            size_t count = 0;
            while (code[i] && (code[i] == '[')) { count++; i++; }
            bf2_error_t error = bf2->handlers[6](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else if ((code[i] == ']') && bf2->handlers[7]) {
            size_t count = 0;
            while (code[i] && (code[i] == ']')) { count++; i++; }
            bf2_error_t error = bf2->handlers[7](bf2, count);
            if (error != bf2_error_no) return error;
        }
        else i++;
    }
    free(code);
    return bf2_error_no;
}
