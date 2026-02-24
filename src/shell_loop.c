#define _POSIX_C_SOURCE 200809L

#include "shell.h"
#include "parser.h"
#include "commands.h"
#include "utils.h"

#include "history.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

typedef int (*cmd_fn)(int argc, char **argv);

typedef struct {
    const char *name;
    cmd_fn fn;
} CommandEntry;

static const CommandEntry COMMANDS[] = {
    {"listar", cmd_listar},
    {"leer", cmd_leer},
    {"tiempo", cmd_tiempo},
    {"calc", cmd_calc},
    {"ayuda", cmd_ayuda},

    {"historial", cmd_historial},
    {"limpiar", cmd_limpiar},
    {"usuario", cmd_usuario},
    {"directorio", cmd_directorio},

    {"salir", cmd_salir},
};

static void on_sigint(int signo) {
    (void)signo;
    const char msg[] = "\n";
    (void)write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

static void install_signals(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);

    signal(SIGTSTP, SIG_IGN);
}

static int dispatch(int argc, char **argv) {
    if (argc == 0 || !argv || !argv[0]) return 0;

    for (size_t i = 0; i < sizeof(COMMANDS)/sizeof(COMMANDS[0]); i++) {
        if (streq(argv[0], COMMANDS[i].name)) {
            return COMMANDS[i].fn(argc, argv);
        }
    }

    fprintf(stderr, "Comando no reconocido: %s\n", argv[0]);
    fprintf(stderr, "Escribe 'ayuda' para ver los comandos.\n");
    return 0;
}

int shell_run(void) {
    install_signals();

    char *line = NULL;
    size_t cap = 0;

    while (1) {
        fputs(EAFITOS_PROMPT, stdout);
        fflush(stdout);

        ssize_t n = getline(&line, &cap, stdin);
        if (n < 0) { // Ctrl+D / EOF
            fputs("\n", stdout);
            break;
        }

        rstrip_newlines(line);
        if (is_blank(line)) continue;

        history_add(line); 

        char *argv[EAFITOS_MAX_ARGS];
        int argc = parse_line(line, argv, EAFITOS_MAX_ARGS);

        int should_exit = dispatch(argc, argv);
        if (should_exit) break;
    }

    history_free();

    free(line);
    return 0;
}
