#pragma once
#include <string>

using namespace std;

class XmlUtils {
public:
    static string readFileToString(const string& filePath);
    static string readFileToStringChunked(const string& filePath, size_t chunkSize = 8192);
};
