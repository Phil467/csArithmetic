# csArithmetic

[![build](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml/badge.svg)](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml)

Exact integers, rationals, reals and complex numbers, written as a formula.

```cpp
a = (b * c + d) / e - f;
```

The same line works for `csInteger`, `csRational`, `csReal` and `csComplex`. Under the operators sit Karatsuba, Toom-3, a Fourier product, recursive division, and Newton division for very large quotients. The Fourier product tries a floating-point transform, checks that every coefficient rounded to an integer, and otherwise uses the modular transform. Calling code does not choose the algorithm.

The edition to use is [opt/csArithmeticOpt-15](opt/csArithmeticOpt-15). [Edition 13](opt/csArithmeticOpt-13) stays beside it, with the same public types and the modular Fourier product. Elementary functions on the reals and the complexes are in [csMath](https://github.com/Phil467/csMath), which builds against edition 13.

## Example

[`examples/formula.cpp`](examples/formula.cpp)

```cpp
#define CSARITHMETIC_STATIC
#include "csArithmetic.h"

using namespace CSARITHMETIC;

int main()
{
    csInteger b("24"), c("7"), d("5"), e("3"), f("1");
    csInteger a = (b * c + d) / e - f;
    a.print("a = ");
}
```

The header does not import `namespace std`.

## A large integer

[`examples/isqrt_million.cpp`](examples/isqrt_million.cpp) computes the floor square root of `10^999999`, an integer of one million digits, and prints how many digits the root has and how it begins. The arithmetic stays inline in the header.

## Build

CMake, from the repository root:

```text
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/formula
./build/isqrt_million
```

The build defines `CSARITHMETIC_STATIC`. On x86-64 the library is compiled with `-mavx2 -mfma`, so the Fourier butterflies handle four values at a time. Without those flags the same transform runs one value at a time.

Linux, x86_64, g++:

```text
g++ -std=c++17 -O2 -DNDEBUG -mavx2 -mfma -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -Iopt/csArithmeticOpt-15 examples/formula.cpp opt/csArithmeticOpt-15/csArithmeticOpt15.cpp
```

Windows, MinGW UCRT64, uses the same command from the repository root. The prebuilt Windows and Android archives shipped in the repository are those of edition 13: `opt/csArithmeticOpt-13/build/windows/` and [opt/csArithmeticOpt-13/build/android/CXXDROID.md](opt/csArithmeticOpt-13/build/android/CXXDROID.md).

To rebuild the archive from `opt/csArithmeticOpt-15`:

```text
g++ -std=c++17 -O2 -DNDEBUG -mavx2 -mfma -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -c csArithmeticOpt15.cpp -o csArithmeticOpt15.o
ar rcs libcsArithmeticOpt15.a csArithmeticOpt15.o
```

## Layout

| Path | What it is |
|---|---|
| [opt/csArithmeticOpt-15](opt/csArithmeticOpt-15) | Current edition: headers and source |
| [opt/csArithmeticOpt-13](opt/csArithmeticOpt-13) | Same public types, modular Fourier product, prebuilt Linux, Windows and Android libraries |
| [opt/docs/csArithmeticOpt_API.md](opt/docs/csArithmeticOpt_API.md) | API reference |
| [opt/previous](opt/previous) | Earlier editions, kept under their original names |
| [examples/formula.cpp](examples/formula.cpp) | The example above |
| [examples/isqrt_million.cpp](examples/isqrt_million.cpp) | Floor square root of a million-digit integer |
| [CMakeLists.txt](CMakeLists.txt) | Static library and the two examples |
| [base](base) | Educational edition: reals and rationals stored as digit strings |

The notes for each edition are in its `VERSION.md`. The longer introduction is [opt/README.md](opt/README.md).

## License

[MIT](LICENSE). Copyright Philippe Levang Azeufack.

A program that uses the library may stay closed. Keep this copyright notice and the MIT text with the library.

## À propos

L’édition à utiliser est [opt/csArithmeticOpt-15](opt/csArithmeticOpt-15). L’édition 13 reste à côté, avec les mêmes types publics. Les éditions plus anciennes sont dans [opt/previous](opt/previous). La version d’origine, pédagogique, est dans [base](base).
