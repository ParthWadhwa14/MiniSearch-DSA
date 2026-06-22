#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include "Posting.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class InvertedIndex {
private:
    std::unordered_map<std::string, std::unordered_map<int, Posting>> index;
    std::unordered_map<std::string, int> globalWordFrequency;

public:
    void clear();
    void addDocument(int docId, const std::vector<std::string>& words);

    bool contains(const std::string& word) const;
    std::vector<Posting> getPostings(const std::string& word) const;
    const Posting* getPosting(const std::string& word, int docId) const;

    int documentFrequency(const std::string& word) const;
    int wordFrequency(const std::string& word) const;
    size_t uniqueWordCount() const;

    std::unordered_set<std::string> getDictionary() const;
    const std::unordered_map<std::string, int>& getWordFrequencies() const;
};

#endif
