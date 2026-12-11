#ifndef MATCHING_H
#define MATCHING_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    size_t matches;
    uint64_t comparisons;
} MatchResult;

MatchResult naive_search(const char *text, const char *pattern);
MatchResult kmp_search(const char *text, const char *pattern);
MatchResult rabin_karp_search(const char *text, const char *pattern);

#endif
