cmake_minimum_required(VERSION 3.16)
project(csArithmetic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CSARITHMETIC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/opt/csArithmeticOpt-16)

add_library(csArithmeticOpt16 STATIC ${CSARITHMETIC_DIR}/csArithmeticOpt16.cpp)
target_include_directories(csArithmeticOpt16 PUBLIC ${CSARITHMETIC_DIR})
target_compile_definitions(csArithmeticOpt16
    PUBLIC CSARITHMETIC_STATIC
    PRIVATE CS_STATIC_LIB)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    target_compile_options(csArithmeticOpt16 PRIVATE -mavx2 -mfma)
  endif()
endif()

add_executable(formula examples/formula.cpp)
target_link_libraries(formula PRIVATE csArithmeticOpt16)

add_executable(isqrt_million examples/isqrt_million.cpp)
target_link_libraries(isqrt_million PRIVATE csArithmeticOpt16)
