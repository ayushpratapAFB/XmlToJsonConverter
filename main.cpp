#include <iostream>
#include "XmlToJsonConverter.h"

using namespace std;

int main() {
    try {
        // ✅ Read & convert XML file to JSON with scalable settings
        // Automatically uses streaming for large files (>10MB)
        // Max depth prevents stack overflow on deeply nested XML
        auto jsonOutput = XmlToJsonConverter::convertXmlFileToJson(
            "../input.xml", 
            XmlToJsonConverter::DEFAULT_MAX_DEPTH
        );

        // ✅ Pretty print JSON
        cout << jsonOutput.dump(4) << endl;
    }
    catch (const exception& ex) {
        cerr << "❌ Error: " << ex.what() << endl;
        return 1;
    }

    return 0;
}
