#include "matching.h"
#include <string.h>
#include <stdlib.h>

MatchResult kmp_search(const char *text, const char *pattern)
{
    MatchResult result = {0, 0};

    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0 || m > n)
        return result;

    size_t *lps = malloc(m * sizeof(size_t));

    if (lps == NULL)
        abort();

    // Build LPS table
    lps[0] = 0;
    size_t len = 0;
    size_t i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else if (len != 0) {
            len = lps[len - 1];
        } else {
            lps[i] = 0;
            i++;
        }
    }

    // Search phase
    i = 0;
    size_t j = 0;

    while (i < n) {
        result.comparisons++;

        if (text[i] == pattern[j]) {
            i++;
            j++;

            if (j == m) {
                result.matches++;
                j = lps[j - 1];
            }
        } else if (j != 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }

    free(lps);

    return result;
}
