cmake_minimum_required(VERSION 3.16)
project(openblaster CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Qml)
find_package(json-c CONFIG)
find_package(hidapi CONFIG)

set(SRC_FILES 
    ${PROJECT_SOURCE_DIR}/src/main.cpp
    ${PROJECT_SOURCE_DIR}/src/eq_control.cpp
    ${PROJECT_SOURCE_DIR}/src/globals.cpp
    ${PROJECT_SOURCE_DIR}/src/led_control.cpp
    ${PROJECT_SOURCE_DIR}/src/led_control_qt.cpp
    ${PROJECT_SOURCE_DIR}/include/led_control_qt.h
    ${PROJECT_SOURCE_DIR}/src/parse_eq_preset.cpp
    ${PROJECT_SOURCE_DIR}/src/raw_cmd.cpp
    ${PROJECT_SOURCE_DIR}/src/usb_control.cpp
)

qt6_add_resources(QRC_SOURCES src/UI/qml.qrc)

add_executable(openblaster ${SRC_FILES} ${QRC_SOURCES})

target_link_libraries(openblaster PUBLIC Qt6::Core Qt6::Widgets Qt6::Qml hidapi::hidapi json-c::json-c)
