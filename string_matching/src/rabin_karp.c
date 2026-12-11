#include "matching.h"
#include <string.h>

#define BASE 256ULL
#define MOD 1000000007ULL

MatchResult rabin_karp_search(const char *text, const char *pattern)
{
    MatchResult result = {0, 0};

    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0 || m > n)
        return result;

    uint64_t pattern_hash = 0;
    uint64_t text_hash = 0;
    uint64_t h = 1;

    // Calculate BASE^(m-1) % MOD
    for (size_t i = 1; i < m; i++)
        h = (h * BASE) % MOD;

    // Calculate initial hash values
    for (size_t i = 0; i < m; i++) {
        pattern_hash =
            (BASE * pattern_hash +
             (unsigned char)pattern[i]) % MOD;

        text_hash =
            (BASE * text_hash +
             (unsigned char)text[i]) % MOD;
    }

    // Search phase
    for (size_t i = 0; i <= n - m; i++) {

        if (pattern_hash == text_hash) {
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

        // Rolling hash
        if (i < n - m) {
            uint64_t outgoing =
                ((unsigned char)text[i] * h) % MOD;

            text_hash =
                (text_hash + MOD - outgoing) % MOD;

            text_hash =
                (text_hash * BASE +
                 (unsigned char)text[i + m]) % MOD;
        }
    }

    return result;
}
