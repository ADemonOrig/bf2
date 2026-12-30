#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "error.h"
#include "buffer.h"

bf2_error_t bf2_buffer_init(struct bf2_buffer_t *buffer) {
    buffer->data = (char*)malloc(1);
    if (!buffer->data) return bf2_error_allocate_memory;
    buffer->data[0] = '\0';
    buffer->capacity = 1;
    buffer->length = 0;
    return bf2_error_no;
}

void bf2_buffer_free(struct bf2_buffer_t buffer) {
    if (buffer.data) free(buffer.data);
}

char *bf2_buffer_get_data(struct bf2_buffer_t buffer) {
    return buffer.data;
}

size_t bf2_buffer_get_length(struct bf2_buffer_t buffer) {
    return buffer.length;
}

size_t bf2_buffer_get_capacity(struct bf2_buffer_t buffer) {
    return buffer.capacity;
}

void bf2_buffer_clear(struct bf2_buffer_t *buffer) {
    buffer->length = 0;
    buffer->data[0] = '\0';
}

bf2_error_t bf2_buffer_reserve(struct bf2_buffer_t *buffer, size_t size) {
    if ((buffer->length + size) <= buffer->capacity) return bf2_error_no;
    while ((buffer->length + size) > buffer->capacity) {
        if ((buffer->capacity << 1) <= buffer->capacity) return bf2_error_allocate_memory;
        buffer->capacity <<= 1;
    }
    if (buffer->data) buffer->data = (char*)realloc(buffer->data, buffer->capacity);
    else buffer->data = (char*)malloc(buffer->capacity);
    if (!buffer->data) return bf2_error_allocate_memory;
    return bf2_error_no;
}

bf2_error_t bf2_buffer_append(struct bf2_buffer_t *buffer, const void *data, size_t size) {
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    memmove(buffer->data + buffer->length, data, size);
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_append_char(struct bf2_buffer_t *buffer, char data) {
    bf2_error_t error = bf2_buffer_reserve(buffer, 2);
    if (error != bf2_error_no) return error;
    buffer->data[buffer->length] = data;
    buffer->length += 1;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_append_string(struct bf2_buffer_t *buffer, const char *data) {
    return bf2_buffer_append(buffer, data, strlen(data));
}

bf2_error_t bf2_buffer_append_raw_file(struct bf2_buffer_t *buffer, FILE *file) {
    size_t filepos = ftell(file);
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    fseek(file, filepos, SEEK_SET);
    if (fread(buffer->data + buffer->length, 1, size, file) != size) return bf2_error_read_file;
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_append_file(struct bf2_buffer_t *buffer, const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) return bf2_error_open_file;
    bf2_error_t error = bf2_buffer_append_raw_file(buffer, file);
    fclose(file);
    return error;
}

bf2_error_t bf2_buffer_append_format_va(struct bf2_buffer_t *buffer, const char *data, va_list args) {
    va_list ap;
    va_copy(ap, args);
    size_t size = vsnprintf(NULL, 0, data, ap);
    va_end(ap);
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    va_copy(ap, args);
    vsnprintf(buffer->data + buffer->length, size + 1, data, ap);
    va_end(ap);
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_append_format(struct bf2_buffer_t *buffer, const char *data, ...) {
    va_list ap;
    va_start(ap, data);
    bf2_error_t error = bf2_buffer_append_format_va(buffer, data, ap);
    va_end(ap);
    return error;
}

bf2_error_t bf2_buffer_prepend(struct bf2_buffer_t *buffer, const void *data, size_t size) {
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    memmove(buffer->data + size, buffer->data, buffer->length);
    memmove(buffer->data, data, size);
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_prepend_char(struct bf2_buffer_t *buffer, char data) {
    bf2_error_t error = bf2_buffer_reserve(buffer, 2);
    if (error != bf2_error_no) return error;
    memmove(buffer->data + 1, buffer->data, buffer->length);
    buffer->data[0] = data;
    buffer->length += 1;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_prepend_string(struct bf2_buffer_t *buffer, const char *data) {
    return bf2_buffer_prepend(buffer, data, strlen(data));
}

bf2_error_t bf2_buffer_prepend_raw_file(struct bf2_buffer_t *buffer, FILE *file) {
    size_t filepos = ftell(file);
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    memmove(buffer->data + size, buffer->data, buffer->length);
    fseek(file, filepos, SEEK_SET);
    if (fread(buffer->data, 1, size, file) != size) return bf2_error_read_file;
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_prepend_file(struct bf2_buffer_t *buffer, const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) return bf2_error_open_file;
    bf2_error_t error = bf2_buffer_prepend_raw_file(buffer, file);
    fclose(file);
    return error;
}

bf2_error_t bf2_buffer_prepend_format_va(struct bf2_buffer_t *buffer, const char *data, va_list args) {
    va_list ap;
    va_copy(ap, args);
    size_t size = vsnprintf(NULL, 0, data, ap);
    va_end(ap);
    bf2_error_t error = bf2_buffer_reserve(buffer, size + 1);
    if (error != bf2_error_no) return error;
    va_copy(ap, args);
    memmove(buffer->data + size, buffer->data, buffer->length);
    vsnprintf(buffer->data, size + 1, data, ap);
    va_end(ap);
    buffer->length += size;
    buffer->data[buffer->length] = '\0';
    return bf2_error_no;
}

bf2_error_t bf2_buffer_prepend_format(struct bf2_buffer_t *buffer, const char *data, ...) {
    va_list ap;
    va_start(ap, data);
    bf2_error_t error = bf2_buffer_prepend_format_va(buffer, data, ap);
    va_end(ap);
    return error;
}
