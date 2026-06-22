#ifndef TEXT_PROCESSOR_H
#define TEXT_PROCESSOR_H

#include <string>
#include <vector>
#include <unordered_set>

class TextProcessor {
private:
    std::unordered_set<std::string> stopWords;
    bool removeStopWords;

public:
    explicit TextProcessor(bool removeStopWords = false);

    std::string cleanText(const std::string& text) const;
    std::vector<std::string> tokenize(const std::string& text) const;
};

#endif
