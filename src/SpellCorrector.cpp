#include "SpellCorrector.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

void SpellCorrector::setDictionary(const std::unordered_set<std::string>& dict,
                                   const std::unordered_map<std::string, int>& frequencies) {
    dictionary = dict;
    wordFrequencies = frequencies;
}

int SpellCorrector::editDistance(const std::string& a, const std::string& b, int cutoff) const {
    const int n = static_cast<int>(a.size());
    const int m = static_cast<int>(b.size());

    if (std::abs(n - m) > cutoff) {
        return cutoff + 1;
    }

    std::vector<int> previous(m + 1), current(m + 1);

    for (int j = 0; j <= m; ++j) {
        previous[j] = j;
    }

    for (int i = 1; i <= n; ++i) {
        current[0] = i;
        int rowMinimum = current[0];

        for (int j = 1; j <= m; ++j) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            current[j] = std::min({
                previous[j] + 1,      // deletion
                current[j - 1] + 1,   // insertion
                previous[j - 1] + cost // replacement
            });
            rowMinimum = std::min(rowMinimum, current[j]);
        }

        if (rowMinimum > cutoff) {
            return cutoff + 1;
        }

        previous.swap(current);
    }

    return previous[m];
}

std::string SpellCorrector::getSuggestion(const std::string& word, int maxDistance) const {
    if (dictionary.empty()) {
        return "";
    }

    std::string bestWord;
    int bestDistance = std::numeric_limits<int>::max();
    int bestFrequency = -1;

    for (const std::string& candidate : dictionary) {
        if (std::abs(static_cast<int>(candidate.size()) - static_cast<int>(word.size())) > maxDistance) {
            continue;
        }

        int distance = editDistance(word, candidate, maxDistance);
        if (distance > maxDistance) {
            continue;
        }

        int frequency = 0;
        auto freqIt = wordFrequencies.find(candidate);
        if (freqIt != wordFrequencies.end()) {
            frequency = freqIt->second;
        }

        if (distance < bestDistance ||
            (distance == bestDistance && frequency > bestFrequency) ||
            (distance == bestDistance && frequency == bestFrequency && candidate < bestWord)) {
            bestDistance = distance;
            bestFrequency = frequency;
            bestWord = candidate;
        }
    }

    return bestWord;
}
