#ifndef COMMON_H
#define COMMON_H

#define MAX_CANDIDATES 5
#define MAX_WORD_LEN 128

typedef struct {
    char word[MAX_WORD_LEN];
    int dist;
} Candidate;

typedef struct {
    int total_words;
    int errors_found;
    int accuracy_percent;
} ProcessStats;

#endif /* COMMON_H */
