#ifndef POSTING_H
#define POSTING_H

#include <vector>

struct Posting {
    int docId{};
    int frequency{};
    std::vector<int> positions;
};

struct SearchResult {
    int docId{};
    double score{};
    int matches{};
};

#endif
