#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <signal.h>

#include "bf2/main.h"

#ifndef _WIN32

#define _has_posix_signals 1

#endif

typedef struct bf2_t bf2_t;
typedef struct bf2_buffer_t bf2_buffer_t;

void signal_handler(int sig) {
    _Exit(128 + sig);
}

const char *code_begin = "static char memory[30000];\nstatic int ptr = 0;\n\n#define _CRT_SECURE_NO_WARNINGS\n\n#include <stdio.h>\n#include <stdlib.h>\n#include <signal.h>\n\n#ifdef _WIN32\n\n#include <conio.h>\n\n#else\n\n#include <termios.h>\n#include <unistd.h>\n#include <errno.h>\n\nstruct termios old_term;\nstatic int saved_term = 0;\n\n#endif\n\nstatic char current_char = 0;\n\nstatic void restore_terminal(void) {\n    #ifndef _WIN32\n\n    if (saved_term) {\n        tcsetattr(STDIN_FILENO, TCSANOW, &old_term);\n        saved_term = 0;\n    }\n\n    #endif\n}\n\nstatic void handle_signal(int signal_number) {\n    restore_terminal();\n    _Exit(128 + signal_number);\n}\n\nstatic void setup_signal_handlers(void) {\n    atexit(restore_terminal);\n\n    signal(SIGINT,  handle_signal);\n    signal(SIGTERM, handle_signal);\n    signal(SIGABRT, handle_signal);\n    signal(SIGILL, handle_signal);\n    signal(SIGFPE, handle_signal);\n    signal(SIGSEGV, handle_signal);\n\n    #ifndef _WIN32\n\n    signal(SIGHUP,  handle_signal);\n    signal(SIGQUIT, handle_signal);\n\n    #endif\n}\n\nstatic void enable_raw_mode(void) {\n    #ifndef _WIN32\n\n    struct termios new_term;\n\n    if (tcgetattr(STDIN_FILENO, &old_term) != 0) exit(1);\n\n    saved_term = 1;\n    new_term = old_term;\n    new_term.c_lflag &= ~(ICANON | ECHO | ECHONL);\n    new_term.c_cc[VMIN]  = 0;\n    new_term.c_cc[VTIME] = 0;\n\n    if (tcsetattr(STDIN_FILENO, TCSANOW, &new_term) != 0) exit(1);\n\n    #endif\n}\n\nstatic void input(void) {\n    #ifdef _WIN32\n\n    while (_kbhit()) current_char = (char)_getch();\n\n    #else\n\n    unsigned char byte;\n    ssize_t result;\n\n    while (1) {\n        result = read(STDIN_FILENO, &byte, 1);\n\n        if (result == 1) {\n            current_char = (char)byte;\n            continue;\n        }\n        \n        if (result < 0 && errno == EINTR) continue;\n        \n        break;\n    }\n\n    #endif\n\n    if (current_char) memory[ptr] = (char)current_char;\n    else memory[ptr] = 0;\n\n    current_char = 0;\n}\n\nint main(void) {\n    setup_signal_handlers();\n    enable_raw_mode();\n\n";
const char *code_end = "\n    return 0;\n}";

int deep = 1;

bf2_error_t handler_plus(bf2_t *bf2, size_t count) {
    for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
    if (bf2_output_append_format(bf2, "memory[ptr] += %zu;\n", count) != bf2_ok) exit(1);
    return bf2_ok;
}

bf2_error_t handler_minus(bf2_t *bf2, size_t count) {
    for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
    if (bf2_output_append_format(bf2, "memory[ptr] -= %zu;\n", count) != bf2_ok) exit(1);
    return bf2_ok;
}

bf2_error_t handler_right(bf2_t *bf2, size_t count) {
    for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
    if (bf2_output_append_format(bf2, "ptr += %zu;\n", count) != bf2_ok) exit(1);
    return bf2_ok;
}

bf2_error_t handler_left(bf2_t *bf2, size_t count) {
    for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
    if (bf2_output_append_format(bf2, "ptr -= %zu;\n", count) != bf2_ok) exit(1);
    return bf2_ok;
}

bf2_error_t handler_output(bf2_t *bf2, size_t count) {
    while (count--) {
        for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
        if (bf2_output_append_string(bf2, "putchar(memory[ptr]);\n") != bf2_ok) exit(1);
    }
    return bf2_ok;
}

bf2_error_t handler_input(bf2_t *bf2, size_t count) {
    while (count--) {
        for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
        if (bf2_output_append_string(bf2, "input();\n") != bf2_ok) exit(1);
    }
    return bf2_ok;
}

bf2_error_t handler_begin_loop(bf2_t *bf2, size_t count) {
    while (count--) {
        for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
        deep++;
        if (bf2_output_append_string(bf2, "while (memory[ptr]) {\n") != bf2_ok) exit(1);
    }
    return bf2_ok;
}

bf2_error_t handler_end_loop(bf2_t *bf2, size_t count) {
    while (count--) {
        deep--;
        for (int i = 0; i < deep; i++) { if (bf2_output_append_string(bf2, "    ") != bf2_ok) exit(1); }
        if (bf2_output_append_string(bf2, "}\n") != bf2_ok) exit(1);
    }
    return bf2_ok;
}

int main() {
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGABRT, signal_handler);
    signal(SIGILL, signal_handler);
    signal(SIGFPE, signal_handler);
    signal(SIGSEGV, signal_handler);
    
    #ifdef _has_posix_signals
    
    signal(SIGQUIT, signal_handler);
    signal(SIGHUP, signal_handler);
    
    #endif
    
    bf2_buffer_t code;
    if (bf2_buffer_init(&code) != bf2_ok) return 1;
    
    for (int ch = getchar(); ch != EOF; ch = getchar()) { if (bf2_buffer_append_char(&code, (char)ch) != bf2_ok) return 1; }
    
    bf2_t bf2;
    if (bf2_init(&bf2) != bf2_ok) return 1;
    
    bf2_set_handler(&bf2, '+', handler_plus);
    bf2_set_handler(&bf2, '-', handler_minus);
    bf2_set_handler(&bf2, '>', handler_right);
    bf2_set_handler(&bf2, '<', handler_left);
    bf2_set_handler(&bf2, '.', handler_output);
    bf2_set_handler(&bf2, ',', handler_input);
    bf2_set_handler(&bf2, '[', handler_begin_loop);
    bf2_set_handler(&bf2, ']', handler_end_loop);
    
    if (bf2_output_append_string(&bf2, code_begin) != bf2_ok) return 1;
    if (bf2_translate(&bf2, code.data) != bf2_ok) return 1;
    if (bf2_output_append_string(&bf2, code_end) != bf2_ok) return 1;
    
    puts(bf2.output.data);
    
    bf2_buffer_free(code);
    bf2_free(bf2);
    
    return 0;
}
