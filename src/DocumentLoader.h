#ifndef DOCUMENT_LOADER_H
#define DOCUMENT_LOADER_H

#include <string>
#include <vector>

struct Document {
    int id{};
    std::string path;
    std::string name;
    std::string content;
};

class DocumentLoader {
public:
    std::vector<Document> loadDocumentsFromFolder(const std::string& folderPath) const;
};

#endif
