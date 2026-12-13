#include "substring_search.h"

namespace search {

namespace {

int maxInt(int a, int b) { return a > b ? a : b; }

}

Positions naive(const std::string& text, const std::string& pattern) {
    Positions res;
    const std::size_t n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return res;
    for (std::size_t i = 0; i + m <= n; ++i) {
        std::size_t j = 0;
        while (j < m && text[i + j] == pattern[j]) ++j;
        if (j == m) res.push_back(i);
    }
    return res;
}

Positions kmp(const std::string& text, const std::string& pattern) {
    Positions res;
    const int n = static_cast<int>(text.size());
    const int m = static_cast<int>(pattern.size());
    if (m == 0 || m > n) return res;

    std::vector<int> pi(m, 0);
    for (int i = 1, k = 0; i < m; ++i) {
        while (k > 0 && pattern[i] != pattern[k]) k = pi[k - 1];
        if (pattern[i] == pattern[k]) ++k;
        pi[i] = k;
    }

    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k > 0 && text[i] != pattern[k]) k = pi[k - 1];
        if (text[i] == pattern[k]) ++k;
        if (k == m) {
            res.push_back(static_cast<std::size_t>(i - m + 1));
            k = pi[k - 1];
        }
    }
    return res;
}

Positions boyerMoore(const std::string& text, const std::string& pattern) {
    Positions res;
    const int n = static_cast<int>(text.size());
    const int m = static_cast<int>(pattern.size());
    if (m == 0 || m > n) return res;

    std::vector<int> badChar(256, -1);
    for (int i = 0; i < m; ++i) badChar[static_cast<unsigned char>(pattern[i])] = i;

    std::vector<int> shift(m + 1, 0), border(m + 1, 0);
    int i = m, j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        --i;
        --j;
        border[i] = j;
    }
    j = border[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }

    int s = 0;
    while (s <= n - m) {
        int k = m - 1;
        while (k >= 0 && pattern[k] == text[s + k]) --k;
        if (k < 0) {
            res.push_back(static_cast<std::size_t>(s));
            s += shift[0];
        } else {
            const int bad = k - badChar[static_cast<unsigned char>(text[s + k])];
            s += maxInt(shift[k + 1], bad);
        }
    }
    return res;
}

}
