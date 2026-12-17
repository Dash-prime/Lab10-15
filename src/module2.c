#include "module2.h"
#include "common.h"
#include <string.h>

int levenshtein_distance(const char *a, const char *b) {
    if (!a || !b) return 999999;
    int len_a = (int)strlen(a);
    int len_b = (int)strlen(b);

    if (len_a >= MAX_WORD_LEN) len_a = MAX_WORD_LEN - 1;
    if (len_b >= MAX_WORD_LEN) len_b = MAX_WORD_LEN - 1;

    int dp[MAX_WORD_LEN][MAX_WORD_LEN];

    for (int i = 0; i <= len_a; i++) dp[i][0] = i;
    for (int j = 0; j <= len_b; j++) dp[0][j] = j;

    for (int i = 1; i <= len_a; i++) {
        for (int j = 1; j <= len_b; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int del = dp[i - 1][j] + 1;
            int ins = dp[i][j - 1] + 1;
            int sub = dp[i - 1][j - 1] + cost;

            int min_val = del < ins ? del : ins;
            if (sub < min_val) min_val = sub;
            dp[i][j] = min_val;
        }
    }

    return dp[len_a][len_b];
}

