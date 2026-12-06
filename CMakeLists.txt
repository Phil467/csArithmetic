cmake_minimum_required(VERSION 3.16)
project(csArithmetic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CSARITHMETIC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/opt/csArithmeticOpt-15)

add_library(csArithmeticOpt15 STATIC ${CSARITHMETIC_DIR}/csArithmeticOpt15.cpp)
target_include_directories(csArithmeticOpt15 PUBLIC ${CSARITHMETIC_DIR})
target_compile_definitions(csArithmeticOpt15
    PUBLIC CSARITHMETIC_STATIC
    PRIVATE CS_STATIC_LIB)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    target_compile_options(csArithmeticOpt15 PRIVATE -mavx2 -mfma)
  endif()
endif()

add_executable(formula examples/formula.cpp)
target_link_libraries(formula PRIVATE csArithmeticOpt15)

add_executable(isqrt_million examples/isqrt_million.cpp)
target_link_libraries(isqrt_million PRIVATE csArithmeticOpt15)
