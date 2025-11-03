cmake_minimum_required(VERSION 3.16)
project(cchttp LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp)

add_library(cchttp STATIC ${SRC})
target_include_directories(cchttp 
  PRIVATE ${PROJECT_SOURCE_DIR}/include/internal
  PUBLIC ${PROJECT_SOURCE_DIR}/include/interface
)

# build example
add_executable(example examples/main.cpp)
target_link_libraries(
  example
  cchttp
)
target_include_directories(example PRIVATE ${PROJECT_SOURCE_DIR}/include/interface)
