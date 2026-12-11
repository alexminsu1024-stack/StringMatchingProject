#include "matching.h"
#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    const char *text = "ABABABCABABC";
    const char *pattern = "ABC";

    MatchResult naive = naive_search(text, pattern);
    MatchResult kmp = kmp_search(text, pattern);
    MatchResult rk = rabin_karp_search(text, pattern);

    printf("String Matching Algorithm Comparison\n");
    printf("Text: %s\n", text);
    printf("Pattern: %s\n\n", pattern);

    printf("%-15s %10s %15s\n",
           "Algorithm", "Matches", "Comparisons");

    printf("%-15s %10zu %15" PRIu64 "\n",
           "Naive", naive.matches, naive.comparisons);

    printf("%-15s %10zu %15" PRIu64 "\n",
           "KMP", kmp.matches, kmp.comparisons);

    printf("%-15s %10zu %15" PRIu64 "\n",
           "Rabin-Karp", rk.matches, rk.comparisons);

    return 0;
}
