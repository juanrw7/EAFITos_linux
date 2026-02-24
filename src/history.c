#include "history.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define HIST_SIZE 10

static char *g_hist[HIST_SIZE];
static int g_count = 0;   
static int g_next = 0;

static char *dupstr(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (!p) return NULL;
    memcpy(p, s, n);
    return p;
}

void history_add(const char *line) {
    if (!line || line[0] == '\0') return;

    char *copy = dupstr(line);
    if (!copy) return;

    if (g_hist[g_next]) {
        free(g_hist[g_next]);
        g_hist[g_next] = NULL;
    }

    g_hist[g_next] = copy;
    g_next = (g_next + 1) % HIST_SIZE;

    if (g_count < HIST_SIZE) g_count++;
}

void history_print(void) {
    int start = (g_next - g_count + HIST_SIZE) % HIST_SIZE;

    for (int i = 0; i < g_count; i++) {
        int idx = (start + i) % HIST_SIZE;
        if (g_hist[idx]) {
            printf("%d  %s\n", i + 1, g_hist[idx]);
        }
    }
}

void history_free(void) {
    for (int i = 0; i < HIST_SIZE; i++) {
        free(g_hist[i]);
        g_hist[i] = NULL;
    }
    g_count = 0;
    g_next = 0;
}