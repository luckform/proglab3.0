#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace search {

using Positions = std::vector<std::size_t>;

Positions naive(const std::string& text, const std::string& pattern);
Positions kmp(const std::string& text, const std::string& pattern);
Positions boyerMoore(const std::string& text, const std::string& pattern);

}
