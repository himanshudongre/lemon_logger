cmake_minimum_required(VERSION 3.14)
project(lemon_logger VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(LLF_ENABLE_LLM "Enable LLM integration features" OFF)
option(LLF_ENABLE_CRASH "Enable crash handling features (Linux/Posix only)" OFF)
option(LLF_BUILD_EXAMPLES "Build example applications" ON)
option(LLF_BUILD_TESTS "Build tests" ON)

# Dependencies
include(FetchContent)

# nlohmann_json for structured logging and bundle generation
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

# Library definition
add_library(llf_core 
    src/core/logger.cpp
    src/core/utils.cpp
    src/core/breadcrumbs.cpp
    src/core/llf_c.cpp
)

if(LLF_ENABLE_LLM)
    find_package(CURL REQUIRED)
    target_compile_definitions(llf_core PUBLIC LLF_ENABLE_LLM)
    target_link_libraries(llf_core PRIVATE CURL::libcurl)
endif()

if(LLF_ENABLE_CRASH)
    target_sources(llf_core PRIVATE src/crash/crash_handler_linux.cpp)
    target_compile_definitions(llf_core PUBLIC LLF_ENABLE_CRASH)
endif()

target_include_directories(llf_core PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(llf_core PUBLIC nlohmann_json::nlohmann_json)

# Compiler warnings
if(MSVC)
    target_compile_options(llf_core PRIVATE /W4)
else()
    target_compile_options(llf_core PRIVATE -Wall -Wextra -Wpedantic -Wno-gnu-zero-variadic-macro-arguments -Wno-variadic-macro-arguments-omitted)
endif()

# Threading support
find_package(Threads REQUIRED)
target_link_libraries(llf_core PUBLIC Threads::Threads)

# Subdirectories
if(LLF_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
add_subdirectory(apps)
add_subdirectory(tools/cli)

# Tests (using CTest)
if(LLF_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
