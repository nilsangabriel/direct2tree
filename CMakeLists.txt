cmake_minimum_required(VERSION 3.23)
project(DIRECT2TREE
        VERSION 1.0.0
        LANGUAGES C
)
set(CMAKE_C_STANDARD 17)

add_executable(d2t)
target_sources(d2t
    PRIVATE
        main.c
)

add_library(direct2tree)
target_sources(direct2tree
    PRIVATE
        src/direct2tree.c

    PUBLIC
        FILE_SET headers
        TYPE HEADERS
        BASE_DIRS
            include
        FILES
        include/direct2tree.h
)

target_link_libraries(d2t
    PRIVATE
        direct2tree
)