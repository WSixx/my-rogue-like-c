#define _POSIX_C_SOURCE 200809L
#include "terminal.h"

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios orig_termios;

static void term_disable_raw(void) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); }

[[nodiscard]] bool term_enable_raw(void) {
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) {
        perror("Habilitando terminal falhou");
        return false;
    }
    // Registrando callback para ser chamado na finalizacao
    if (atexit(term_disable_raw) != 0) {
        perror("Reset de terminal falhou");
        return false;
    }

    struct termios raw_terminos = orig_termios;
    raw_terminos.c_lflag &= ~(ECHO | ICANON);  // Ativamos modo sem esperar o ENTER
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_terminos) == -1) {
        perror("Set raw terminal falhou");
        return false;
    }
    return true;
}