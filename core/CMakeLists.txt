add_library(bib_core
        STATIC
        src/Version.cpp
)

target_include_directories(bib_core
        PUBLIC
        include
)