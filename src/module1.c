#include "module1.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char to_lower_rus(unsigned char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 192 && c <= 223)) return c + 32;
    if (c == 168) return 184;
    return c;
}

static int is_letter(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c >= 192 || c == 168 || c == 184;
}

char **load_tokens(const char *filename, int *out_count) {
    if (!filename || !out_count) return NULL;
    *out_count = 0;

    FILE *file = fopen(filename, "r");
    if (!file) return NULL;

    int capacity = 64;
    char **tokens = (char **)malloc((size_t)capacity * sizeof(char *));
    if (!tokens) {
        fclose(file);
        return NULL;
    }

    char buf[MAX_WORD_LEN];
    int len = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        if (is_letter((unsigned char)ch)) {
            if (len < MAX_WORD_LEN - 1) {
                buf[len++] = to_lower_rus((unsigned char)ch);
            }
        } else if (len > 0) {
            buf[len] = '\0';
            if (*out_count >= capacity) {
                capacity *= 2;
                tokens = (char **)realloc(tokens, (size_t)capacity * sizeof(char *));
            }
            tokens[*out_count] = (char *)malloc((size_t)(len + 1));
            strcpy(tokens[*out_count], buf);
            (*out_count)++;
            len = 0;
        }
    }

    if (len > 0) {
        buf[len] = '\0';
        if (*out_count >= capacity) {
            capacity *= 2;
            tokens = (char **)realloc(tokens, (size_t)capacity * sizeof(char *));
        }
        tokens[*out_count] = (char *)malloc((size_t)(len + 1));
        strcpy(tokens[*out_count], buf);
        (*out_count)++;
    }

    fclose(file);

    if (*out_count == 0) {
        free(tokens);
        return NULL; 
    }

    return tokens;
}

void free_tokens(char **tokens, int count) {
    if (!tokens) return;
    for (int i = 0; i < count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

