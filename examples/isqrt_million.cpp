#ifndef CSARITHMETIC_STATIC
#define CSARITHMETIC_STATIC
#endif
#include "csArithmetic.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>

int main()
{
    using namespace CSARITHMETIC;
    csInteger root = csIntegerSquareRoot(csPow10(999999));
    char* text = root.toDecimal();
    std::printf("root digits %zu\n", std::strlen(text));
    std::cout << "root begins " << text[0] << text[1] << text[2] << "\n";
    free(text);
}
