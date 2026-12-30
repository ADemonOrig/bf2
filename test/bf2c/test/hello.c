static char memory[30000];
static int ptr = 0;

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#ifdef _WIN32

#include <conio.h>

#else

#include <termios.h>
#include <unistd.h>
#include <errno.h>

struct termios old_term;
static int saved_term = 0;

#endif

static char current_char = 0;

static void restore_terminal(void) {
    #ifndef _WIN32

    if (saved_term) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
        saved_term = 0;
    }

    #endif
}

static void handle_signal(int signal_number) {
    restore_terminal();
    _Exit(128 + signal_number);
}

static void setup_signal_handlers(void) {
    atexit(restore_terminal);

    signal(SIGINT,  handle_signal);
    signal(SIGTERM, handle_signal);
    signal(SIGABRT, handle_signal);
    signal(SIGILL, handle_signal);
    signal(SIGFPE, handle_signal);
    signal(SIGSEGV, handle_signal);

    #ifndef _WIN32

    signal(SIGHUP,  handle_signal);
    signal(SIGQUIT, handle_signal);

    #endif
}

static void enable_raw_mode(void) {
    #ifndef _WIN32

    struct termios new_term;

    if (tcgetattr(STDIN_FILENO, &old_term) != 0) exit(1);

    saved_term = 1;
    new_term = old_term;
    new_term.c_lflag &= ~(ICANON | ECHO | ECHONL);
    new_term.c_cc[VMIN]  = 0;
    new_term.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &new_term) != 0) exit(1);

    #endif
}

static void input(void) {
    #ifdef _WIN32

    while (_kbhit()) current_char = (char)_getch();

    #else

    unsigned char byte;
    ssize_t result;

    while (1) {
        result = read(STDIN_FILENO, &byte, 1);

        if (result == 1) {
            current_char = (char)byte;
            continue;
        }
        
        if (result < 0 && errno == EINTR) continue;
        
        break;
    }

    #endif

    if (current_char) memory[ptr] = (char)current_char;
    else memory[ptr] = 0;

    current_char = 0;
}

int main(void) {
    setup_signal_handlers();
    enable_raw_mode();

    memory[ptr] += 10;
    while (memory[ptr]) {
        ptr += 1;
        memory[ptr] += 3;
        ptr += 1;
        memory[ptr] += 7;
        ptr += 1;
        memory[ptr] += 9;
        ptr += 1;
        memory[ptr] += 10;
        ptr += 1;
        memory[ptr] += 11;
        ptr -= 5;
        memory[ptr] -= 1;
    }
    ptr += 2;
    memory[ptr] += 2;
    putchar(memory[ptr]);
    ptr += 2;
    memory[ptr] += 1;
    putchar(memory[ptr]);
    ptr += 1;
    memory[ptr] -= 2;
    putchar(memory[ptr]);
    putchar(memory[ptr]);
    memory[ptr] += 3;
    putchar(memory[ptr]);
    ptr -= 4;
    memory[ptr] += 2;
    putchar(memory[ptr]);
    ptr += 2;
    memory[ptr] -= 3;
    putchar(memory[ptr]);
    ptr += 2;
    putchar(memory[ptr]);
    memory[ptr] += 3;
    putchar(memory[ptr]);
    memory[ptr] -= 6;
    putchar(memory[ptr]);
    ptr -= 1;
    memory[ptr] -= 1;
    putchar(memory[ptr]);
    ptr -= 3;
    memory[ptr] += 1;
    putchar(memory[ptr]);

    return 0;
}
