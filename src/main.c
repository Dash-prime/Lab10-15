#include "common.h"
#include "module3.h"
#include "module4.h"
#include <stdio.h>

int main(void) {
    /* Пример: пользователь вводит порог из меню (проверяем, что введено число, а не буквы) */
    const char *menu_input = "2";
    int max_dist = 0;
    if (!parse_int_strict(menu_input, &max_dist)) {
        fprintf(stderr, "Ошибка ввода: ожидалось целое число вместо '%s'.\n", menu_input);
        return 1;
    }

    const char *mock_dict[] = {"мальчик", "пошёл", "пошел", "в", "школу"};
    const char *mock_tokens[] = {"мальчик", "пошел", "в", "шклолу"};

    int dict_size = (int)(sizeof(mock_dict) / sizeof(mock_dict[0]));
    int token_count = (int)(sizeof(mock_tokens) / sizeof(mock_tokens[0]));

    ProcessStats stats = {0};
    int status = process_text(
        mock_tokens,
        token_count,
        mock_dict,
        dict_size,
        max_dist,
        "fixed.txt",
        levenshtein_stub,
        &stats
    );

    if (status != 0) {
        return 1;
    }

    return 0;
}

