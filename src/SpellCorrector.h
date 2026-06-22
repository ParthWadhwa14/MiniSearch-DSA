#ifndef SPELL_CORRECTOR_H
#define SPELL_CORRECTOR_H

#include <string>
#include <unordered_map>
#include <unordered_set>

class SpellCorrector {
private:
    std::unordered_set<std::string> dictionary;
    std::unordered_map<std::string, int> wordFrequencies;

public:
    void setDictionary(const std::unordered_set<std::string>& dictionary,
                       const std::unordered_map<std::string, int>& frequencies);

    int editDistance(const std::string& a, const std::string& b, int cutoff = 1000000) const;
    std::string getSuggestion(const std::string& word, int maxDistance = 2) const;
};

#endif
