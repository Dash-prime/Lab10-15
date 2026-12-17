#ifndef MODULE1_H
#define MODULE1_H

char **load_tokens(const char *filename, int *out_count);

void free_tokens(char **tokens, int count);

#endif 

