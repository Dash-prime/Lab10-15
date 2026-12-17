#include "common.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    system("chcp 1251 > nul");

    int dict_size = 0;
    char **dict = load_tokens("dict.txt", &dict_size);
    if (!dict) {
        fprintf(stderr, "Ошибка: файл dict.txt не найден или пуст.\n");
        return 1;
    }

    int token_count = 0;
    char **tokens = load_tokens("text.txt", &token_count);
    if (!tokens) {
        fprintf(stderr, "Ошибка: файл text.txt не найден или пуст.\n");
        free_tokens(dict, dict_size);
        return 1;
    }

    ProcessStats stats = {0};
    int status = process_text(
        (const char *const *)tokens,
        token_count,
        (const char *const *)dict,
        dict_size,
        9999,
        "fixed.txt",
        levenshtein_distance,
        &stats
    );

    free_tokens(dict, dict_size);
    free_tokens(tokens, token_count);

    return (status == 0) ? 0 : 1;
}

