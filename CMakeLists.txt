cmake_minimum_required(VERSION 3.23)

## Programme name
project("Hft_trading_sim" LANGUAGES CXX)


if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(ENABLE_SANITIZERS "Build with ASan + UBSan" OFF)
if(ENABLE_SANITIZERS)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()


## Add library
add_library(parsing)
target_sources(parsing
    PRIVATE
        src/parser.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/itch/parser.hpp
) 
target_compile_options(parsing PRIVATE -Wall -Wextra -Wpedantic -Wconversion -g)

## Adding targets
add_executable(main)
target_sources(main 
    PRIVATE
        src/main.cpp
)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic -Wconversion -g)

## Linking library
target_link_libraries(main PRIVATE parsing)


