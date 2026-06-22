#include "InvertedIndex.h"

void InvertedIndex::clear() {
    index.clear();
    globalWordFrequency.clear();
}

void InvertedIndex::addDocument(int docId, const std::vector<std::string>& words) {
    for (int position = 0; position < static_cast<int>(words.size()); ++position) {
        const std::string& word = words[position];
        globalWordFrequency[word]++;

        auto& posting = index[word][docId];
        if (posting.frequency == 0) {
            posting.docId = docId;
        }
        posting.frequency++;
        posting.positions.push_back(position);
    }
}

bool InvertedIndex::contains(const std::string& word) const {
    return index.find(word) != index.end();
}

std::vector<Posting> InvertedIndex::getPostings(const std::string& word) const {
    std::vector<Posting> result;
    auto it = index.find(word);
    if (it == index.end()) {
        return result;
    }

    result.reserve(it->second.size());
    for (const auto& pair : it->second) {
        result.push_back(pair.second);
    }
    return result;
}

const Posting* InvertedIndex::getPosting(const std::string& word, int docId) const {
    auto wordIt = index.find(word);
    if (wordIt == index.end()) {
        return nullptr;
    }

    auto docIt = wordIt->second.find(docId);
    if (docIt == wordIt->second.end()) {
        return nullptr;
    }

    return &docIt->second;
}

int InvertedIndex::documentFrequency(const std::string& word) const {
    auto it = index.find(word);
    if (it == index.end()) {
        return 0;
    }
    return static_cast<int>(it->second.size());
}

int InvertedIndex::wordFrequency(const std::string& word) const {
    auto it = globalWordFrequency.find(word);
    if (it == globalWordFrequency.end()) {
        return 0;
    }
    return it->second;
}

size_t InvertedIndex::uniqueWordCount() const {
    return index.size();
}

std::unordered_set<std::string> InvertedIndex::getDictionary() const {
    std::unordered_set<std::string> dictionary;
    dictionary.reserve(index.size());
    for (const auto& pair : index) {
        dictionary.insert(pair.first);
    }
    return dictionary;
}

const std::unordered_map<std::string, int>& InvertedIndex::getWordFrequencies() const {
    return globalWordFrequency;
}
