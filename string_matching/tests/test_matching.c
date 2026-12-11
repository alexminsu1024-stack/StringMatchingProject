#include "matching.h"
#include <stdio.h>
#include <stdlib.h>

static void test_case(const char *name,
                      const char *text,
                      const char *pattern,
                      size_t expected)
{
    MatchResult naive = naive_search(text, pattern);
    MatchResult kmp = kmp_search(text, pattern);
    MatchResult rk = rabin_karp_search(text, pattern);

    if (naive.matches != expected ||
        kmp.matches != expected ||
        rk.matches != expected) {

        printf("[FAIL] %s\n", name);
        printf("Expected: %zu\n", expected);
        printf("Naive: %zu\n", naive.matches);
        printf("KMP: %zu\n", kmp.matches);
        printf("Rabin-Karp: %zu\n", rk.matches);

        exit(EXIT_FAILURE);
    }

    printf("[PASS] %s\n", name);
}

int main(void)
{
    test_case("Normal matching",
              "ABABABCABABC", "ABC", 2);

    test_case("No matching",
              "ABCDEFG", "XYZ", 0);

    test_case("Repeated characters",
              "AAAAAA", "AA", 5);

    test_case("Overlapping matching",
              "ABABABA", "ABA", 3);

    test_case("Single character",
              "ABACADA", "A", 4);

    test_case("Pattern longer than text",
              "ABC", "ABCDE", 0);

    test_case("Empty text",
              "", "ABC", 0);

    test_case("Empty pattern",
              "ABC", "", 0);

    test_case("Exact matching",
              "HELLO", "HELLO", 1);

    test_case("Matching at the end",
              "ABCDEABC", "ABC", 2);

    printf("\nAll tests passed!\n");

    return 0;
}
