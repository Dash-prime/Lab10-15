#ifndef MODULE3_H
#define MODULE3_H

#include "common.h"

typedef int (*LevenshteinFn)(const char *a, const char *b);

int levenshtein_stub(const char *a, const char *b);

int find_candidates(
    const char *word,
    const char *const *dict,
    int dict_size,
    int max_dist,
    LevenshteinFn lev_fn,
    Candidate out[MAX_CANDIDATES]
);

#endif /* MODULE3_H */
