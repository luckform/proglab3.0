#pragma once
#include <string>
#include <vector>

namespace text {

struct Sequence {
    std::vector<std::string> original;
    std::vector<std::string> edited;
    std::string cleaned;
};

bool isUpper(char c);
bool isLower(char c);
bool isLetter(char c);
bool isDigit(char c);
bool isWordChar(char c);
bool isPunct(char c);
bool isSpace(char c);
char toLower(char c);
char toUpper(char c);

std::string lowered(const std::string& s);
bool equalsIgnoreCase(const std::string& a, const std::string& b);
bool lessIgnoreCase(const std::string& a, const std::string& b);
std::string join(const std::vector<std::string>& words, const std::string& separator);
bool parseInt(const std::string& s, int& out);

std::string normalizeEllipsis(const std::string& raw);
bool validate(const std::string& raw, std::string& error);
std::string fixCase(const std::string& word);
std::string collapsePunctuation(const std::string& marks);
Sequence parse(const std::string& raw);

}
