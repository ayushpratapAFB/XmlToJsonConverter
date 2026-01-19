#include "XmlToJsonConverter.h"
#include "XmlUtils.h"
#include <tinyxml2.h>
#include <stdexcept>
#include <unordered_map>
#include <stack>
#include <fstream>
#include <sys/stat.h>

using namespace std;
using json = nlohmann::json;

size_t XmlToJsonConverter::getFileSize(const string& filePath) {
    struct stat stat_buf;
    int rc = stat(filePath.c_str(), &stat_buf);
    return rc == 0 ? stat_buf.st_size : 0;
}

json XmlToJsonConverter::convertXmlFileToJson(const string& xmlFilePath, size_t maxDepth) {
    size_t fileSize = getFileSize(xmlFilePath);
    
    // For large files, use LoadFile which is more memory efficient
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLError result;
    
    if (fileSize > LARGE_FILE_THRESHOLD) {
        result = doc.LoadFile(xmlFilePath.c_str());
    } else {
        string xmlContent = XmlUtils::readFileToString(xmlFilePath);
        result = doc.Parse(xmlContent.c_str());
    }

    if (result != tinyxml2::XML_SUCCESS) {
        throw runtime_error("XML parsing failed.");
    }

    const tinyxml2::XMLElement* root = doc.RootElement();
    if (!root) {
        throw runtime_error("XML has no root element.");
    }

    json output;
    output[root->Name()] = elementToJsonIterative(root, maxDepth);
    return output;
}

json XmlToJsonConverter::convertXmlStringToJson(const string& xmlContent, size_t maxDepth) {
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLError result = doc.Parse(xmlContent.c_str());

    if (result != tinyxml2::XML_SUCCESS) {
        throw runtime_error("XML parsing failed.");
    }

    const tinyxml2::XMLElement* root = doc.RootElement();
    if (!root) {
        throw runtime_error("XML has no root element.");
    }

    json output;
    output[root->Name()] = elementToJsonIterative(root, maxDepth);
    return output;
}

json XmlToJsonConverter::elementToJsonIterative(const tinyxml2::XMLElement* element, size_t maxDepth) {
    // Stack-based iterative approach to prevent stack overflow
    struct Frame {
        const tinyxml2::XMLElement* elem;
        json* target;
        size_t depth;
        bool processed;
    };

    stack<Frame> stack;
    json result;
    
    stack.push({element, &result, 0, false});

    while (!stack.empty()) {
        Frame& frame = stack.top();
        
        if (frame.depth > maxDepth) {
            throw runtime_error("Maximum depth exceeded. Possible infinite recursion or too deep XML structure.");
        }

        if (frame.processed) {
            stack.pop();
            continue;
        }

        frame.processed = true;
        json& obj = *frame.target;

        // ✅ 1) Convert attributes
        const tinyxml2::XMLAttribute* attr = frame.elem->FirstAttribute();
        while (attr) {
            obj["@" + string(attr->Name())] = attr->Value();
            attr = attr->Next();
        }

        // ✅ 2) Convert child elements
        unordered_map<string, vector<json>> childrenMap;

        const tinyxml2::XMLElement* child = frame.elem->FirstChildElement();
        while (child) {
            string tagName = child->Name();
            if (childrenMap.find(tagName) == childrenMap.end()) {
                childrenMap[tagName].reserve(4); // Reserve space to reduce allocations
            }
            
            json childJson;
            
            // Handle simple text-only children inline for efficiency
            if (!child->FirstChildElement() && !child->FirstAttribute()) {
                const char* text = child->GetText();
                if (text) {
                    childJson = string(text);
                } else {
                    childJson = json::object();
                }
            } else {
                // For complex children, process recursively
                childJson = elementToJsonIterative(child, maxDepth);
            }
            
            childrenMap[tagName].push_back(move(childJson));
            child = child->NextSiblingElement();
        }

        // ✅ 3) Store children properly
        for (auto& [tagName, values] : childrenMap) {
            if (values.size() == 1) {
                obj[tagName] = move(values[0]);
            } else {
                obj[tagName] = move(values);
            }
        }

        // ✅ 4) Handle text content
        const char* text = frame.elem->GetText();
        if (text) {
            string textValue = text;

            if (!childrenMap.empty() || frame.elem->FirstAttribute()) {
                obj["#text"] = move(textValue);
            } else {
                obj = move(textValue);
            }
        }
    }

    return result;
}
