# csArithmetic

[![build](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml/badge.svg)](https://github.com/Phil467/csArithmetic/actions/workflows/build.yml)

Exact integers, rationals, reals and complex numbers with arbitrary precision in C++.

Large numbers stay manageable when the program still reads as the mathematics. You write a formula, and the library evaluates it for an integer, a rational, a real or a complex number whose size follows the problem, from a few digits to a million. The operators on the page are the ones you would use for an ordinary value.

This is a practical tool for fundamental mathematics and for optimization. Two methods for the same problem can be written next to each other, each in the form of the method. You compare them on values as wide as the question requires, and the source stays readable when you return to it. The trial is about which method works, and the width of the arithmetic follows the trial.

The same library runs on a desktop and on a phone. With an editor such as [Cxxdroid](opt/csArithmeticOpt-16/build/android/CXXDROID.md), the Android archive and the headers are enough to compile a trial on the device.

A number in a chosen shape is direct to create and to inspect. A decimal text is a constructor. `csPow10` builds a power of ten. `random` fills an integer, a rational, a real or a complex value with a given number of digits, a range of digits, a sign and an exponent, or draws a value between two bounds. A real can repeat its mantissa, a section of that mantissa, or a slice of it, which writes a periodic expansion in the constructor. `print` shows the digits, and `printScientific` shows the value with an exponent.

```cpp
a = (b * c + d) / e - f;
```

The same line works for `csInteger`, `csRational`, `csReal` and `csComplex`. So do the bitwise operators `&`, `|`, `^`, `~`, `<<` and `>>`: they use the two's complement of the integer value. A rational or a real drops its fraction toward zero. A complex value applies the operator to each part. A left shift multiplies by a power of two, and a right shift rounds toward minus infinity. Absolute value, integer part, integer power and powers of ten use the same names on every numeric type. Digit count and scientific printing do too, where one decimal text describes the value. Mantissa and precision operations stay on the reals. Under the arithmetic operators sit Karatsuba, Toom-3, a Fourier product, recursive division, and Newton division for very large quotients. Newton division falls back to the recursive division when a block correction would itself be a Newton division. The Fourier product tries a floating-point transform, checks that every coefficient rounded to an integer, and otherwise uses the modular transform. Calling code does not choose the algorithm.

The edition to use is [opt/csArithmeticOpt-16](opt/csArithmeticOpt-16). Earlier editions, including edition 15, keep their original names in [opt/previous](opt/previous). An integer, a rational, a real, a complex and a rational complex convert to one another. Elementary functions on all of them are in [csMath](https://github.com/Phil467/csMath), which builds against edition 16.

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
g++ -std=c++17 -O2 -DNDEBUG -mavx2 -mfma -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -Iopt/csArithmeticOpt-16 examples/formula.cpp opt/csArithmeticOpt-16/csArithmeticOpt16.cpp
```

Windows, MinGW UCRT64, links `opt/csArithmeticOpt-16/build/windows/libcsArithmeticOpt16.a`. Android arm64, API 21: [opt/csArithmeticOpt-16/build/android/CXXDROID.md](opt/csArithmeticOpt-16/build/android/CXXDROID.md).

To rebuild the archive from `opt/csArithmeticOpt-16`:

```text
g++ -std=c++17 -O2 -DNDEBUG -mavx2 -mfma -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -c csArithmeticOpt16.cpp -o csArithmeticOpt16.o
ar rcs libcsArithmeticOpt16.a csArithmeticOpt16.o
```

## Layout

| Path | What it is |
|---|---|
| [opt/csArithmeticOpt-16](opt/csArithmeticOpt-16) | Current edition: headers, source, Linux, Windows and Android libraries |
| [opt/docs/csArithmeticOpt_API.md](opt/docs/csArithmeticOpt_API.md) | API reference |
| [opt/previous](opt/previous) | Earlier editions, including edition 15, kept under their original names |
| [examples/formula.cpp](examples/formula.cpp) | The example above |
| [examples/isqrt_million.cpp](examples/isqrt_million.cpp) | Floor square root of a million-digit integer |
| [CMakeLists.txt](CMakeLists.txt) | Static library and the two examples |
| [base](base) | Educational edition: reals and rationals stored as digit strings |

The notes for each edition are in its `VERSION.md`. The longer introduction is [opt/README.md](opt/README.md).

## License

[MIT](LICENSE). Copyright Philippe Levang Azeufack.

A program that uses the library may stay closed. Keep this copyright notice and the MIT text with the library.

## À propos

csArithmetic calcule sur des entiers, des rationnels, des réels et des complexes de précision arbitraire, avec la formule écrite telle quelle. La taille du nombre suit le problème, de quelques chiffres à un million, et les opérateurs restent ceux d’un calcul ordinaire.

Elle sert la recherche en mathématiques et en optimisation. Deux méthodes de résolution se comparent côte à côte, sur des valeurs aussi larges que la question l’exige, dans un code qui se relit. L’essai porte sur la méthode, et la largeur du calcul suit l’essai.

La bibliothèque se compile sur un ordinateur et sur un téléphone, avec un éditeur tel que [Cxxdroid](opt/csArithmeticOpt-16/build/android/CXXDROID.md).

Les opérateurs `&`, `|`, `^`, `~`, `<<` et `>>` agissent sur le complément à deux de la valeur entière. Un rationnel ou un réel abandonne sa fraction vers zéro. Un complexe applique l’opérateur à chaque partie. Un décalage à gauche multiplie par une puissance de deux, un décalage à droite arrondit vers moins l’infini. La valeur absolue, la partie entière, la puissance entière et les puissances de dix portent le même nom sur chaque type. Le nombre de chiffres et l’affichage scientifique aussi, là où un seul texte décimal décrit la valeur. Les opérations de mantisse et de précision restent sur les réels.

Un nombre d’une forme précise se construit directement. Un texte décimal est un constructeur. `csPow10` fabrique une puissance de dix. `random` tire un entier, un rationnel, un réel ou un complexe avec un nombre de chiffres, une plage de chiffres, un signe et un exposant, ou une valeur entre deux bornes. Un réel peut répéter sa mantisse, une section ou une tranche, ce qui écrit un développement périodique. `print` et `printScientific` affichent le résultat.

L’édition à utiliser est [opt/csArithmeticOpt-16](opt/csArithmeticOpt-16). Les éditions antérieures, dont l’édition 15, sont dans [opt/previous](opt/previous). La version d’origine, pédagogique, est dans [base](base). Les fonctions élémentaires sont dans [csMath](https://github.com/Phil467/csMath).
