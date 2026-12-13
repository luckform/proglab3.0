#pragma once
#include <string>
#include <vector>

namespace tasks {

using Words = std::vector<std::string>;

Words reversed(const Words& w);
Words sortedAlphabetically(const Words& w);
Words withoutDigits(const Words& w);
Words withRepeatedLetters(const Words& w);
Words withRepeatedFirstLetter(const Words& w);
Words lettersThenDigitsThenMixed(const Words& w);

Words capitalizeFirst(const Words& w);
std::vector<int> lengths(const Words& w);
Words removeChars(const Words& w, const std::string& chars);
Words digitsToLetters(const Words& w);
Words digitsToEnd(const Words& w);
std::string vertical(const Words& w);
std::string columns(const Words& w);

Words removeDuplicates(const Words& w);

}
