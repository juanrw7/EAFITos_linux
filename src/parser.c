#include "parser.h"
#include <string.h>

int parse_line(char *line, char **argv, int max_args) {
    if (!line || !argv || max_args <= 0) return 0;

    int argc = 0;
    char *tok = strtok(line, " \t");
    while (tok != NULL && argc < max_args - 1) {
        argv[argc++] = tok;
        tok = strtok(NULL, " \t");
    }
    argv[argc] = NULL;
    return argc;
}
