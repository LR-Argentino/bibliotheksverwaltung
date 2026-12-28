cmake_minimum_required(VERSION 4.0)
project(bibliotheksverwaltung LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()


option(
        BIB_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF
)

if(BIB_ENABLE_SANITIZERS)
    add_compile_options(
            -fsanitize=address,undefined
            -fno-sanitize-recover=all
            -fno-omit-frame-pointer)
    add_link_options(
            -fsanitize=address,undefined
    )
endif()

option(BIB_ENABLE_COVERAGE "Enable Clang source-based code coverage" OFF)

if(BIB_ENABLE_COVERAGE)
    add_compile_options(-fprofile-instr-generate -fcoverage-mapping)
    add_link_options(-fprofile-instr-generate)
endif()

add_subdirectory(core)
add_subdirectory(app)
add_subdirectory(tests)
