#define _POSIX_C_SOURCE 200809L

#include "commands.h"
#include "history.h"
#include "utils.h"

#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>
#include <limits.h>

int cmd_historial(int argc, char **argv) {
    (void)argc; (void)argv;
    history_print();
    return 0;
}

int cmd_limpiar(int argc, char **argv) {
    (void)argc; (void)argv;
    
    printf("\033[2J\033[H");
    fflush(stdout);
    return 0;
}

int cmd_usuario(int argc, char **argv) {
    (void)argc; (void)argv;

    uid_t uid = getuid();
    struct passwd *pw = getpwuid(uid);

    if (pw) {
        printf("Usuario: %s\n", pw->pw_name);
        printf("UID: %d\n", (int)uid);
        printf("Home: %s\n", pw->pw_dir ? pw->pw_dir : "(desconocido)");
        printf("Shell: %s\n", pw->pw_shell ? pw->pw_shell : "(desconocido)");
    } else {
        // fallback
        const char *u = getenv("USER");
        printf("Usuario: %s\n", u ? u : "(desconocido)");
        printf("UID: %d\n", (int)uid);
    }

    return 0;
}

int cmd_directorio(int argc, char **argv) {
    (void)argc; (void)argv;

    char buf[PATH_MAX];
    if (getcwd(buf, sizeof(buf)) == NULL) {
        perror("directorio: getcwd");
        return 0;
    }
    puts(buf);
    return 0;
}