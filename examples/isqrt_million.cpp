#ifndef CSARITHMETIC_STATIC
#define CSARITHMETIC_STATIC
#endif
#include "csArithmetic.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>

int main()
{
    using namespace CSARITHMETIC;
    csInteger number = csPow10(999999);
    auto start = std::chrono::steady_clock::now();
    csInteger root = csIntegerSquareRoot(number);
    auto stop = std::chrono::steady_clock::now();
    double seconds = std::chrono::duration<double>(stop - start).count();
    char* text = root.toDecimal();
    std::printf("root digits %zu\nseconds %.3f\n", std::strlen(text), seconds);
    std::cout << "root begins " << text[0] << text[1] << text[2] << "\n";
    free(text);
}
