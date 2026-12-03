cmake_minimum_required(VERSION 3.16)
project(MiniCTViewer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt" "/usr/local/opt/qt")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(DCMTK QUIET)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/CTGraphicsView.cpp
    src/DicomLoader.cpp
)

set(HEADERS
    include/MainWindow.h
    include/CTGraphicsView.h
    include/DicomLoader.h
)

qt_add_executable(MiniCTViewer
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(MiniCTViewer PRIVATE include)
target_link_libraries(MiniCTViewer PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

if(DCMTK_FOUND)
    message(STATUS "DCMTK found! Enabling native DICOM (.dcm) support.")
    target_compile_definitions(MiniCTViewer PRIVATE HAS_DCMTK)
    target_include_directories(MiniCTViewer PRIVATE ${DCMTK_INCLUDE_DIRS} "/opt/homebrew/include" "/usr/local/include")
    target_link_directories(MiniCTViewer PRIVATE "/opt/homebrew/lib" "/usr/local/lib")
    target_link_libraries(MiniCTViewer PRIVATE ${DCMTK_LIBRARIES})
else()
    message(STATUS "DCMTK not found. Building with standard image stack support.")
endif()
