#ifndef ENGLISH_HPP
#define ENGLISH_HPP

#include <cstddef>
#include <string>

inline bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

inline char lowerLetter(char c) {
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
}

inline std::string lowerWord(std::string word) {
    for (char& c : word) {
        c = lowerLetter(c);
    }
    return word;
}

inline bool nextWord(const std::string& text, std::size_t& pos, std::string& word) {
    while (pos < text.size() && !isLetter(text[pos])) {
        ++pos;
    }
    const std::size_t start = pos;
    while (pos < text.size() && isLetter(text[pos])) {
        ++pos;
    }
    word = text.substr(start, pos - start);
    return pos > start;
}

#endif
