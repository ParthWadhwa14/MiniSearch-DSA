#include "Trie.h"
#include <algorithm>

Trie::Trie() : root(std::make_unique<TrieNode>()) {}

void Trie::clear() {
    root = std::make_unique<TrieNode>();
}

void Trie::insert(const std::string& word) {
    TrieNode* current = root.get();

    for (char ch : word) {
        if (!current->children.count(ch)) {
            current->children[ch] = std::make_unique<TrieNode>();
        }
        current = current->children[ch].get();
    }

    current->isEndOfWord = true;
    current->frequency++;
}

bool Trie::contains(const std::string& word) const {
    const TrieNode* current = root.get();

    for (char ch : word) {
        auto it = current->children.find(ch);
        if (it == current->children.end()) {
            return false;
        }
        current = it->second.get();
    }

    return current->isEndOfWord;
}

void Trie::collectWords(const TrieNode* node,
                        std::string& current,
                        std::vector<std::pair<std::string, int>>& words) const {
    if (node->isEndOfWord) {
        words.push_back({current, node->frequency});
    }

    for (const auto& pair : node->children) {
        current.push_back(pair.first);
        collectWords(pair.second.get(), current, words);
        current.pop_back();
    }
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix, int k) const {
    const TrieNode* current = root.get();

    for (char ch : prefix) {
        auto it = current->children.find(ch);
        if (it == current->children.end()) {
            return {};
        }
        current = it->second.get();
    }

    std::vector<std::pair<std::string, int>> candidates;
    std::string currentWord = prefix;
    collectWords(current, currentWord, candidates);

    std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    std::vector<std::string> result;
    for (int i = 0; i < static_cast<int>(candidates.size()) && i < k; ++i) {
        result.push_back(candidates[i].first);
    }

    return result;
}
