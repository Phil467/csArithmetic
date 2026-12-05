#ifndef CSARITHMETIC_STATIC
#define CSARITHMETIC_STATIC
#endif
#include "csArithmetic.h"

using namespace CSARITHMETIC;

int main()
{
    csInteger b("24"), c("7"), d("5"), e("3"), f("1");
    csInteger a = (b * c + d) / e - f;
    a.print("a = ");
}
