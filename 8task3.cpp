#include "8english.hpp"
#include <fstream>
#include <iostream>
#include <iterator>

int main() {
    std::ifstream input("input.txt", std::ios::binary);
    if (!input) {
        std::cerr << "Cannot open input.txt\n";
        return 1;
    }
    const std::string text((std::istreambuf_iterator<char>(input)), {});
    std::ofstream output("output.txt", std::ios::binary);
    if (!output) {
        std::cerr << "Cannot open output.txt\n";
        return 1;
    }

    std::size_t pos = 0;
    while (pos < text.size()) {
        if (!isLetter(text[pos])) {
            output.put(text[pos++]);
            continue;
        }

        const std::size_t start = pos;
        std::string letters;
        while (pos < text.size() && isLetter(text[pos])) {
            const char c = lowerLetter(text[pos++]);
            if (letters.find(c) == std::string::npos) {
                letters += c;
            }
        }

        output << text.substr(start, pos - start);
        if (letters.size() > 7) {
            output << '(' << letters << ')';
        }
    }
}
