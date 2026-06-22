#include "TextProcessor.h"
#include <cctype>
#include <sstream>

TextProcessor::TextProcessor(bool removeStopWords)
    : removeStopWords(removeStopWords) {
    stopWords = {
        "a", "an", "the", "is", "are", "was", "were", "am",
        "in", "on", "at", "of", "for", "to", "from", "by",
        "and", "or", "but", "if", "then", "this", "that", "these",
        "those", "with", "as", "be", "been", "being", "it", "its"
    };
}

std::string TextProcessor::cleanText(const std::string& text) const {
    std::string cleaned;
    cleaned.reserve(text.size());

    for (unsigned char ch : text) {
        if (std::isalnum(ch)) {
            cleaned.push_back(static_cast<char>(std::tolower(ch)));
        } else {
            cleaned.push_back(' ');
        }
    }

    return cleaned;
}

std::vector<std::string> TextProcessor::tokenize(const std::string& text) const {
    std::string cleaned = cleanText(text);
    std::stringstream ss(cleaned);
    std::vector<std::string> tokens;
    std::string word;

    while (ss >> word) {
        if (removeStopWords && stopWords.count(word)) {
            continue;
        }
        tokens.push_back(word);
    }

    return tokens;
}
