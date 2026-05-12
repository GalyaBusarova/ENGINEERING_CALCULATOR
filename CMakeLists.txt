cmake_minimum_required(VERSION 3.10)
project(EngineeringCalculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/token.cpp
    src/lexer.cpp
    src/parser.cpp
    src/calculator.cpp
    src/calculator_exception.cpp
)

add_executable(engineering_calculator
    src/main.cpp
    ${SOURCES}
)

add_executable(run_tests
    tests/test_calculator.cpp
    ${SOURCES}
)
