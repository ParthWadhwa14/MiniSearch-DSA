#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "DocumentLoader.h"
#include "InvertedIndex.h"
#include "SpellCorrector.h"
#include "TextProcessor.h"
#include "Trie.h"
#include <string>
#include <vector>

struct EngineStats {
    int documentCount = 0;
    int totalTokens = 0;
    int uniqueWords = 0;
};

class SearchEngine {
private:
    DocumentLoader loader;
    TextProcessor processor;
    InvertedIndex invertedIndex;
    Trie trie;
    SpellCorrector spellCorrector;

    std::vector<Document> documents;
    std::vector<int> documentLengths;
    EngineStats stats;

    double calculateTfIdf(const std::string& word, const Posting& posting) const;
    std::vector<std::string> uniqueTokens(const std::vector<std::string>& tokens) const;

public:
    explicit SearchEngine(bool removeStopWords = false);

    void indexFolder(const std::string& folderPath);
    std::vector<SearchResult> search(const std::string& query, int topK = 10, bool andMode = false) const;
    std::vector<SearchResult> phraseSearch(const std::string& phrase, int topK = 10) const;
    std::vector<std::string> autocomplete(const std::string& prefix, int k = 5) const;
    std::string spellCorrect(const std::string& word, int maxDistance = 2) const;

    const Document& getDocument(int docId) const;
    EngineStats getStats() const;
    bool isIndexed() const;
};

#endif
