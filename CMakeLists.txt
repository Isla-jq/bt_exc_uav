cmake_minimum_required(VERSION 3.8)

project(main)

add_library(bsp INTERFACE)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0 -g")
set(CMAKE_BUILD_TYPE Debug)
# add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
# add_link_options(-fsanitize=address)


find_package(PahoMqttCpp REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(main src/main.cpp)

target_include_directories(bsp INTERFACE
    ${PROJECT_SOURCE_DIR}/include)

target_sources(bsp INTERFACE
    ${PROJECT_SOURCE_DIR}/src/mqtt_base.cpp)

target_link_libraries(main
    PahoMqttCpp::paho-mqttpp3
    nlohmann_json::nlohmann_json
    bsp
    )