#include "8english.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>

int main() {
    int n;
    char letter;
    std::cout << "Enter N and the initial letter (example: 3 a): ";
    if (!(std::cin >> n >> letter) || n < 0 || n > 2000 || !isLetter(letter)) {
        std::cerr << "Expected N from 0 to 2000 and an English letter.\n";
        return 1;
    }

    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Cannot open input.txt\n";
        return 1;
    }
    std::string text((std::istreambuf_iterator<char>(input)), {});
    std::set<std::string> seen;
    std::vector<std::string> words;
    std::size_t pos = 0;
    std::string word;
    while (nextWord(text, pos, word)) {
        if (lowerLetter(word[0]) == lowerLetter(letter) && seen.insert(lowerWord(word)).second) {
            words.push_back(word);
        }
    }

    std::stable_sort(words.begin(), words.end(), [](const auto& a, const auto& b) {
        return a.size() > b.size();
    });

    std::ofstream output("output.txt");
    if (!output) {
        std::cerr << "Cannot open output.txt\n";
        return 1;
    }
    const auto count = std::min(words.size(), static_cast<std::size_t>(n));
    for (std::size_t i = 0; i < count; ++i) {
        output << words[i] << '\n';
    }
}
