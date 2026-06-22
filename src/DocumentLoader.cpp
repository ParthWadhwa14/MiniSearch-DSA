#include "DocumentLoader.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace fs = std::filesystem;

std::vector<Document> DocumentLoader::loadDocumentsFromFolder(const std::string& folderPath) const {
    if (!fs::exists(folderPath)) {
        throw std::runtime_error("Folder does not exist: " + folderPath);
    }

    std::vector<fs::path> txtFiles;

    for (const auto& entry : fs::recursive_directory_iterator(folderPath)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            txtFiles.push_back(entry.path());
        }
    }

    std::sort(txtFiles.begin(), txtFiles.end());

    std::vector<Document> documents;
    int id = 0;

    for (const auto& path : txtFiles) {
        std::ifstream file(path);
        if (!file) {
            continue;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        Document doc;
        doc.id = id++;
        doc.path = path.string();
        doc.name = path.filename().string();
        doc.content = buffer.str();
        documents.push_back(doc);
    }

    return documents;
}
