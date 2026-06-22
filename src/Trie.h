#ifndef TRIE_H
#define TRIE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class Trie {
private:
    struct TrieNode {
        std::unordered_map<char, std::unique_ptr<TrieNode>> children;
        bool isEndOfWord = false;
        int frequency = 0;
    };

    std::unique_ptr<TrieNode> root;

    void collectWords(const TrieNode* node,
                      std::string& current,
                      std::vector<std::pair<std::string, int>>& words) const;

public:
    Trie();

    void clear();
    void insert(const std::string& word);
    bool contains(const std::string& word) const;
    std::vector<std::string> autocomplete(const std::string& prefix, int k = 5) const;
};

#endif
