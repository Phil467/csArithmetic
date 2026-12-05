# csArithmetic

[![build](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml/badge.svg)](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml)

Exact integers, rationals, reals and complex numbers, written as a formula.

```cpp
a = (b * c + d) / e - f;
```

The same line works for `csInteger`, `csRational`, `csReal` and `csComplex`. The fast algorithms (Karatsuba, Toom-3, a modular Fourier product, Newton division) sit under the operators.

The edition to use is [opt/csArithmeticOpt-13](opt/csArithmeticOpt-13). Elementary functions on the reals and the complexes are in [csMath](https://github.com/Phil467/csMath).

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

## Square root

The floor of the square root of `10^999999`, an integer of one million digits, takes 0.44 s on x86_64. The root has 500,000 digits. [`examples/isqrt_million.cpp`](examples/isqrt_million.cpp) prints the time measured on the machine that runs it. The arithmetic stays inline in the header.

```text
g++ -std=c++17 -O2 -DNDEBUG -Iopt/csArithmeticOpt-13 examples/isqrt_million.cpp opt/csArithmeticOpt-13/build/linux/libcsArithmeticOpt13.a
```

## Build

CMake, from the repository root:

```text
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/formula
```

The prebuilt archives are static libraries. `CSARITHMETIC_STATIC` is defined in the example before the header.

Linux, x86_64, g++:

```text
g++ -std=c++17 -O2 -DNDEBUG -Iopt/csArithmeticOpt-13 examples/formula.cpp opt/csArithmeticOpt-13/build/linux/libcsArithmeticOpt13.a
```

Windows, MinGW UCRT64, from the same place, with `build/windows/libcsArithmeticOpt13.a`.

Android arm64, API 21: [opt/csArithmeticOpt-13/build/android/CXXDROID.md](opt/csArithmeticOpt-13/build/android/CXXDROID.md).

To rebuild the archive from the edition directory `opt/csArithmeticOpt-13`:

```text
g++ -std=c++17 -O2 -DNDEBUG -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -c csArithmeticOpt13.cpp -o csArithmeticOpt13.o
ar rcs libcsArithmeticOpt13.a csArithmeticOpt13.o
```

## Layout

| Path | What it is |
|---|---|
| [opt/csArithmeticOpt-13](opt/csArithmeticOpt-13) | Current edition: headers, source, prebuilt libraries |
| [opt/docs/csArithmeticOpt_API.md](opt/docs/csArithmeticOpt_API.md) | API reference |
| [opt/previous](opt/previous) | Earlier editions, kept under their original names |
| [examples/formula.cpp](examples/formula.cpp) | The example above |
| [examples/isqrt_million.cpp](examples/isqrt_million.cpp) | Square root of a million-digit integer |
| [CMakeLists.txt](CMakeLists.txt) | Static library and the two examples |
| [base](base) | Educational edition: reals and rationals stored as digit strings |

A later edition is added under its own name, and edition 13 moves into `opt/previous`. The notes for each edition are in its `VERSION.md`. The longer introduction is [opt/README.md](opt/README.md).

## License

[MIT](LICENSE). Copyright Philippe Levang Azeufack.

A program that uses the library may stay closed. Keep this copyright notice and the MIT text with the library.

## À propos

L’édition à utiliser est [opt/csArithmeticOpt-13](opt/csArithmeticOpt-13). Les précédentes sont dans [opt/previous](opt/previous). La version d’origine, pédagogique, est dans [base](base).
