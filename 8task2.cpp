#include "8english.hpp"
#include <algorithm>
#include <iostream>
#include <vector>

bool isVowel(char c) {
    const char lower = lowerLetter(c);
    return lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u';
}

bool isLongPalindrome(const std::string& word) {
    if (word.size() < 3) {
        return false;
    }
    const std::string lower = lowerWord(word);
    return std::equal(lower.begin(), lower.begin() + lower.size() / 2, lower.rbegin());
}

int main() {
    std::string text;
    std::getline(std::cin, text);
    std::vector<std::string> words;
    std::size_t pos = 0;
    std::string word;
    while (nextWord(text, pos, word)) {
        words.push_back(word);
    }

    if (std::any_of(words.begin(), words.end(), isLongPalindrome)) {
        std::stable_sort(words.begin(), words.end(), [](const auto& a, const auto& b) {
            const auto vowelsA = std::count_if(a.begin(), a.end(), isVowel);
            const auto vowelsB = std::count_if(b.begin(), b.end(), isVowel);
            // Compare fractions by cross multiplication.
            return vowelsA * b.size() > vowelsB * a.size();
        });
    } else {
        for (auto& item : words) {
            std::string changed;
            for (char c : item) {
                if (!isVowel(c)) {
                    changed.append(2, c);
                }
            }
            item = changed;
        }
        std::stable_sort(words.begin(), words.end(), [](const auto& a, const auto& b) {
            return lowerWord(a) < lowerWord(b);
        });
    }

    bool first = true;
    for (const auto& item : words) {
        if (item.empty()) {
            continue;
        }
        if (!first) {
            std::cout << ' ';
        }
        std::cout << item;
        first = false;
    }
    std::cout << '\n';
}
