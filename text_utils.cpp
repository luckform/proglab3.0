#include "text_utils.h"

namespace text {

bool isUpper(char c) { return c >= 'A' && c <= 'Z'; }
bool isLower(char c) { return c >= 'a' && c <= 'z'; }
bool isLetter(char c) { return isUpper(c) || isLower(c); }
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isWordChar(char c) { return isLetter(c) || isDigit(c); }
bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':' || c == '-';
}
bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
char toLower(char c) { return isUpper(c) ? static_cast<char>(c - 'A' + 'a') : c; }
char toUpper(char c) { return isLower(c) ? static_cast<char>(c - 'a' + 'A') : c; }

std::string lowered(const std::string& s) {
    std::string r;
    for (std::size_t i = 0; i < s.size(); ++i) r += toLower(s[i]);
    return r;
}

bool equalsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (toLower(a[i]) != toLower(b[i])) return false;
    return true;
}

bool lessIgnoreCase(const std::string& a, const std::string& b) {
    const std::size_t n = a.size() < b.size() ? a.size() : b.size();
    for (std::size_t i = 0; i < n; ++i) {
        const char ca = toLower(a[i]);
        const char cb = toLower(b[i]);
        if (ca != cb) return ca < cb;
    }
    return a.size() < b.size();
}

std::string join(const std::vector<std::string>& words, const std::string& separator) {
    std::string r;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i > 0) r += separator;
        r += words[i];
    }
    return r;
}

bool parseInt(const std::string& s, int& out) {
    std::size_t i = 0, n = s.size();
    while (i < n && isSpace(s[i])) ++i;
    while (n > i && isSpace(s[n - 1])) --n;
    bool negative = false;
    if (i < n && s[i] == '-') { negative = true; ++i; }
    if (i >= n || n - i > 9) return false;
    int v = 0;
    for (; i < n; ++i) {
        if (!isDigit(s[i])) return false;
        v = v * 10 + (s[i] - '0');
    }
    out = negative ? -v : v;
    return true;
}

std::string normalizeEllipsis(const std::string& raw) {
    std::string r;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        if (i + 2 < raw.size() && static_cast<unsigned char>(raw[i]) == 0xE2 &&
            static_cast<unsigned char>(raw[i + 1]) == 0x80 && static_cast<unsigned char>(raw[i + 2]) == 0xA6) {
            r += "...";
            i += 2;
        } else {
            r += raw[i];
        }
    }
    return r;
}

bool validate(const std::string& raw, std::string& error) {
    int words = 0;
    std::size_t len = 0;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const char c = raw[i];
        if (!isWordChar(c) && !isPunct(c) && !isSpace(c)) {
            error = "недопустимый символ (разрешены латинские буквы, цифры, пробелы и знаки препинания)";
            return false;
        }
        if (isWordChar(c)) {
            ++len;
            if (len == 1) ++words;
            if (len > 10) { error = "слово длиннее 10 символов"; return false; }
        } else {
            len = 0;
        }
    }
    if (words < 1) { error = "в последовательности нет слов"; return false; }
    if (words > 50) { error = "слов больше 50"; return false; }
    return true;
}

std::string fixCase(const std::string& word) {
    std::string r;
    for (std::size_t i = 0; i < word.size(); ++i)
        r += (i == 0) ? toUpper(word[i]) : toLower(word[i]);
    return r;
}

std::string collapsePunctuation(const std::string& marks) {
    if (marks.size() == 3 && marks[0] == '.' && marks[1] == '.' && marks[2] == '.') return "...";
    return std::string(1, marks[0]);
}

Sequence parse(const std::string& raw) {
    Sequence seq;
    const std::size_t n = raw.size();
    std::size_t i = 0;
    while (i < n) {
        if (isWordChar(raw[i])) {
            std::string w;
            while (i < n && isWordChar(raw[i])) { w += raw[i]; ++i; }
            const std::string fixed = fixCase(w);
            seq.original.push_back(w);
            seq.edited.push_back(fixed);
            seq.cleaned += fixed;
        } else {
            std::string marks;
            while (i < n && !isWordChar(raw[i])) {
                if (isPunct(raw[i])) marks += raw[i];
                ++i;
            }
            if (seq.edited.empty()) continue;
            if (!marks.empty()) seq.cleaned += collapsePunctuation(marks);
            if (i < n) seq.cleaned += ' ';
        }
    }
    if (!seq.cleaned.empty()) {
        const std::size_t last = seq.cleaned.size() - 1;
        if (seq.cleaned[last] != '.') {
            if (isPunct(seq.cleaned[last])) seq.cleaned[last] = '.';
            else seq.cleaned += '.';
        }
    }
    return seq;
}

}
