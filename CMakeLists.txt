cmake_minimum_required(VERSION 3.10)
project(XmlToJsonConverter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(xml_to_json
    main.cpp
    src/XmlToJsonConverter.cpp
    src/XmlUtils.cpp
)

# ✅ TinyXML2
find_package(tinyxml2 REQUIRED)
target_link_libraries(xml_to_json tinyxml2::tinyxml2)

# ✅ nlohmann/json
find_package(nlohmann_json REQUIRED)
target_link_libraries(xml_to_json nlohmann_json::nlohmann_json)
