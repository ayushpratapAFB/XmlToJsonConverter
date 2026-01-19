#include "XmlUtils.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

using namespace std;

string XmlUtils::readFileToString(const string& filePath) {
    ifstream file(filePath, ios::binary | ios::ate);
    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + filePath);
    }

    // Get file size and pre-allocate string for efficiency
    streamsize size = file.tellg();
    file.seekg(0, ios::beg);

    string buffer;
    buffer.resize(size);
    
    if (!file.read(&buffer[0], size)) {
        throw runtime_error("Failed to read file: " + filePath);
    }

    return buffer;
}

string XmlUtils::readFileToStringChunked(const string& filePath, size_t chunkSize) {
    ifstream file(filePath, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + filePath);
    }

    string result;
    vector<char> buffer(chunkSize);
    
    while (file.read(buffer.data(), chunkSize) || file.gcount() > 0) {
        result.append(buffer.data(), file.gcount());
    }

    return result;
}
