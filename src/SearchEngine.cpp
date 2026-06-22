#include "SearchEngine.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

SearchEngine::SearchEngine(bool removeStopWords)
    : processor(removeStopWords) {}

bool SearchEngine::isIndexed() const {
    return !documents.empty();
}

void SearchEngine::indexFolder(const std::string& folderPath) {
    documents.clear();
    documentLengths.clear();
    invertedIndex.clear();
    trie.clear();
    stats = EngineStats{};

    auto start = std::chrono::high_resolution_clock::now();
    documents = loader.loadDocumentsFromFolder(folderPath);

    for (const Document& doc : documents) {
        std::vector<std::string> tokens = processor.tokenize(doc.content);
        documentLengths.push_back(static_cast<int>(tokens.size()));
        stats.totalTokens += static_cast<int>(tokens.size());

        invertedIndex.addDocument(doc.id, tokens);
        for (const std::string& token : tokens) {
            trie.insert(token);
        }
    }

    spellCorrector.setDictionary(invertedIndex.getDictionary(), invertedIndex.getWordFrequencies());

    stats.documentCount = static_cast<int>(documents.size());
    stats.uniqueWords = static_cast<int>(invertedIndex.uniqueWordCount());

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << "Indexed " << stats.documentCount << " documents in "
              << elapsed.count() << " seconds.\n";
}

std::vector<std::string> SearchEngine::uniqueTokens(const std::vector<std::string>& tokens) const {
    std::vector<std::string> unique;
    std::unordered_set<std::string> seen;

    for (const std::string& token : tokens) {
        if (!seen.count(token)) {
            seen.insert(token);
            unique.push_back(token);
        }
    }

    return unique;
}

double SearchEngine::calculateTfIdf(const std::string& word, const Posting& posting) const {
    int totalDocs = std::max(1, stats.documentCount);
    int df = invertedIndex.documentFrequency(word);
    int docLength = std::max(1, documentLengths[posting.docId]);

    double tf = static_cast<double>(posting.frequency) / docLength;
    double idf = std::log((static_cast<double>(totalDocs) + 1.0) / (df + 1.0)) + 1.0;

    return tf * idf * 100.0;
}

std::vector<SearchResult> SearchEngine::search(const std::string& query, int topK, bool andMode) const {
    if (!isIndexed()) {
        return {};
    }

    std::vector<std::string> tokens = uniqueTokens(processor.tokenize(query));
    if (tokens.empty()) {
        return {};
    }

    std::unordered_map<int, double> docScores;
    std::unordered_map<int, int> matchedTerms;

    for (const std::string& word : tokens) {
        std::vector<Posting> postings = invertedIndex.getPostings(word);

        for (const Posting& posting : postings) {
            docScores[posting.docId] += calculateTfIdf(word, posting);
            matchedTerms[posting.docId]++;
        }
    }

    std::vector<SearchResult> results;
    for (const auto& pair : docScores) {
        int docId = pair.first;
        double score = pair.second;
        int matches = matchedTerms[docId];

        if (andMode && matches != static_cast<int>(tokens.size())) {
            continue;
        }

        results.push_back({docId, score, matches});
    }

    std::sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b) {
        if (std::abs(a.score - b.score) > 1e-9) {
            return a.score > b.score;
        }
        if (a.matches != b.matches) {
            return a.matches > b.matches;
        }
        return a.docId < b.docId;
    });

    if (static_cast<int>(results.size()) > topK) {
        results.resize(topK);
    }

    return results;
}

std::vector<SearchResult> SearchEngine::phraseSearch(const std::string& phrase, int topK) const {
    if (!isIndexed()) {
        return {};
    }

    std::vector<std::string> tokens = processor.tokenize(phrase);
    if (tokens.empty()) {
        return {};
    }

    if (tokens.size() == 1) {
        return search(tokens[0], topK, false);
    }

    std::vector<Posting> firstPostings = invertedIndex.getPostings(tokens[0]);
    std::vector<SearchResult> results;

    for (const Posting& firstPosting : firstPostings) {
        int docId = firstPosting.docId;
        int phraseMatches = 0;

        for (int startPosition : firstPosting.positions) {
            bool found = true;

            for (int offset = 1; offset < static_cast<int>(tokens.size()); ++offset) {
                const Posting* nextPosting = invertedIndex.getPosting(tokens[offset], docId);
                if (nextPosting == nullptr) {
                    found = false;
                    break;
                }

                int requiredPosition = startPosition + offset;
                if (!std::binary_search(nextPosting->positions.begin(),
                                        nextPosting->positions.end(),
                                        requiredPosition)) {
                    found = false;
                    break;
                }
            }

            if (found) {
                phraseMatches++;
            }
        }

        if (phraseMatches > 0) {
            double score = phraseMatches * 100.0 / std::max(1, documentLengths[docId]);
            results.push_back({docId, score, phraseMatches});
        }
    }

    std::sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b) {
        if (a.matches != b.matches) {
            return a.matches > b.matches;
        }
        if (std::abs(a.score - b.score) > 1e-9) {
            return a.score > b.score;
        }
        return a.docId < b.docId;
    });

    if (static_cast<int>(results.size()) > topK) {
        results.resize(topK);
    }

    return results;
}

std::vector<std::string> SearchEngine::autocomplete(const std::string& prefix, int k) const {
    std::vector<std::string> tokens = processor.tokenize(prefix);
    if (tokens.empty()) {
        return {};
    }
    return trie.autocomplete(tokens[0], k);
}

std::string SearchEngine::spellCorrect(const std::string& word, int maxDistance) const {
    std::vector<std::string> tokens = processor.tokenize(word);
    if (tokens.empty()) {
        return "";
    }
    return spellCorrector.getSuggestion(tokens[0], maxDistance);
}

const Document& SearchEngine::getDocument(int docId) const {
    if (docId < 0 || docId >= static_cast<int>(documents.size())) {
        throw std::out_of_range("Invalid document id");
    }
    return documents[docId];
}

EngineStats SearchEngine::getStats() const {
    return stats;
}
