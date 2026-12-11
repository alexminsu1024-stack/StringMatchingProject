#include "matching.h"
#include <string.h>

MatchResult naive_search(const char *text, const char *pattern)
{
    MatchResult result = {0, 0};

    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0 || m > n)
        return result;

    for (size_t i = 0; i <= n - m; i++) {
        size_t j = 0;

        while (j < m) {
            result.comparisons++;

            if (text[i + j] != pattern[j])
                break;

            j++;
        }

        if (j == m)
            result.matches++;
    }

    return result;
}
