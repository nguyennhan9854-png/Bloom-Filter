cmake_minimum_required(VERSION 3.10)
project(BloomFilter CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Shared library code used by both programs.
add_library(bloom_core
    src/BloomFilter.cpp
    src/HashFunctions.cpp
    src/DataGenerator.cpp
    src/ExperimentStats.cpp
    src/Experiment.cpp
    src/RealDataset.cpp
)
target_include_directories(bloom_core PUBLIC include)

add_executable(bloom_demo src/main.cpp)
target_link_libraries(bloom_demo PRIVATE bloom_core)

add_executable(bloom_tests tests/test_bloom.cpp)
target_link_libraries(bloom_tests PRIVATE bloom_core)
# Lets T77-T79 find data/real/words_alpha.txt when CTest runs from the build folder.
target_compile_definitions(bloom_tests PRIVATE BLOOM_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

# Week 1.1 diagnostic tool (hash quality). Not the Week 2 benchmark.
add_executable(bloom_diagnostic tools/hash_diagnostic.cpp)
target_link_libraries(bloom_diagnostic PRIVATE bloom_core)

# Week 2 experiment runner: 50,000 + 50,000 suite, hash comparison and timing.
add_executable(bloom_week2 tools/week2_experiments.cpp)
target_link_libraries(bloom_week2 PRIVATE bloom_core)

# Week 3 experiment runner: the same suite on a real word list (data/real).
add_executable(bloom_week3 tools/week3_experiments.cpp)
target_link_libraries(bloom_week3 PRIVATE bloom_core)

enable_testing()
add_test(NAME bloom_tests COMMAND bloom_tests)
