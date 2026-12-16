#include "module4.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Проверка: в строке только целое число (без букв и мусора) */
int parse_int_strict(const char *str, int *out_value) {
    if (!str || !out_value) return 0;

    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    if (*str == '\0') return 0; /* пустая строка */

    errno = 0;
    char *endptr = NULL;
    long val = strtol(str, &endptr, 10);

    if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    if (endptr == str) {
        return 0; /* нет ни одной цифры (например, буквы) */
    }
    while (*endptr && isspace((unsigned char)*endptr)) {
        endptr++;
    }
    if (*endptr != '\0') {
        return 0; /* после числа есть буквы или битые символы */
    }

    *out_value = (int)val;
    return 1;
}

static int is_in_dict(const char *word, const char *const *dict, int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (dict[i] && strcmp(word, dict[i]) == 0) return 1;
    }
    return 0;
}

int process_text(
    const char *const *tokens,
    int token_count,
    const char *const *dict,
    int dict_size,
    int max_dist,
    const char *output_path,
    LevenshteinFn lev_fn,
    ProcessStats *out_stats
) {
    if (!tokens || token_count <= 0) {
        fprintf(stderr, "Ошибка: входной список слов пуст или некорректен.\n");
        return -1;
    }
    if (!dict || dict_size <= 0) {
        fprintf(stderr, "Ошибка: словарь пуст или не загружен.\n");
        return -1;
    }
    if (max_dist < 0) {
        fprintf(stderr, "Ошибка: порог расстояния не может быть отрицательным.\n");
        return -1;
    }
    if (!output_path || output_path[0] == '\0') {
        fprintf(stderr, "Ошибка: не задан путь к выходному файлу.\n");
        return -1;
    }

    FILE *out_file = fopen(output_path, "w");
    if (!out_file) {
        perror("Ошибка открытия файла для записи");
        return -1;
    }

    int errors = 0;
    int valid_tokens = 0;

    for (int i = 0; i < token_count; i++) {
        const char *tok = tokens[i];
        if (!tok || tok[0] == '\0') {
            /* Битая/пустая запись в массиве слов: пропускаем, чтобы не ломать вывод */
            continue;
        }

        if (valid_tokens > 0) {
            printf(" ");
            fprintf(out_file, " ");
        }
        valid_tokens++;

        if (is_in_dict(tok, dict, dict_size)) {
            printf("%s", tok);
            fprintf(out_file, "%s", tok);
        } else {
            Candidate cands[MAX_CANDIDATES];
            int n_cands = find_candidates(tok, dict, dict_size, max_dist, lev_fn, cands);
            if (n_cands > 0) {
                printf("[%s? %s]", tok, cands[0].word);
                fprintf(out_file, "[%s? %s]", tok, cands[0].word);
                errors++;
            } else {
                printf("%s", tok);
                fprintf(out_file, "%s", tok);
            }
        }
    }

    printf("\n");
    fprintf(out_file, "\n");
    fclose(out_file);

    if (valid_tokens == 0) {
        fprintf(stderr, "Ошибка: после фильтрации битых строк не осталось слов.\n");
        return -1;
    }

    double raw = ((double)(valid_tokens - errors) / (double)valid_tokens) * 100.0;
    int accuracy = (int)(raw >= 0.0 ? raw + 0.5 : raw - 0.5);
    if (accuracy < 0) accuracy = 0;
    if (accuracy > 100) accuracy = 100;

    int filled = (accuracy + 5) / 10;
    if (filled < 0) filled = 0;
    if (filled > 10) filled = 10;

    printf("найдено ошибок: %d из %d слов\n", errors, valid_tokens);
    printf("точность %d%% ", accuracy);
    for (int i = 0; i < filled; i++) printf("#");
    for (int i = filled; i < 10; i++) printf(".");
    printf("\n");

    if (out_stats) {
        out_stats->total_words = valid_tokens;
        out_stats->errors_found = errors;
        out_stats->accuracy_percent = accuracy;
    }

    return 0;
}
