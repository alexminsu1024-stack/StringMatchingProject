#define _POSIX_C_SOURCE 200809L

#include "matching.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define REPEAT 30

typedef MatchResult (*SearchFunction)(
    const char *, const char *
);

typedef struct {
    const char *name;
    SearchFunction search;
} Algorithm;

static double now_us(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec * 1000000.0
         + ts.tv_nsec / 1000.0;
}

static void generate_input(char *text,
                           char *pattern,
                           size_t n,
                           size_t m,
                           int type)
{
    if (type == 0) {
        // Random input
        for (size_t i = 0; i < n; i++)
            text[i] = 'A' + rand() % 26;

        for (size_t i = 0; i < m; i++)
            pattern[i] = 'A' + rand() % 26;

        // Insert at least one match
        memcpy(text + n / 2, pattern, m);

    } else if (type == 1) {
        // Repeated characters
        memset(text, 'A', n);
        memset(pattern, 'A', m);

    } else if (type == 2) {
        // Worst case for Naive
        memset(text, 'A', n);
        memset(pattern, 'A', m);
        pattern[m - 1] = 'B';

    } else {
        // No matching
        memset(text, 'A', n);
        memset(pattern, 'B', m);
    }

    text[n] = '\0';
    pattern[m] = '\0';
}

int main(void)
{
    size_t text_sizes[] = {
        1000, 10000, 100000, 1000000
    };

    size_t pattern_sizes[] = {
        8, 32, 128
    };

    const char *types[] = {
        "Random",
        "Repeated",
        "WorstCase",
        "NoMatch"
    };

    Algorithm algorithms[] = {
        {"Naive", naive_search},
        {"KMP", kmp_search},
        {"Rabin-Karp", rabin_karp_search}
    };

    srand(20261211);

    FILE *fp = fopen("experiments/results.csv", "w");

    if (fp == NULL) {
        perror("Cannot open results.csv");
        return EXIT_FAILURE;
    }

    fprintf(fp,
        "input_type,text_length,pattern_length,"
        "algorithm,time_us,comparisons,matches\n");

    for (int t = 0; t < 4; t++) {
        for (int x = 0; x < 4; x++) {
            for (int y = 0; y < 3; y++) {

                size_t n = text_sizes[x];
                size_t m = pattern_sizes[y];

                char *text = malloc(n + 1);
                char *pattern = malloc(m + 1);

                if (text == NULL || pattern == NULL) {
                    free(text);
                    free(pattern);
                    fclose(fp);
                    return EXIT_FAILURE;
                }

                generate_input(text, pattern, n, m, t);

                double total_time[3] = {0};
                uint64_t total_comp[3] = {0};
                size_t matches[3] = {0};

                // Warm-up and correctness check
                size_t expected =
                    naive_search(text, pattern).matches;

                for (int a = 0; a < 3; a++) {
                    MatchResult warmup =
                        algorithms[a].search(text, pattern);

                    if (warmup.matches != expected) {
                        fprintf(stderr, "Matching error\n");
                        free(text);
                        free(pattern);
                        fclose(fp);
                        return EXIT_FAILURE;
                    }
                }

                for (int r = 0; r < REPEAT; r++) {

                    // Rotate algorithm execution order
                    for (int k = 0; k < 3; k++) {
                        int a = (r + k) % 3;

                        double start = now_us();

                        MatchResult result =
                            algorithms[a].search(
                                text, pattern);

                        double end = now_us();

                        total_time[a] += end - start;
                        total_comp[a] += result.comparisons;
                        matches[a] = result.matches;
                    }
                }

                for (int a = 0; a < 3; a++) {
                    double avg_time =
                        total_time[a] / REPEAT;

                    uint64_t avg_comp =
                        total_comp[a] / REPEAT;

                    fprintf(fp,
                        "%s,%zu,%zu,%s,%.4f,%" PRIu64 ",%zu\n",
                        types[t], n, m,
                        algorithms[a].name,
                        avg_time, avg_comp, matches[a]);

                    printf(
                        "%-10s n=%-8zu m=%-4zu "
                        "%-12s %12.3f us\n",
                        types[t], n, m,
                        algorithms[a].name, avg_time);
                }

                fflush(fp);

                free(text);
                free(pattern);
            }
        }
    }

    fclose(fp);

    printf("\nBenchmark completed!\n");
    printf("Results saved to experiments/results.csv\n");

    return 0;
}
