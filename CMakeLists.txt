cmake_minimum_required(VERSION 3.2)
project(cclox)

set(CMAKE_CXX_STANDARD 17)

set(SOURCES
    main.cpp

    src/tokens.cpp
    src/scanner.cpp
    src/lox.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
