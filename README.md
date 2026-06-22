# MiniSearch: DSA-Based Search Engine

MiniSearch is a command-line search engine built from scratch using core Data Structures and Algorithms. It does not use a database, web framework, Elasticsearch, or external search library.

## Features

- Inverted-index-based keyword search
- TF-IDF style ranked search
- AND / OR multi-word query modes
- Trie-based autocomplete
- Dynamic-programming spell correction using Levenshtein distance
- Positional-index-based phrase search
- Index statistics and timing

## DSA Concepts Used

| Feature | DSA / Algorithm |
|---|---|
| Fast word lookup | Hash Map |
| Search index | Inverted Index |
| Phrase search | Positional Index + Binary Search |
| Autocomplete | Trie + DFS |
| Ranking | TF-IDF scoring + Sorting |
| Spell correction | Dynamic Programming |
| Tokenization | String Processing |

## Folder Structure

```text
MiniSearch/
├── docs/
│   ├── algorithms.txt
│   ├── graphs.txt
│   └── systems.txt
├── src/
│   ├── DocumentLoader.cpp
│   ├── DocumentLoader.h
│   ├── InvertedIndex.cpp
│   ├── InvertedIndex.h
│   ├── Posting.h
│   ├── SearchEngine.cpp
│   ├── SearchEngine.h
│   ├── SpellCorrector.cpp
│   ├── SpellCorrector.h
│   ├── TextProcessor.cpp
│   ├── TextProcessor.h
│   ├── Trie.cpp
│   ├── Trie.h
│   └── main.cpp
├── Makefile
└── README.md
```

## How to Compile

You need a C++17 compiler.

```bash
make
```

## How to Run

```bash
./minisearch
```

Then run:

```text
index docs/
search graph
search graph algorithm --and
search graph algorithm --or
phrase "binary search"
autocomplete alg
spellcorrect algoritm
stats
exit
```

## Example Session

```text
MiniSearch: DSA-based Search Engine
Type 'help' to see commands.

> index docs/
Indexed 3 documents in 0.0012 seconds.

> search graph algorithm --and
1. algorithms.txt | score: 3.91 | matches: 2 | path: docs/algorithms.txt
2. graphs.txt | score: 2.42 | matches: 2 | path: docs/graphs.txt

> autocomplete alg
algorithm
algorithms
algorithmic

> spellcorrect algoritm
Did you mean: algorithm?

> phrase "binary search"
1. algorithms.txt | score: 1.23 | matches: 1 | path: docs/algorithms.txt
```

## Resume Bullets

- Built a command-line search engine from scratch using inverted indexes, Trie, positional indexing, and dynamic programming.
- Implemented TF-IDF-style ranked retrieval, autocomplete, exact phrase search, and Levenshtein-distance spell correction.
- Reduced search from linear document scanning to hash-index-based lookup using custom indexing structures.

## Complexity Analysis

| Operation | Main Data Structure | Approximate Time Complexity |
|---|---|---|
| Indexing | Hash Map + Vector | O(total tokens) |
| Single-word search | Hash Map | O(1 + posting list size) |
| Multi-word search | Hash Map | O(sum of posting list sizes) |
| Phrase search | Positional Index | O(candidate positions × phrase length × log positions) |
| Autocomplete | Trie | O(prefix length + words under prefix) |
| Spell correction | DP | O(dictionary size × word length²) |
