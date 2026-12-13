#include "word_tasks.h"

#include "text_utils.h"

namespace tasks {

namespace {

bool hasDigit(const std::string& s) {
    for (std::size_t i = 0; i < s.size(); ++i)
        if (text::isDigit(s[i])) return true;
    return false;
}

bool hasLetter(const std::string& s) {
    for (std::size_t i = 0; i < s.size(); ++i)
        if (text::isLetter(s[i])) return true;
    return false;
}

bool inSet(const std::string& set, char c) {
    const char lc = text::toLower(c);
    for (std::size_t i = 0; i < set.size(); ++i)
        if (text::toLower(set[i]) == lc) return true;
    return false;
}

}

Words reversed(const Words& w) {
    Words r;
    for (int i = static_cast<int>(w.size()) - 1; i >= 0; --i) r.push_back(w[i]);
    return r;
}

Words sortedAlphabetically(const Words& w) {
    Words r = w;
    for (std::size_t i = 1; i < r.size(); ++i) {
        const std::string key = r[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && text::lessIgnoreCase(key, r[j])) {
            r[j + 1] = r[j];
            --j;
        }
        r[j + 1] = key;
    }
    return r;
}

Words withoutDigits(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i)
        if (!hasDigit(w[i])) r.push_back(w[i]);
    return r;
}

Words withRepeatedLetters(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        int count[26] = {0};
        bool repeated = false;
        for (std::size_t k = 0; k < w[i].size(); ++k) {
            const char c = text::toLower(w[i][k]);
            if (!text::isLetter(c)) continue;
            if (++count[c - 'a'] >= 2) repeated = true;
        }
        if (repeated) r.push_back(w[i]);
    }
    return r;
}

Words withRepeatedFirstLetter(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        if (w[i].empty() || !text::isLetter(w[i][0])) continue;
        const char first = text::toLower(w[i][0]);
        for (std::size_t k = 1; k < w[i].size(); ++k) {
            if (text::toLower(w[i][k]) == first) {
                r.push_back(w[i]);
                break;
            }
        }
    }
    return r;
}

Words lettersThenDigitsThenMixed(const Words& w) {
    Words letters, digits, mixed;
    for (std::size_t i = 0; i < w.size(); ++i) {
        const bool l = hasLetter(w[i]);
        const bool d = hasDigit(w[i]);
        if (l && !d) letters.push_back(w[i]);
        else if (d && !l) digits.push_back(w[i]);
        else mixed.push_back(w[i]);
    }
    Words r = letters;
    for (std::size_t i = 0; i < digits.size(); ++i) r.push_back(digits[i]);
    for (std::size_t i = 0; i < mixed.size(); ++i) r.push_back(mixed[i]);
    return r;
}

Words capitalizeFirst(const Words& w) {
    Words r = w;
    for (std::size_t i = 0; i < r.size(); ++i)
        if (!r[i].empty()) r[i][0] = text::toUpper(r[i][0]);
    return r;
}

std::vector<int> lengths(const Words& w) {
    std::vector<int> r;
    for (std::size_t i = 0; i < w.size(); ++i) r.push_back(static_cast<int>(w[i].size()));
    return r;
}

Words removeChars(const Words& w, const std::string& chars) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        std::string s;
        for (std::size_t k = 0; k < w[i].size(); ++k)
            if (!inSet(chars, w[i][k])) s += w[i][k];
        if (!s.empty()) r.push_back(s);
    }
    return r;
}

Words digitsToLetters(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        std::string s;
        for (std::size_t k = 0; k < w[i].size(); ++k) {
            const char c = w[i][k];
            if (c >= '1' && c <= '9') s += static_cast<char>('a' + (c - '1'));
            else s += c;
        }
        r.push_back(s);
    }
    return r;
}

Words digitsToEnd(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        std::string head, tail;
        for (std::size_t k = 0; k < w[i].size(); ++k) {
            if (text::isDigit(w[i][k])) tail += w[i][k];
            else head += w[i][k];
        }
        r.push_back(head + tail);
    }
    return r;
}

std::string vertical(const Words& w) {
    std::string out;
    for (std::size_t i = 0; i < w.size(); ++i) {
        if (i > 0) out += '\n';
        for (std::size_t k = 0; k < w[i].size(); ++k) {
            out += w[i][k];
            out += '\n';
        }
    }
    return out;
}

std::string columns(const Words& w) {
    const int n = static_cast<int>(w.size());
    if (n == 0) return "";
    const int cols = n <= 20 ? 2 : 3;
    const int rows = (n + cols - 1) / cols;
    std::vector<int> width(cols, 0);
    for (int i = 0; i < n; ++i) {
        const int c = i / rows;
        const int len = static_cast<int>(w[i].size());
        if (len > width[c]) width[c] = len;
    }
    std::string out;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const int idx = c * rows + r;
            if (idx >= n) break;
            if (c > 0) out += "  ";
            for (int k = static_cast<int>(w[idx].size()); k < width[c]; ++k) out += ' ';
            out += w[idx];
        }
        out += '\n';
    }
    return out;
}

Words removeDuplicates(const Words& w) {
    Words r;
    for (std::size_t i = 0; i < w.size(); ++i) {
        bool seen = false;
        for (std::size_t k = 0; k < r.size(); ++k) {
            if (text::equalsIgnoreCase(r[k], w[i])) {
                seen = true;
                break;
            }
        }
        if (!seen) r.push_back(w[i]);
    }
    return r;
}

}
