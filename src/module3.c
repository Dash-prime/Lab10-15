#include "module3.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int levenshtein_stub(const char *a, const char *b) {
    int len_a = (int)strlen(a);
    int len_b = (int)strlen(b);

    if (strcmp(a, b) == 0) return 0;
    if (len_a == 0) return len_b;
    if (len_b == 0) return len_a;

    int *prev = (int *)malloc((size_t)(len_b + 1) * sizeof(int));
    int *curr = (int *)malloc((size_t)(len_b + 1) * sizeof(int));
    if (!prev || !curr) {
        free(prev);
        free(curr);
        return 999999;
    }

    for (int j = 0; j <= len_b; j++) prev[j] = j;

    for (int i = 1; i <= len_a; i++) {
        curr[0] = i;
        for (int j = 1; j <= len_b; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int del = prev[j] + 1;
            int ins = curr[j - 1] + 1;
            int sub = prev[j - 1] + cost;

            int min_val = del < ins ? del : ins;
            if (sub < min_val) min_val = sub;
            curr[j] = min_val;
        }
        int *tmp = prev;
        prev = curr;
        curr = tmp;
    }

    int result = prev[len_b];
    free(prev);
    free(curr);
    return result;
}

static int cmp_candidates(const void *p1, const void *p2) {
    const Candidate *c1 = (const Candidate *)p1;
    const Candidate *c2 = (const Candidate *)p2;
    if (c1->dist != c2->dist) {
        return (c1->dist < c2->dist) ? -1 : 1;
    }
    return strcmp(c1->word, c2->word);
}

int find_candidates(
    const char *word,
    const char *const *dict,
    int dict_size,
    int max_dist,
    LevenshteinFn lev_fn,
    Candidate out[MAX_CANDIDATES]
) {
    if (!word || !dict || dict_size <= 0 || max_dist < 0 || !lev_fn || !out) {
        return 0;
    }

    Candidate *all = (Candidate *)malloc((size_t)dict_size * sizeof(Candidate));
    if (!all) return 0;

    int found = 0;
    for (int i = 0; i < dict_size; i++) {
        if (!dict[i] || dict[i][0] == '\0') continue; /* пропускаем пустую/битую запись */
        int d = lev_fn(word, dict[i]);
        if (d <= max_dist) {
            snprintf(all[found].word, MAX_WORD_LEN, "%s", dict[i]);
            all[found].dist = d;
            found++;
        }
    }

    qsort(all, (size_t)found, sizeof(Candidate), cmp_candidates);

    int limit = found < MAX_CANDIDATES ? found : MAX_CANDIDATES;
    for (int i = 0; i < limit; i++) {
        out[i] = all[i];
    }

    free(all);
    return limit;
}
