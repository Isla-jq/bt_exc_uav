cmake_minimum_required(VERSION 3.8)

project(main)

set(CMAKE_CXX_STANDARD 20)

add_library(bsp INTERFACE)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0 -g")
set(CMAKE_BUILD_TYPE Debug)

set(BTCPP_SHARED_LIBS OFF)
set(BTCPP_BUILD_TOOLS OFF)
set(BTCPP_EXAMPLES OFF)
set(BUILD_TESTING OFF)
set(BTCPP_GROOT_INTERFACE OFF)
set(BTCPP_SQLITE_LOGGING OFF)
set(USE_V3_COMPATIBLE_NAMES FALSE)
add_subdirectory(ThirdParty/BehaviorTree)

find_package(PahoMqttCpp REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(main
    ${PROJECT_SOURCE_DIR}/src/main.cpp
    ${PROJECT_SOURCE_DIR}/src/mqtt_base.cpp
    ${PROJECT_SOURCE_DIR}/src/uav_base_bt.cpp)

add_executable(test
    ${PROJECT_SOURCE_DIR}/src/test.cpp
)

target_include_directories(bsp INTERFACE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/thirdparty/behaviortree-cpp/include)

target_link_libraries(main
    PahoMqttCpp::paho-mqttpp3
    nlohmann_json::nlohmann_json
    bsp
    behaviortree_cpp
)

target_link_libraries(test
    behaviortree_cpp
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/tree.xml
    DESTINATION ${CMAKE_CURRENT_BINARY_DIR})