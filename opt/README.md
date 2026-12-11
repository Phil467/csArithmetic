# csArithmeticOpt

Optimized editions of [csArithmetic](https://github.com/Phil467/csArithmetic). Exact integers, rationals, reals and complex numbers with arbitrary precision, written as the formula you mean. The size of a value follows the problem, and the same sources compile on a desktop and on a phone with an editor such as Cxxdroid.

## A calculation you can read

Many big-number libraries are organized around the speed of one primitive. You allocate a number, call a multiply, pass the buffer to an add, then to a divide, and you keep every temporary yourself. The formula that motivated the code is no longer on the page. What remains is a sequence of calls, scratch space and size arguments.

csArithmeticOpt keeps the formula. An integer, a rational, a real or a complex value is an object, and the usual operators apply to it. Parentheses do the grouping. The line

```cpp
a = (b * c + d) / e - f;
```

is the calculation. The product, the sum, the quotient and the difference stay visible, in that order, with the same parentheses you would use on paper. `&`, `|`, `^`, `~`, `<<` and `>>` are there as well: they use the two's complement of the integer value, on each part of a complex number. The same shape works for `csInteger`, `csRational`, `csReal` and, in the latest edition, `csComplex`. Where the type allows it, a machine integer or a `double` can stand in one of the places. When you want to update a value without naming a new one, the in-place forms `+=`, `-=`, `*=` and `/=` are there. Absolute value, integer part, integer power and powers of ten use the same names on every numeric type. Digit count and scientific printing do too, where one decimal text describes the value. Mantissa and precision operations stay on the reals.

That is the point of the library. The later editions carry the arithmetic under those operators: base 10^9, Karatsuba, recursive division, base 2^32, Toom-3, a Fourier product, Newton division for very large quotients. Calling code does not switch algorithms, and it does not thread a carry by hand. You pick an edition, you write the expression, and that edition does the rest.

## What this chooses, and what it leaves aside

A library built only for the fastest primitive is the right tool when the formula is fixed and the numbers are enormous: you drop to limbs, windows and scratch buffers, and you accept that the program no longer looks like the mathematics. It is a poor way to try a formula, change a sign, or read the program again six months later.

csArithmeticOpt takes the other side of that trade. The operators allocate and release what the expression needs. The public surface stays a value you can print, compare and combine. The precision of a real is a property of that value, and of the library default, not an extra argument on every operator.

Clarity here is not a lack of structure. It means the structure you see is the structure of the calculation.

## Editions

The edition to use is [csArithmeticOpt-16](csArithmeticOpt-16), next to this file. Earlier editions, including edition 15, keep their original names in [previous](previous). GitHub lists folders alphabetically, so those names are not a chronology. This table is.

| Folder | What changes |
|---|---|
| [csArithmeticOpt-16](csArithmeticOpt-16) | Newton division falls back when a block correction would itself be a Newton division. Same public types as edition 15 |
| [previous/csArithmeticOpt-15](previous/csArithmeticOpt-15) | Floating-point Fourier product above 1 024 limbs, checked against an integer and otherwise computed by the modular transform. AVX2 and FMA butterflies when the compiler enables them. Casts between the numeric types |
| [previous/csArithmeticOpt-13](previous/csArithmeticOpt-13) | `csComplex` and `csComplex_q`, modular Fourier product, prebuilt libraries |
| [previous/csArithmeticOpt-12](previous/csArithmeticOpt-12) | `csInteger` |
| [previous/csArithmeticOpt-11](previous/csArithmeticOpt-11) | Names: `csRational`, `csReal` |
| [previous/csArithmeticOpt-10](previous/csArithmeticOpt-10) | Modular Fourier multiplication, Newton division at large sizes |
| [previous/csArithmeticOpt-9](previous/csArithmeticOpt-9) | Limbs in base 2^32, Toom-3 |
| [previous/csArithmeticOpt-8](previous/csArithmeticOpt-8) | Recursive division |
| [previous/csArithmeticOpt-7](previous/csArithmeticOpt-7) | Karatsuba |
| [previous/csArithmeticOpt-6](previous/csArithmeticOpt-6) | Base 10^19, not carried forward |
| [previous/csArithmeticOpt-5](previous/csArithmeticOpt-5) | Limbs in base 10^9 |
| [previous/csArithmeticOpt-4](previous/csArithmeticOpt-4) … [previous/csArithmeticOpt-2](previous/csArithmeticOpt-2) | Tables, stack temporaries, pointer walks |
| [previous/csArithmeticOpt](previous/csArithmeticOpt) | Forced inlining of the digit operations, still in base 10 |

Each folder has a `VERSION.md` describing what that edition changes. For new work, use edition 16. Edition 15 and the earlier editions stay so a result can be tied to the code that produced it.

A later edition is added under its own name. The folders already in `previous` keep their names.

Edition 16 ships compiled static libraries in `csArithmeticOpt-16/build/`: Linux x86_64, Windows (MinGW, UCRT64) and Android arm64, for [Cxxdroid](csArithmeticOpt-16/build/android/CXXDROID.md). Edition 15 keeps its own archives in `previous/csArithmeticOpt-15/build/`.

## Not in these editions

Personal experiments on roots are not part of this publication. The arithmetic, the rational and real types, and the complex numbers remain.

The complex modulus is an integer square root. The known bits double at each step, and each step divides only a slice of the number.

## Using edition 16

The static library is linked with `CSARITHMETIC_STATIC` defined before the header, so the declarations are not imported from a DLL.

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

The same expression with rationals stays exact. With reals, the default precision applies to the quotient.

```cpp
csRational b(2, 1), c(3, 1), d(1, 1), e(5, 1), f(1, 7);
csRational a = (b * c + d) / e - f;
```

## Documentation

The API reference is [docs/csArithmeticOpt_API.md](docs/csArithmeticOpt_API.md). It is the page to open for the types, the operators and the functions.

## License

MIT, the same license as csArithmetic. Copyright Philippe Levang Azeufack.

A program that uses the library may stay closed. The obligation is to keep this copyright notice and the MIT text with the library.

## À propos

csArithmeticOpt reprend csArithmetic en gardant la formule visible. Là où d'autres bibliothèques enchaînent des appels et des tampons, celle-ci accepte

```cpp
a = (b * c + d) / e - f;
```

pour un entier, un rationnel, un réel ou un complexe. La valeur absolue, la partie entière, la puissance entière et les puissances de dix portent le même nom sur chaque type. Karatsuba, Toom-3, la transformée de Fourier et la division de Newton sont sous les opérateurs. Le détail de chaque édition est dans son `VERSION.md`. L'édition à utiliser est [csArithmeticOpt-16](csArithmeticOpt-16). Les éditions précédentes, dont l'édition 15, sont dans [previous](previous), sous leur nom d'origine.
