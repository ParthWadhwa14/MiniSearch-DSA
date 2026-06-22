#include "SearchEngine.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }

    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        end--;
    }

    return s.substr(start, end - start);
}

static std::string removeOuterQuotes(const std::string& s) {
    std::string t = trim(s);
    if (t.size() >= 2 && ((t.front() == '"' && t.back() == '"') ||
                          (t.front() == '\'' && t.back() == '\''))) {
        return t.substr(1, t.size() - 2);
    }
    return t;
}

static bool isInteger(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char ch : s) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

static void printHelp() {
    std::cout << "\nMiniSearch Commands\n";
    std::cout << "-------------------\n";
    std::cout << "index <folder_path>              Build index from .txt files\n";
    std::cout << "search <query> [--and|--or] [k]  Ranked keyword search\n";
    std::cout << "phrase <query> [k]               Exact phrase search\n";
    std::cout << "autocomplete <prefix> [k]        Trie-based autocomplete\n";
    std::cout << "spellcorrect <word>              DP edit-distance suggestion\n";
    std::cout << "stats                            Show index statistics\n";
    std::cout << "help                             Show commands\n";
    std::cout << "exit                             Quit program\n\n";
}

static void printResults(const SearchEngine& engine, const std::vector<SearchResult>& results) {
    if (results.empty()) {
        std::cout << "No results found.\n";
        return;
    }

    for (int i = 0; i < static_cast<int>(results.size()); ++i) {
        const Document& doc = engine.getDocument(results[i].docId);
        std::cout << i + 1 << ". " << doc.name
                  << " | score: " << results[i].score
                  << " | matches: " << results[i].matches
                  << " | path: " << doc.path << "\n";
    }
}

static std::vector<std::string> splitBySpaces(const std::string& s) {
    std::stringstream ss(s);
    std::vector<std::string> parts;
    std::string token;
    while (ss >> token) {
        parts.push_back(token);
    }
    return parts;
}

static void handleSearch(SearchEngine& engine, std::string rest) {
    bool andMode = false;
    int topK = 10;

    std::vector<std::string> parts = splitBySpaces(rest);
    std::vector<std::string> queryParts;

    for (const std::string& part : parts) {
        if (part == "--and") {
            andMode = true;
        } else if (part == "--or") {
            andMode = false;
        } else if (isInteger(part)) {
            topK = std::stoi(part);
        } else {
            queryParts.push_back(part);
        }
    }

    std::string query;
    for (size_t i = 0; i < queryParts.size(); ++i) {
        if (i > 0) {
            query += " ";
        }
        query += queryParts[i];
    }

    query = removeOuterQuotes(query);

    if (query.empty()) {
        std::cout << "Usage: search <query> [--and|--or] [k]\n";
        return;
    }

    auto results = engine.search(query, topK, andMode);
    printResults(engine, results);

    if (results.empty()) {
        std::string suggestion = engine.spellCorrect(query);
        if (!suggestion.empty()) {
            std::cout << "Did you mean: " << suggestion << "?\n";
        }
    }
}

static void handlePhrase(SearchEngine& engine, std::string rest) {
    int topK = 10;
    std::vector<std::string> parts = splitBySpaces(rest);

    if (!parts.empty() && isInteger(parts.back())) {
        topK = std::stoi(parts.back());
        parts.pop_back();
    }

    std::string phrase;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) {
            phrase += " ";
        }
        phrase += parts[i];
    }

    phrase = removeOuterQuotes(phrase);

    if (phrase.empty()) {
        std::cout << "Usage: phrase <query> [k]\n";
        return;
    }

    auto results = engine.phraseSearch(phrase, topK);
    printResults(engine, results);
}

int main() {
    SearchEngine engine(false);

    std::cout << "MiniSearch: DSA-based Search Engine\n";
    std::cout << "Type 'help' to see commands.\n";

    std::string line;

    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) {
            break;
        }

        line = trim(line);
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string command;
        ss >> command;

        std::string rest;
        std::getline(ss, rest);
        rest = trim(rest);

        try {
            if (command == "exit" || command == "quit") {
                break;
            } else if (command == "help") {
                printHelp();
            } else if (command == "index") {
                if (rest.empty()) {
                    std::cout << "Usage: index <folder_path>\n";
                    continue;
                }
                engine.indexFolder(removeOuterQuotes(rest));
            } else if (command == "search") {
                handleSearch(engine, rest);
            } else if (command == "phrase") {
                handlePhrase(engine, rest);
            } else if (command == "autocomplete") {
                std::vector<std::string> parts = splitBySpaces(rest);
                if (parts.empty()) {
                    std::cout << "Usage: autocomplete <prefix> [k]\n";
                    continue;
                }

                int k = 5;
                if (parts.size() >= 2 && isInteger(parts.back())) {
                    k = std::stoi(parts.back());
                    parts.pop_back();
                }

                std::string prefix = removeOuterQuotes(parts[0]);
                auto suggestions = engine.autocomplete(prefix, k);

                if (suggestions.empty()) {
                    std::cout << "No suggestions found.\n";
                } else {
                    for (const std::string& word : suggestions) {
                        std::cout << word << "\n";
                    }
                }
            } else if (command == "spellcorrect") {
                if (rest.empty()) {
                    std::cout << "Usage: spellcorrect <word>\n";
                    continue;
                }

                std::string suggestion = engine.spellCorrect(rest, 2);
                if (suggestion.empty()) {
                    std::cout << "No close suggestion found.\n";
                } else {
                    std::cout << "Did you mean: " << suggestion << "?\n";
                }
            } else if (command == "stats") {
                EngineStats stats = engine.getStats();
                std::cout << "Documents: " << stats.documentCount << "\n";
                std::cout << "Total tokens: " << stats.totalTokens << "\n";
                std::cout << "Unique words: " << stats.uniqueWords << "\n";
            } else {
                std::cout << "Unknown command. Type 'help'.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << "\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
