#ifndef TYPES_H
#define TYPES_H

#define MAX_WORDS 1000   
#define MAX_LEN 64       

typedef struct {
    char words[MAX_WORDS][MAX_LEN];
    int count;
} WordList;

typedef struct {
    char word[MAX_LEN];
    int distance;
} Candidate;

#endif
