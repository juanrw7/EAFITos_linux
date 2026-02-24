#define _POSIX_C_SOURCE 200809L

#include "commands.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <time.h>

static void print_usage(const char *cmd) {
    if (streq(cmd, "listar")) {
        puts("Uso: listar\n  Muestra el contenido del directorio actual.");
    } else if (streq(cmd, "leer")) {
        puts("Uso: leer <archivo>\n  Muestra el contenido de un archivo de texto.");
    } else if (streq(cmd, "tiempo")) {
        puts("Uso: tiempo\n  Muestra la fecha y hora actual.");
    } else if (streq(cmd, "calc")) {
        puts("Uso: calc <num1> <operador> <num2>\n  Operadores: +  -  *  /  %\n  Ejemplo: calc 2 + 3");
    } else if (streq(cmd, "ayuda")) {
        puts("Uso: ayuda [comando]\n  Muestra la lista de comandos o la ayuda de un comando específico.");
    } 
    else if (streq(cmd, "historial")) {
      puts("Uso: historial\n  Muestra los últimos 10 comandos ingresados.");
    } else if (streq(cmd, "limpiar")) {
      puts("Uso: limpiar\n  Limpia la pantalla.");
    } else if (streq(cmd, "usuario")) {
      puts("Uso: usuario\n  Muestra información del usuario actual.");
    } else if (streq(cmd, "directorio")) {
      puts("Uso: directorio\n  Muestra el directorio de trabajo actual.");
    }
    else if (streq(cmd, "salir")) {
        puts("Uso: salir\n  Termina la shell.");
    } else {
        puts("Comando desconocido. Usa: ayuda");
    }
}

int cmd_listar(int argc, char **argv) {
    (void)argc; (void)argv;
    DIR *d = opendir(".");
    if (!d) {
        perror("listar: opendir");
        return 0;
    }

    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (streq(ent->d_name, ".") || streq(ent->d_name, "..")) continue;
        puts(ent->d_name);
    }

    closedir(d);
    return 0;
}

int cmd_leer(int argc, char **argv) {
    if (argc != 2) {
        print_usage("leer");
        return 0;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        fprintf(stderr, "leer: no se pudo abrir '%s': %s\n", argv[1], strerror(errno));
        return 0;
    }

    char buf[4096];
    while (fgets(buf, sizeof(buf), f) != NULL) {
        fputs(buf, stdout);
    }
    if (ferror(f)) {
        fprintf(stderr, "leer: error leyendo '%s'\n", argv[1]);
    }
    fclose(f);
    return 0;
}

int cmd_tiempo(int argc, char **argv) {
    (void)argc; (void)argv;

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        perror("tiempo: time");
        return 0;
    }

    struct tm *tm_now = localtime(&now);
    if (!tm_now) {
        perror("tiempo: localtime");
        return 0;
    }

    char out[128];
    if (strftime(out, sizeof(out), "%Y-%m-%d %H:%M:%S", tm_now) == 0) {
        fprintf(stderr, "tiempo: no se pudo formatear la fecha.\n");
        return 0;
    }
    puts(out);
    return 0;
}

static int parse_double(const char *s, double *out) {
    if (!s || !out) return 0;
    char *end = NULL;
    errno = 0;
    double v = strtod(s, &end);
    if (errno != 0) return 0;
    if (end == s || *end != '\0') return 0;
    *out = v;
    return 1;
}

static int parse_long(const char *s, long *out) {
    if (!s || !out) return 0;
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0) return 0;
    if (end == s || *end != '\0') return 0;
    *out = v;
    return 1;
}

int cmd_calc(int argc, char **argv) {
    if (argc != 4) {
        print_usage("calc");
        return 0;
    }

    const char *a_str = argv[1];
    const char *op = argv[2];
    const char *b_str = argv[3];

    if (strlen(op) != 1) {
        fprintf(stderr, "calc: operador inválido: '%s'\n", op);
        print_usage("calc");
        return 0;
    }

    char oper = op[0];

    if (oper == '%') {
        long a, b;
        if (!parse_long(a_str, &a) || !parse_long(b_str, &b)) {
            fprintf(stderr, "calc: para '%%' ambos operandos deben ser enteros.\n");
            return 0;
        }
        if (b == 0) {
            fprintf(stderr, "calc: división por cero.\n");
            return 0;
        }
        printf("%ld\n", a % b);
        return 0;
    }

    double a, b;
    if (!parse_double(a_str, &a) || !parse_double(b_str, &b)) {
        fprintf(stderr, "calc: operandos inválidos.\n");
        print_usage("calc");
        return 0;
    }

    double res = 0.0;
    switch (oper) {
        case '+': res = a + b; break;
        case '-': res = a - b; break;
        case '*': res = a * b; break;
        case '/':
            if (b == 0.0) {
                fprintf(stderr, "calc: división por cero.\n");
                return 0;
            }
            res = a / b;
            break;
        default:
            fprintf(stderr, "calc: operador no soportado: '%c'\n", oper);
            print_usage("calc");
            return 0;
    }

    if (res == (long long)res) printf("%lld\n", (long long)res);
    else printf("%.10g\n", res);

    return 0;
}

int cmd_ayuda(int argc, char **argv) {
    if (argc == 1) {
        puts("Comandos disponibles (modo individual):");
        puts("  listar                 - Muestra contenido del directorio actual");
        puts("  leer <archivo>         - Muestra contenido de un archivo de texto");
        puts("  tiempo                 - Muestra fecha y hora actual");
        puts("  calc <n1> <op> <n2>    - Calculadora básica");
        puts("  ayuda [comando]        - Ayuda general o por comando");
        puts("  historial              - Muestra últimos 10 comandos");
        puts("  limpiar                - Limpia la pantalla");
        puts("  usuario                - Muestra información del usuario");
        puts("  directorio             - Muestra directorio actual");
        puts("  salir                  - Termina la shell");
        puts("\nTip: escribe 'ayuda <comando>' para ver uso y ejemplos.");
        return 0;
    }
    if (argc == 2) {
        print_usage(argv[1]);
        return 0;
    }
    print_usage("ayuda");
    return 0;
}

int cmd_salir(int argc, char **argv) {
    (void)argc; (void)argv;
    return 1;
}
