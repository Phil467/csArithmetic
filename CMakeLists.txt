cmake_minimum_required(VERSION 3.16)
project(csArithmetic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CSARITHMETIC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/opt/csArithmeticOpt-13)

add_library(csArithmeticOpt13 STATIC ${CSARITHMETIC_DIR}/csArithmeticOpt13.cpp)
target_include_directories(csArithmeticOpt13 PUBLIC ${CSARITHMETIC_DIR})
target_compile_definitions(csArithmeticOpt13
    PUBLIC CSARITHMETIC_STATIC
    PRIVATE CS_STATIC_LIB)

add_executable(formula examples/formula.cpp)
target_link_libraries(formula PRIVATE csArithmeticOpt13)

add_executable(isqrt_million examples/isqrt_million.cpp)
target_link_libraries(isqrt_million PRIVATE csArithmeticOpt13)
