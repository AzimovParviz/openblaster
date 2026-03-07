cmake_minimum_required(VERSION 3.16)
project(openblaster CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Qml)
find_package(json-c CONFIG)
find_package(hidapi CONFIG)

file(GLOB SRC_FILES ${PROJECT_SOURCE_DIR}/src/*.cpp)
file(GLOB QML_FILES ${PROJECT_SOURCE_DIR}/src/UI/*.qml)

qt6_add_resources(QRC_SOURCES src/UI/qml.qrc)

add_executable(openblaster ${SRC_FILES} ${QRC_SOURCES})

target_link_libraries(openblaster PUBLIC Qt6::Core Qt6::Widgets Qt6::Qml hidapi::hidapi json-c::json-c)
