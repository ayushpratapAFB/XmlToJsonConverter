#pragma once

#include <string>
#include <nlohmann/json.hpp>

using namespace std;

namespace tinyxml2 {
    class XMLElement;
}

class XmlToJsonConverter {
public:
    static constexpr size_t DEFAULT_MAX_DEPTH = 1000;
    static constexpr size_t LARGE_FILE_THRESHOLD = 10 * 1024 * 1024;

    static nlohmann::json convertXmlFileToJson(const string& xmlFilePath, size_t maxDepth = DEFAULT_MAX_DEPTH);
    static nlohmann::json convertXmlStringToJson(const string& xmlContent, size_t maxDepth = DEFAULT_MAX_DEPTH);

private:
    static nlohmann::json elementToJsonIterative(const tinyxml2::XMLElement* element, size_t maxDepth);
    static size_t getFileSize(const string& filePath);
};
