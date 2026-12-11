# Version 16

Takes version 15. The public types stay as they are.

Newton division still corrects a block by one unit at a time. After two such steps the remainder is closed by one division of the gap. That gap stays under the Newton cutoff. A singular reciprocal, or a gap that would itself call Newton, falls back to the recursive division. A reciprocal step that misses its length is shifted back onto that length and the products are redone.

# Version 15

Takes version 13. The public types and the Newton square root stay as they are.

Above 1 024 limbs, the limb product tries a floating-point Fourier transform before the modular one. Each 32-bit limb is split into digits short enough that every convolution value is an integer below 2^53. The transform is a radix-2 complex FFT. When the compiler enables AVX2 and FMA, the butterflies run four values at a time. The twiddles of a length are computed once and kept. After the inverse transform, a coefficient that is not within 1/4 of an integer rejects the product, and the modular transform computes it instead.

Quotients whose divisor and length are both at least 100 000 limbs use Newton division. Below that, recursive division stays in place, and its products use this Fourier transform once they pass 1 024 limbs.

An integer, a rational, a real, a complex and a rational complex convert to one another. The conversion stays on the limbs. A cast toward an integer drops the fraction toward zero.

`&`, `|`, `^`, `~`, `<<` and `>>` use that integer value in two's complement. A rational or a real drops its fraction toward zero. A complex value applies the operator to each part. Left shift multiplies by a power of two. Right shift rounds toward minus infinity.

Absolute value, integer part, integer power and powers of ten use the same names on every numeric type. Digit count and scientific printing do too, where one decimal text describes the value. Mantissa and precision operations stay on the reals.

# Version 13

Reprend la version 12. Les algorithmes des entiers, des rationnels et des réels ne changent pas.

## Complexe

`csComplex` est un nombre a + bi. Les deux parties sont des `csReal`, accessibles par `real` et `imag`. Les opérations `+`, `-`, `*`, `/` existent sous la forme d'une expression et sous la forme en place `+=`, `-=`, `*=`, `/=`, y compris avec un réel, un entier ou un double. `conjugate` retourne a - bi, `norm` le carré du module, `abs` le module par la racine décimale, `power` une puissance entière, `reciprocal` l'inverse. `0^0` vaut 1. La division par zéro donne zéro.

Le signe n'est pas porté par le complexe. Il se lit sur chaque partie, avec `negativeSign` et `isNegative`.

`csComplex_q` est le même nombre, avec deux parties `csRational`. Les sommes, produits, quotients et puissances entières restent exacts. `norm` est le carré du module, encore rationnel. `abs` convertit ce carré en réel pour en prendre la racine.

# Version 12

Reprend la version 11. Les algorithmes et les seuils ne changent pas.

## Entier exact

`csInteger` est l'ensemble des entiers. Tant que la valeur tient dans 64 bits, elle reste dans un mot. Jusqu'à 32 limbs, elle reste dans l'objet. Au-delà, elle passe sur le tas. La division donne le quotient tronqué vers zéro, et le reste a le signe du dividende. `toRational` produit un rationnel de dénominateur 1.

## Noms

Les méthodes dont le nom ne disait pas l'opération ont été renommées. Celles qui le disaient déjà restent en place : `isZero`, `copy`, `print`, `clear`, `reduce`, `abs`, `setPrecision`, `integer`, `integerQuotient`.

Les textes décimaux suivent le même verbe : `addDecimal`, `subtractDecimal`, `multiplyDecimal`, `divideDecimal`, `divideWithFraction`, `remainderDecimal`. Les fonctions de racines et d'essais personnels, `csSqrt`, `NRSqrt`, `nsr`, `aplr`, `findGcd`, gardent leur nom.

Les anciens noms restent appelables et sont marqués `[[deprecated]]`. L'avertissement est émis à la compilation. L'appel est recopié sur le nouveau nom, sans coût supplémentaire.

`negativeSign`, sur l'entier, le rationnel et le réel, lit le drapeau stocké. `isNegative` n'est vrai que si ce drapeau est allumé et la valeur n'est pas nulle.

# Version 11

Reprend la version 10 sans changer les algorithmes ni les seuils.

## Noms

Les types `csQNUMBER` et `csRNUMBER` deviennent `csRational` et `csReal`.
Les fonctions et les variables du moteur commencent par `cs`.
Celles des rationnels se terminent par `_q`, celles des réels par `_r`.
Les fichiers du moteur suivent la même règle : `csBase_q.inl`, `csFft_q.inl`, `csNewton_q.inl`, `csMethods_q.inl`, `csMethods_r.inl`.

Chaque fonction porte un commentaire `@brief`, `@param` et `@return`, sur le modèle de csParallelTask, pour la documentation automatique.
`csAddShifted` et l'enregistrement de mantisse qui n'avait aucun appel ont été retirés.


# Version 10

Construite à partir de la version 9 (base 2³², Karatsuba, Toom-3 au-dessus de 4 096 limbs, division récursive).

## Changements

La multiplication des grands entiers passe par une transformée de Fourier modulaire. Chaque limb de 32 bits est coupé en deux chiffres de 16 bits. Le produit de convolution tient dans un seul module (`2^28 * 8589934597 + 1`), puis la retenue reconstitue la base 2³². Le seuil est 1 024 limbs, environ 10 000 chiffres. En dessous, Karatsuba ou Toom-3 restent en place. Les rationnels et les réels appellent le même produit de limbs.

La division de Newton est dans le moteur : réciproque exact de `2^(2n) / v`, puis quotient par blocs, avec une correction de quelques unités. Elle est plus lente que la division récursive jusqu'à au moins 256 000 chiffres, parce que ses produits intermédiaires et ses décalages coûtent plus que le gain. Elle ne s'enclenche donc qu'à partir de 100 000 limbs, environ un million de chiffres, pour le diviseur et pour le quotient. En dessous, la division récursive reste en place et profite des produits de Fourier dès que ses multiplications dépassent le seuil.

## Performances

Produit de deux entiers de même taille, puis division d'un entier deux fois plus long par un entier de cette taille. Échauffement exclu.

| chiffres | produit v9 | produit v10 | division v9 | division v10 |
|---:|---:|---:|---:|---:|
| 8 000 | 0,29 ms | 0,53 ms | 1,24 ms | 2,03 ms |
| 32 000 | 2,91 ms | 2,17 ms | 10,7 ms | 13,5 ms |
| 64 000 | 12,0 ms | 4,71 ms | 31,8 ms | 33,9 ms |
| 128 000 | 28,0 ms | 9,93 ms | 100 ms | 79,5 ms |
| 256 000 | — | — | 254 ms | 231 ms |

À 8 000 chiffres les deux opérandes sont sous le seuil de Fourier. À partir de 32 000 chiffres le produit est plus court, et l'écart grandit : à 128 000 chiffres il est environ 2,8 fois plus court. La division récursive suit à partir de 128 000 chiffres.
