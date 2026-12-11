#pragma once

#if defined(CSARITHMETIC_STATIC)
  #define CSARITHMETIC_API
#elif defined _WIN32 || defined __CYGWIN__
  #ifdef BUILDING_CSARITHMETIC_DLL
    #define CSARITHMETIC_API __declspec(dllexport)
  #else
    #define CSARITHMETIC_API __declspec(dllimport)
  #endif
#else
  #ifdef BUILDING_CSARITHMETIC_DLL
    #define CSARITHMETIC_API __attribute__ ((visibility ("default")))
  #else
    #define CSARITHMETIC_API
  #endif
#endif

/* Applies to the definitions. Declarations without a body stay callable from a DLL. */
#define CS_FORCE_INLINE inline __attribute__((always_inline))
#define CS_INLINE inline
#ifndef CS_FORCEINLINE
#define CS_FORCEINLINE CS_FORCE_INLINE
#endif

#ifndef CSARITHMETIC_OPT15_H
#define CSARITHMETIC_OPT15_H

#include <iosfwd>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <stdexcept>
#include <new>
#include <vector>

namespace __mem_man
{
/**
 * @brief Allocates a memory block.
 * @param n Number of elements.
 * @return Result.
 */
template<class T> CS_FORCE_INLINE T* csAlloc(size_t n)
{
  T*t = (T*)malloc(n*sizeof(T));
  return t;
}

/**
 * @brief Allocates a memory block.
 * @param n Number of elements.
 * @param init Initial fill character.
 * @return Result.
 */
template<class T> CS_FORCE_INLINE T* csAlloc(size_t n, T init)
{
  T*t = (T*)malloc(n*sizeof(T));
  for(size_t i=0; i<n; i++)
  {
    t[i] = init;
  }
  return t;
}

/**
 * @brief Allocates a two-dimensional memory block.
 * @param n Number of elements.
 * @param init Initial fill character.
 * @return Result.
 */
template<class T> CS_FORCE_INLINE T* csAlloc2(size_t n, T init)
{
  T*t = (T*)malloc(n*sizeof(T));
  for(size_t i=0; i<n; i++)
  {
    t[i] = init;
  }
  return t;
}

/**
 * @brief Allocates a character array.
 * @param n Number of elements.
 * @param n1 Size of the second dimension.
 * @param init Initial fill character.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API csAllocCharPtr(size_t n, size_t n1, char init);
/**
 * @brief Allocates a character array.
 * @param n Number of elements.
 * @param init Initial fill character.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API csAllocCharPtr(size_t n, char init);

/**
 * @brief Reallocates a character string.
 * @param str Text to modify.
 * @param size Requested size.
 * @return Result.
 */
void CSARITHMETIC_API csReallocString(char** str, size_t size);
/**
 * @brief Reallocates a character string.
 * @param str Text to modify.
 * @param size Requested size.
 * @param newSize New size.
 * @param cFill Fill character.
 * @return Result.
 */
void CSARITHMETIC_API csReallocString(char** str, size_t size, size_t newSize, char cFill);

/**
 * @brief Copies a text into a new buffer.
 * @param cstr Source text.
 * @param size Requested size.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API newString(char*cstr, size_t size);
/**
 * @brief Copies a text into a new buffer.
 * @param cstr Source text.
 * @param size Requested size.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API newString(const char*cstr, size_t size);
/**
 * @brief Copies a text into a new buffer.
 * @param cstr Source text.
 * @param begin Start index, inclusive.
 * @param end End index, exclusive.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API newString(const char*cstr, size_t begin, size_t end);
/**
 * @brief Copies a text into a new buffer.
 * @param cstr Source text.
 * @return Resulting text. The caller frees the memory.
 */
char* CSARITHMETIC_API newString(const char*cstr);
/**
 * @brief Converts a signed integer to text.
 * @param nb Number of elements.
 * @param sz Receives the size of the produced text.
 * @return Resulting text. The caller frees the memory.
 */
char* intToString(int nb, size_t& sz);
/**
 * @brief Converts an unsigned integer to text.
 * @param nb Number of elements.
 * @param sz Receives the size of the produced text.
 * @return Resulting text. The caller frees the memory.
 */
char* uLongToString(size_t nb, size_t& sz);

};

namespace __ar_man
{
/**
 * @brief Shifts the digits of a text to the right.
 * @param nb Number of elements.
 * @param size Requested size.
 * @param nShift Number of shift positions.
 */
void shiftRight(char*& nb, size_t size, size_t nShift);
/**
 * @brief Returns a copy of the text shifted to the right.
 * @param nb Number of elements.
 * @param nbSize Size of the number.
 * @param nbCopySize Size of the copy.
 * @return Resulting text. The caller frees the memory.
 */
char* shiftRightCopy(char* nb, size_t nbSize, size_t nbCopySize);
/**
 * @brief Shifts the digits of a text to the left.
 * @param nb Number of elements.
 * @param size Requested size.
 * @param nShift Number of shift positions.
 */
void shiftLeft(char*& nb, size_t size, size_t nShift);
/**
 * @brief Copies a text while shifting it to the left.
 * @param nb Number of elements.
 * @param nbCopy Produced copy.
 * @param nbSize Size of the number.
 * @param nbCopyPos Write position in the copy.
 */
void shiftLeftCopy(char* nb, char*&nbCopy, size_t nbSize, size_t nbCopyPos);
/**
 * @brief Skips the leading zeros of a text.
 * @param a First operand.
 * @param aSize Number of digits of the first text.
 * @param skipLen Number of skipped zeros.
 */
void skipZeros(char* a, size_t aSize, size_t& skipLen);
/**
 * @brief Skips the leading zeros and measures the step.
 * @param a First operand.
 * @param aSize Number of digits of the first text.
 * @param skipLen Number of skipped zeros.
 * @param incr Step associated with the skipped zeros.
 */
void skipZeros2(char* a, size_t aSize, size_t& skipLen, size_t&incr);
/**
 * @brief Reports whether the first text is greater than the second.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 * @param ibegin Index of the first digit compared.
 * @return True when the condition holds.
 */
bool isaGreater(char* a,char* b,size_t opSize, size_t ibegin);
/**
 * @brief Reports whether the first text is greater than or equal to the second.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 * @param ibegin Index of the first digit compared.
 * @return True when the condition holds.
 */
bool isaGreaterEqual(char* a,char* b,size_t opSize, size_t ibegin);
/**
 * @brief Reports whether the first text is greater than the second, at different sizes.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param ibegin Index of the first digit compared.
 * @return True when the condition holds.
 */
bool isaGreater2(char* a,char* b,size_t aSize,size_t bSize, size_t ibegin);
/**
 * @brief Reports whether the first text is greater than or equal to the second, at different sizes.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param ibegin Index of the first digit compared.
 * @return True when the condition holds.
 */
bool isaGreaterEqual2(char* a,char* b,size_t aSize, size_t bSize, size_t ibegin);

/**
 * @brief Prepares two texts for a subtraction.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 * @return Computed value.
 */
int getReadySub(char*& a,char*& b, size_t&opSize);
/**
 * @brief Prepares two source texts for a subtraction.
 * @param a0 Original text of the first operand.
 * @param b0 Original text of the second operand.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 * @return True when the condition holds.
 */
bool getReadySub2(const char* a0,const char* b0, char*& a, char*& b, size_t& opSize);
/**
 * @brief Prepares two texts of different sizes for a subtraction.
 * @param a0 Original text of the first operand.
 * @param b0 Original text of the second operand.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param opSize Number of aligned digits.
 * @return True when the condition holds.
 */
bool getReadySub3(const char* a0,const char* b0, char*& a, char*& b, size_t aSize, size_t bSize, size_t&opSize);

/**
 * @brief Aligns two texts before an operation.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 */
void getReady(char*& a,char*& b, size_t& opSize);
/**
 * @brief Aligns two source texts before an operation.
 * @param a0 Original text of the first operand.
 * @param b0 Original text of the second operand.
 * @param a First operand.
 * @param b Second operand.
 * @param opSize Number of aligned digits.
 */
void getReady2(const char* a0,const char* b0, char*& a, char*& b, size_t& opSize);

/**
 * @brief Removes leading zeros from a text.
 * @param a First operand.
 * @param size Requested size.
 * @return True when the condition holds.
 */
bool removeFrontZeros(char*& a, size_t& size);
/**
 * @brief Removes characters from the left of a text.
 * @param nb Number of elements.
 * @param size Requested size.
 * @param remLen Number of characters removed.
 */
void removeLeft(char*& nb, size_t& size, size_t remLen);
/**
 * @brief Removes characters from the right of a text.
 * @param nb Number of elements.
 * @param size Requested size.
 * @param remLen Number of characters removed.
 */
void removeRight(char*& nb, size_t& size, size_t remLen);
/**
 * @brief Adds leading zeros to a text.
 * @param a First operand.
 * @param size Requested size.
 * @param nZeros Number of zeros added.
 */
void addFrontZeros(char*& a, size_t& size, size_t nZeros);
/**
 * @brief Copies a text into an already allocated buffer.
 * @param str Text to modify.
 * @param cstr Source text.
 * @param size Requested size.
 */
void fillString(char*& str, const char* cstr, size_t size);
/**
 * @brief Returns a text padded to the requested size.
 * @param cstr Source text.
 * @param size Requested size.
 * @return Resulting text. The caller frees the memory.
 */
char* filledString(const char* cstr, size_t size);
}

#include <cstddef>
#include <math.h>
#include <time.h>
#include <string.h>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <complex>
#include <functional>
#include <numeric>
#include <type_traits>
struct source_location {
  static source_location current() { return {}; }
};

//#include "csPARALLEL.h"

#define CS_POSITIVE_NUMBER 0
#define CS_NEGATIVE_NUMBER 1

typedef unsigned char uchar;





typedef struct
{
  uchar tens, units;
}csBIDIGITS;

namespace CSARITHMETIC
{

#define CS_BASE_Q (4294967296LL)
/**
 * @brief Converts limbs to decimal text.
 * @param raw Parameter @p raw.
 * @param n Number of elements.
 * @return Resulting text. The caller frees the memory.
 */
CS_INLINE static char* csLimbsToDec(const void* raw, size_t n)
{
  const uint32_t* src = (const uint32_t*)raw;
  if (!src || n == 0 || (n == 1 && src[0] == 0)) {
    char* z = (char*)malloc(2);
    z[0] = '0';
    z[1] = 0;
    return z;
  }
  uint32_t* a = (uint32_t*)malloc(n * sizeof(uint32_t));
  memcpy(a, src, n * sizeof(uint32_t));
  size_t nd = n;
  size_t maxc = n * 10 + 4;
  uint32_t* chunks = (uint32_t*)malloc(maxc * sizeof(uint32_t));
  size_t nc = 0;
  while (nd > 1 || (nd == 1 && a[0] != 0)) {
    uint64_t rem = 0;
    for (size_t i = nd; i-- > 0; ) {
      uint64_t cur = (rem << 32) | a[i];
      a[i] = (uint32_t)(cur / 1000000000ull);
      rem = cur % 1000000000ull;
    }
    if (nc >= maxc)
      break;
    chunks[nc++] = (uint32_t)rem;
    while (nd > 1 && a[nd - 1] == 0)
      --nd;
    if (nd == 1 && a[0] == 0)
      break;
  }
  free(a);
  if (nc == 0) {
    free(chunks);
    char* z = (char*)malloc(2);
    z[0] = '0';
    z[1] = 0;
    return z;
  }
  char* buf = (char*)malloc(nc * 9 + 2);
  char* w = buf;
  w += sprintf(w, "%u", chunks[nc - 1]);
  for (size_t i = nc - 1; i-- > 0; )
    w += sprintf(w, "%09u", chunks[i]);
  free(chunks);
  return buf;
}


  typedef struct csRational csRational;
  typedef struct csReal csReal;
/**
 * @brief Prepares the display text of a real.
 * @param a First operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* formatReal(const csReal& a);
/**
 * @brief Sets the precision used for reals on the calling thread.
 * Another thread keeps its own precision. Each thread starts at 20 digits.
 * @param precision Requested precision, in digits.
 */
  void setRealPrecision(int precision);
/**
 * @brief Returns the precision used for reals on the calling thread.
 * @return Computed value.
 */
  int realPrecision();

/**
 * @brief Reports an operation that has no numeric result.
 * Division by zero and a real value outside the domain of a function raise it.
 * A successful operation does not construct this object.
 */
  class csError : public std::runtime_error
  {
  public:
    enum Kind { divisionByZero, domain };
    explicit csError(Kind kind)
      : std::runtime_error(kind == divisionByZero ? "division by zero" : "domain error")
      , kind_(kind)
    {}
    Kind kind() const noexcept { return kind_; }
  private:
    Kind kind_;
  };

/**
 * @brief Raises division by zero. The call is outside the successful path.
 */
  [[noreturn]] CSARITHMETIC_API __attribute__((cold)) void csRaiseDivisionByZero();
/**
 * @brief Raises a domain error. The call is outside the successful path.
 */
  [[noreturn]] CSARITHMETIC_API __attribute__((cold)) void csRaiseDomainError();


  struct csRaw_q {};

  struct csInteger;
  struct csReal;
  struct csComplex;
  struct csComplex_q;

  struct CSARITHMETIC_API csRational
  {
    char* numerator=0;
    char* denominator=0;
    bool sign = CS_POSITIVE_NUMBER;
    size_t numSize;
    size_t denomSize;

    csRational(const char* numerator="0", const char* denominator="1", bool sign=0);
    csRational(size_t num, size_t denom=1, bool sign=0);
/**
 * @brief Builds a rational from a signed integer.
 * @param num Signed integer of the numerator.
 * @param denom Positive denominator.
 */
    template<class T, typename std::enable_if<std::is_integral<T>::value && std::is_signed<T>::value, int>::type = 0>
    csRational(T num, size_t denom=1) : csRational(csRaw_q{})
    {
      assignValue((long)num, denom);
    }
    csRational(csRaw_q);
    csRational(const csRational& a);
    csRational(csRational&& a) noexcept;
    csRational(const csInteger& number);
    csRational(const csComplex& number);
    csRational(const csComplex_q& number);
/**
 * @brief Initializes the object or the library tables.
 */
    void init();
    ~csRational();
/**
 * @brief Assigns a new value.
 * @param numerator Decimal text of the numerator.
 * @param denominator Decimal text of the denominator.
 * @param sign Sign. Zero when the number is positive.
 */
    void set(const char* numerator, const char* denominator, bool sign);
/**
 * @brief Assigns a new value.
 * @param num Parameter @p num.
 * @param denom Parameter @p denom.
 * @param sign Sign. Zero when the number is positive.
 */
    void set(size_t num, size_t denom=1, bool sign=0);
/**
 * @brief Assigns a long integer.
 * @param num Parameter @p num.
 * @param denom Parameter @p denom.
 */
    void assignValue(long num, size_t denom=1);
/**
 * @brief Reduces the value to the requested size.
 * @param precision Requested precision, in digits.
 */
    void reduce(size_t precision);
    csRational operator+(const csRational& a);
    csRational operator-(const csRational& a);
    csRational operator*(const csRational& a);
    csRational operator/(const csRational& a);
    csRational operator+(long a);
    csRational operator-(long a);
    csRational operator*(long a);
    csRational operator/(long a);
    csRational& operator=(csRational a);
    csRational& operator=(long a);
    bool operator==(const csRational& a);
/**
 * @brief Reports whether the absolute values are equal.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool equalAbsolute(const csRational& a);
    bool operator!=(const csRational& a);
/**
 * @brief Reports whether the absolute values differ.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool differAbsolute(const csRational& a);
    bool operator>(const csRational& a);
/**
 * @brief Reports whether the absolute value is greater.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool greaterAbsolute(const csRational& a);
    bool operator<(const csRational& a);
/**
 * @brief Reports whether the absolute value is less.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool lessAbsolute(const csRational& a);
    bool operator>=(const csRational& a);
/**
 * @brief Reports whether the absolute value is greater than or equal.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool greaterOrEqualAbsolute(const csRational& a);
    bool operator<=(const csRational& a);
/**
 * @brief Reports whether the absolute value is less than or equal.
 * @param a First operand.
 * @return True when the condition holds.
 */
    bool lessOrEqualAbsolute(const csRational& a);
/**
 * @brief Bitwise operators on the integer value.
 * The fraction is dropped toward zero, then the two's complement bits are used. The result is a rational of denominator one.
 * A shift count uses that same integer. A negative count, or a count that does not fit in size_t, raises csError.
 */
    csRational operator&(const csRational& a);
    csRational operator|(const csRational& a);
    csRational operator^(const csRational& a);
    csRational operator~();
    csRational operator<<(const csRational& count);
    csRational operator>>(const csRational& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational operator&(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational operator|(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational operator^(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational operator<<(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational operator>>(T count);
    csRational& operator&=(const csRational& a);
    csRational& operator|=(const csRational& a);
    csRational& operator^=(const csRational& a);
    csRational& operator<<=(const csRational& count);
    csRational& operator>>=(const csRational& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational& operator&=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational& operator|=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational& operator^=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational& operator<<=(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csRational& operator>>=(T count);

/**
 * @brief Real number as a mantissa and an exponent.
 */
    operator csReal() const;
    friend CSARITHMETIC_API std::ostream& operator<<(std::ostream& os, const csRational& a);
/**
 * @brief Reports whether the value is zero.
 * @return True when the condition holds.
 */
    bool isZero();
/**
 * @brief Reports whether the value is non-zero.
 * @return True when the condition holds.
 */
    bool isNonZero();
/**
 * @brief Returns the stored sign, without testing for zero.
 * @return True when the negative flag is set.
 */
    bool negativeSign() const { return sign == CS_NEGATIVE_NUMBER; }
/**
 * @brief Reports whether the value is strictly negative.
 * @return True when the sign is negative and the value is not zero.
 */
    bool isNegative() { return negativeSign() && !isZero(); }
/**
 * @brief Returns the absolute value.
 * @return Non-negative rational.
 */
    csRational abs();
/**
 * @brief Returns the absolute value.
 * @return Non-negative rational.
 */
    csRational absolute() { return abs(); }
/**
 * @brief Returns the integer part, truncated toward zero.
 * @return Integer value, with denominator one.
 */
    csRational integer();
/**
 * @brief Returns the quotient of the integer part by @p n, truncated toward zero.
 * @param n Integer divisor.
 * @return Quotient, with denominator one.
 */
    csRational integerQuotient(long n);
/**
 * @brief Copies the value.
 * @param a Source rational.
 */
    void copy(const csRational& a);
/**
 * @brief Copies the value.
 * @param a Source rational.
 */
    void copyFrom(const csRational& a) { copy(a); }
/**
 * @brief Returns the number of decimal digits of the integer part.
 * @return Number of digits.
 */
    size_t digitCount();
/**
 * @brief Prints the value in the scientific form of its real image.
 * @param title Title printed before the value.
 */
    void printScientific(const char* title);
/**
 * @brief Returns a section of the decimal digits of the integer part.
 * @param first First index, inclusive.
 * @param last Last index, exclusive.
 * @return Rational of denominator one.
 */
    csRational mantissaSection(size_t first, size_t last);
/**
 * @brief Sets the value to a power of ten.
 * A negative power is a unit fraction.
 * @param power Power of ten.
 */
    void setPowerOfTen(long power);
/**
 * @brief Raises the rational to an integer power.
 * A negative power takes the reciprocal. Zero to the power zero is one.
 * @param exponent Exponent.
 * @return Resulting rational.
 */
    csRational power(long exponent);
/**
 * @brief Returns the reciprocal.
 * Zero yields zero.
 * @return Reciprocal.
 */
    csRational reciprocal();
    csRational& operator+=(const csRational& a) { *this = *this + a; return *this; }
    csRational& operator-=(const csRational& a) { *this = *this - a; return *this; }
    csRational& operator*=(const csRational& a) { *this = *this * a; return *this; }
    csRational& operator/=(const csRational& a) { *this = *this / a; return *this; }
    csRational& operator+=(long a) { *this = *this + a; return *this; }
    csRational& operator-=(long a) { *this = *this - a; return *this; }
    csRational& operator*=(long a) { *this = *this * a; return *this; }
    csRational& operator/=(long a) { *this = *this / a; return *this; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csRational& operator+=(T a) { return *this += (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csRational& operator-=(T a) { return *this -= (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csRational& operator*=(T a) { return *this *= (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csRational& operator/=(T a) { return *this /= (long)a; }
/**
 * @brief Returns an approximation as a double.
 * @return Approximation as a double.
 */
    double getDouble();
/**
 * @brief Converts the rational to double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Double value.
 */
    double toDouble() const;
/**
 * @brief Converts the rational to long double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Long double value.
 */
    long double toLongDouble() const;
/**
 * @brief Converts the rational to long.
 * The fraction is dropped toward zero. A value outside the range stops at the limit of the type.
 * @return Long value.
 */
    long toLong() const;
/**
 * @brief Converts the rational to long long.
 * The fraction is dropped toward zero. A value outside the range stops at the limit of the type.
 * @return Long long value.
 */
    long long toLongLong() const;
/**
 * @brief Fills the rational with a random value.
 * The value is the drawn digits times ten to the power @p exponent.
 * @param nDigits Number of digits.
 * @param digitMin Smallest digit, from 0 to 9.
 * @param digitMax Largest digit, from 0 to 9.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 */
    void random(size_t nDigits, char digitMin=0, char digitMax=9, long exponent=0, bool sign=0);
/**
 * @brief Fills the rational with a random value between two bounds.
 * The value lies on the grid @p lowerBound + k * 10^@p exponent. When every digit from 0 to 9 is allowed, k is uniform.
 * @param lowerBound Lower bound.
 * @param upperBound Upper bound.
 * @param digitMin Smallest digit of k, from 0 to 9.
 * @param digitMax Largest digit of k, from 0 to 9.
 * @param exponent Decimal exponent of the step.
 */
    void random(const csRational& lowerBound, const csRational& upperBound, char digitMin=0, char digitMax=9, long exponent=0);
/**
 * @brief Returns the larger of the two sizes.
 * @return Computed value.
 */
    size_t maxLimbCount();
/**
 * @brief Returns the decimal expansion of the rational.
 * @return Resulting text. The caller frees the memory.
 */
    char* decimalExpansion();
/**
 * @brief Prints the value.
 * @param title Title printed before the values.
 */
    void print(const char*title);
/**
 * @brief Releases the memory held by the object.
 * @param loc Call site, for diagnostics.
 */
    void clear(const source_location loc = source_location::current());
    //void clear();

    [[deprecated("use assignValue")]]
    void setl(long num, size_t denom = 1) { assignValue(num, denom); }
    [[deprecated("use equalAbsolute")]]
    bool isAbsEqual(const csRational& a) { return equalAbsolute(a); }
    [[deprecated("use differAbsolute")]]
    bool isAbsDifferent(const csRational& a) { return differAbsolute(a); }
    [[deprecated("use greaterAbsolute")]]
    bool isAbsGreater(const csRational& a) { return greaterAbsolute(a); }
    [[deprecated("use lessAbsolute")]]
    bool isAbsLess(const csRational& a) { return lessAbsolute(a); }
    [[deprecated("use greaterOrEqualAbsolute")]]
    bool isAbsGreaterEqual(const csRational& a) { return greaterOrEqualAbsolute(a); }
    [[deprecated("use lessOrEqualAbsolute")]]
    bool isAbsLessEqual(const csRational& a) { return lessOrEqualAbsolute(a); }
    [[deprecated("use maxLimbCount")]]
    size_t maxSize() { return maxLimbCount(); }
    [[deprecated("use decimalExpansion")]]
    char* quotient() { return decimalExpansion(); }
  };

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csRational operator+(T n, csRational a) { return a + n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csRational operator-(T n, csRational a) { return csRational((long)n) - a; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csRational operator*(T n, csRational a) { return a * n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csRational operator/(T n, csRational a) { return csRational((long)n) / a; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator==(T n, csRational a) { return a == n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator!=(T n, csRational a) { return a != n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<(T n, csRational a) { return a > n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>(T n, csRational a) { return a < n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<=(T n, csRational a) { return a >= n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>=(T n, csRational a) { return a <= n; }

enum { csIntegerStackLimbs = 32 };

/**
 * @brief Exact integer. One machine word while the value fits, then 32 internal limbs, then the heap.
 */
  struct CSARITHMETIC_API csInteger
  {
    uint64_t value = 0;
    uint32_t stack[csIntegerStackLimbs];
    char* limbs = 0;
    size_t count = 0;
    bool negative = false;
    bool extended = false;

    csInteger();
    csInteger(long long number);
    csInteger(const char* digits);
    csInteger(const csInteger& other);
    csInteger(csInteger&& other) noexcept;
    csInteger(const csRational& number);
    csInteger(const csReal& number);
    csInteger(const csComplex& number);
    csInteger(const csComplex_q& number);
    ~csInteger();

/**
 * @brief Sets the integer to zero and releases the limbs.
 */
    void clear();
/**
 * @brief Copies the value.
 * @param other Source integer.
 */
    void copy(const csInteger& other);
/**
 * @brief Assigns a signed 64-bit integer.
 * @param number Signed value.
 */
    void set(long long number);
/**
 * @brief Assigns an unsigned 64-bit integer.
 * @param number Absolute value.
 * @param negativeSign True when the result must be negative.
 */
    void set(unsigned long long number, bool negativeSign = false);
/**
 * @brief Assigns a decimal text.
 * @param digits Digits, with an optional sign.
 */
    void set(const char* digits);
/**
 * @brief Assigns a magnitude in base 2^32, little-endian.
 * @param digits Limbs. May be null.
 * @param limbCount Number of limbs.
 * @param negativeSign True when the result must be negative.
 */
    void assignMagnitude(const uint32_t* digits, size_t limbCount, bool negativeSign);
/**
 * @brief Remainder in [0, mod), sign included.
 * @param mod Modulus.
 * @return Remainder.
 */
    uint32_t modulo(uint32_t mod) const;
/**
 * @brief Number of bits of the absolute value.
 * @return Number of bits.
 */
    size_t bitCount() const;

    csInteger operator+(const csInteger& other) const;
    csInteger operator-(const csInteger& other) const;
    csInteger operator*(const csInteger& other) const;
    csInteger operator/(const csInteger& other) const;
    csInteger operator%(const csInteger& other) const;
    csInteger operator-() const;
    csInteger& operator=(const csInteger& other);
    csInteger& operator=(long long number);
    csInteger& operator+=(const csInteger& other);
    csInteger& operator-=(const csInteger& other);
    csInteger& operator*=(const csInteger& other);
    csInteger& operator/=(const csInteger& other);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator-=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator/=(T n);

    bool operator==(const csInteger& other) const;
    bool operator!=(const csInteger& other) const;
    bool operator<(const csInteger& other) const;
    bool operator>(const csInteger& other) const;
    bool operator<=(const csInteger& other) const;
    bool operator>=(const csInteger& other) const;

/**
 * @brief Reports whether the value is zero.
 * @return True when the value is zero.
 */
    bool isZero() const;
/**
 * @brief Returns the stored sign, without testing for zero.
 * @return True when the negative flag is set.
 */
    bool negativeSign() const;
/**
 * @brief Reports whether the value is negative.
 * @return True when the value is strictly negative.
 */
    bool isNegative() const;
/**
 * @brief Returns the absolute value.
 * @return Non-negative integer.
 */
    csInteger absolute() const;
/**
 * @brief Returns the absolute value.
 * @return Non-negative integer.
 */
    csInteger abs() const { return absolute(); }
/**
 * @brief Reports whether the value is not zero.
 * @return True when the value is not zero.
 */
    bool isNonZero() const { return !isZero(); }
/**
 * @brief Returns this integer.
 * @return The same value.
 */
    csInteger integer() const { return *this; }
/**
 * @brief Returns the quotient of division by @p n, truncated toward zero.
 * @param n Integer divisor.
 * @return Quotient.
 */
    csInteger integerQuotient(long n) const { return *this / csInteger((long long)n); }
/**
 * @brief Copies the value.
 * @param other Source integer.
 */
    void copyFrom(const csInteger& other) { copy(other); }
/**
 * @brief Returns the number of decimal digits.
 * Zero has one digit. The sign is ignored.
 * @return Number of digits.
 */
    size_t digitCount() const;
/**
 * @brief Prints the decimal digits times ten to the power zero.
 * @param title Title printed before the value.
 */
    void printScientific(const char* title) const;
/**
 * @brief Returns the decimal digits in the half-open range [@p first, @p last).
 * The indexes count from the first digit. The sign is kept.
 * @param first First index, inclusive.
 * @param last Last index, exclusive.
 * @return Integer written by those digits.
 */
    csInteger mantissaSection(size_t first, size_t last) const;
/**
 * @brief Writes one decimal digit, counting from the first digit.
 * @param id Index of the digit.
 * @param digit Digit to write. A value outside 0..9 is reduced modulo 10.
 */
    void setDigit(size_t id, char digit);
/**
 * @brief Writes one decimal digit, counting from the first digit.
 * @param id Index of the digit.
 * @param digit Digit to write.
 */
    void setIntegerDigit(size_t id, char digit) { setDigit(id, digit); }
/**
 * @brief Counts significant zeros the way a real of exponent zero does.
 * @param initialPos Added to the digit count before the scan.
 * @return Number of zeros.
 */
    size_t significantZeroCount(size_t initialPos = 0) const;
/**
 * @brief Sets the value to a power of ten.
 * A negative power is zero.
 * @param power Power of ten.
 */
    void setPowerOfTen(long power);
/**
 * @brief Raises the integer to an integer power.
 * A negative power stays in the integers only for 1 and -1. Zero to a negative power raises division by zero. Any other negative power raises a domain error. Zero to the power zero is one.
 * @param exponent Exponent.
 * @return Resulting integer.
 */
    template<class T, typename std::enable_if<std::is_integral<T>::value && std::is_signed<T>::value, int>::type = 0>
    csInteger power(T exponent) const
    {
      if (exponent >= 0)
        return power((size_t)exponent);
      if (isZero())
        csRaiseDivisionByZero();
      if (!(absolute() == csInteger(1LL)))
        csRaiseDomainError();
      unsigned long long steps = (unsigned long long)0 - (unsigned long long)exponent;
      if (!negative || (steps % 2ull) == 0ull)
        return csInteger(1LL);
      return csInteger(-1LL);
    }
/**
 * @brief Returns the reciprocal truncated toward zero.
 * The result is 1, -1 or 0. Zero raises division by zero.
 * @return Reciprocal.
 */
    csInteger reciprocal() const;
/**
 * @brief Quotient and remainder of Euclidean division truncated toward zero.
 * @param divisor Divisor.
 * @param remainder Receives the remainder, with the sign of the dividend.
 * @return Quotient.
 */
    csInteger quotientAndRemainder(const csInteger& divisor, csInteger& remainder) const;
/**
 * @brief Raises the integer to a non-negative integer power.
 * @param exponent Exponent.
 * @return Resulting integer. Zero to the power zero is one.
 */
    csInteger power(size_t exponent) const;
/**
 * @brief Converts the integer to a rational with denominator one.
 * @return Resulting rational.
 */
    csRational toRational() const;
/**
 * @brief Returns the decimal digits, sign included.
 * @return Resulting text. The caller frees the memory.
 */
    char* toDecimal() const;
/**
 * @brief Converts the integer to double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Double value.
 */
    double toDouble() const;
/**
 * @brief Converts the integer to long double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Long double value.
 */
    long double toLongDouble() const;
/**
 * @brief Converts the integer to long.
 * A value outside the range stops at the limit of the type.
 * @return Long value.
 */
    long toLong() const;
/**
 * @brief Converts the integer to long long.
 * A value outside the range stops at the limit of the type.
 * @return Long long value.
 */
    long long toLongLong() const;
/**
 * @brief Fills the integer with a random value.
 * The value is the drawn digits times ten to the power @p exponent. A negative exponent drops the fraction toward zero.
 * @param nDigits Number of digits.
 * @param digitMin Smallest digit, from 0 to 9.
 * @param digitMax Largest digit, from 0 to 9.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 */
    void random(size_t nDigits, char digitMin=0, char digitMax=9, long exponent=0, bool sign=0);
/**
 * @brief Fills the integer with a random value between two bounds.
 * The value lies on the grid @p lowerBound + k * 10^@p exponent. A negative exponent keeps the step at 1. When every digit from 0 to 9 is allowed, k is uniform.
 * @param lowerBound Lower bound.
 * @param upperBound Upper bound.
 * @param digitMin Smallest digit of k, from 0 to 9.
 * @param digitMax Largest digit of k, from 0 to 9.
 * @param exponent Decimal exponent of the step.
 */
    void random(const csInteger& lowerBound, const csInteger& upperBound, char digitMin=0, char digitMax=9, long exponent=0);
/**
 * @brief Prints the value.
 * @param title Title printed before the value.
 */
    void print(const char* title) const;

/**
 * @brief Bitwise operators, in two's complement.
 * The bits are those of the integer value, the same as a machine integer when the value fits.
 * A shift count is a number of bits. A negative count, or a count that does not fit in size_t, raises csError.
 * Left shift multiplies by a power of two. Right shift rounds toward minus infinity.
 */
    csInteger operator&(const csInteger& other) const;
    csInteger operator|(const csInteger& other) const;
    csInteger operator^(const csInteger& other) const;
    csInteger operator~() const;
    csInteger operator<<(const csInteger& count) const;
    csInteger operator>>(const csInteger& count) const;
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger operator&(T n) const;
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger operator|(T n) const;
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger operator^(T n) const;
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger operator<<(T count) const;
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger operator>>(T count) const;
    csInteger& operator&=(const csInteger& other);
    csInteger& operator|=(const csInteger& other);
    csInteger& operator^=(const csInteger& other);
    csInteger& operator<<=(const csInteger& count);
    csInteger& operator>>=(const csInteger& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator&=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator|=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator^=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator<<=(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csInteger& operator>>=(T count);

    friend CSARITHMETIC_API std::ostream& operator<<(std::ostream& os, const csInteger& number);

    csInteger& widenAdd(const csInteger& other);
    csInteger& widenMul(const csInteger& other);
  };

  inline void csMaterialize_z(const csInteger& number, const uint32_t*& digits, size_t& limbCount, uint32_t word[2])
  {
    if (!number.extended && number.count == 0)
    {
      word[0] = (uint32_t)number.value;
      word[1] = (uint32_t)(number.value >> 32);
      limbCount = number.value == 0 ? 0 : (word[1] ? 2 : 1);
      digits = word;
      return;
    }
    limbCount = number.count;
    digits = number.extended ? (const uint32_t*)number.limbs : number.stack;
  }

  inline int csCmpMagPtr_z(const uint32_t* left, size_t leftCount, const uint32_t* right, size_t rightCount)
  {
    while (leftCount > 0 && left[leftCount - 1] == 0)
      --leftCount;
    while (rightCount > 0 && right[rightCount - 1] == 0)
      --rightCount;
    if (leftCount != rightCount)
      return leftCount < rightCount ? -1 : 1;
    for (size_t i = leftCount; i-- > 0; )
    {
      if (left[i] != right[i])
        return left[i] < right[i] ? -1 : 1;
    }
    return 0;
  }

  inline void csStoreRaw_z(csInteger& number, const uint32_t* digits, size_t limbCount, bool negativeSign)
  {
    while (limbCount > 0 && digits[limbCount - 1] == 0)
      --limbCount;
    if (number.extended && number.limbs)
      free(number.limbs);
    number.limbs = 0;
    number.extended = false;
    if (limbCount <= 2)
    {
      uint64_t word = 0;
      if (limbCount >= 1)
        word = digits[0];
      if (limbCount == 2)
        word |= (uint64_t)digits[1] << 32;
      number.value = word;
      number.count = 0;
      number.negative = negativeSign && word != 0;
      return;
    }
    if (limbCount <= (size_t)csIntegerStackLimbs)
    {
      memcpy(number.stack, digits, limbCount * sizeof(uint32_t));
      number.count = limbCount;
      number.value = 0;
      number.negative = negativeSign;
      return;
    }
    number.limbs = (char*)malloc(limbCount * sizeof(uint32_t));
    memcpy(number.limbs, digits, limbCount * sizeof(uint32_t));
    number.count = limbCount;
    number.value = 0;
    number.negative = negativeSign;
    number.extended = true;
  }

  inline csInteger& csAddWide_z(csInteger& self, const csInteger& other)
  {
    if (self.extended || other.extended)
      return self.widenAdd(other);
    uint32_t leftWord[2], rightWord[2];
    const uint32_t* leftDigits = 0;
    const uint32_t* rightDigits = 0;
    size_t leftCount = 0, rightCount = 0;
    csMaterialize_z(self, leftDigits, leftCount, leftWord);
    csMaterialize_z(other, rightDigits, rightCount, rightWord);
    uint32_t raw[csIntegerStackLimbs + 1];
    size_t rawCount = 0;
    bool negativeSign = false;
    if (self.negative == other.negative)
    {
      size_t common = leftCount < rightCount ? leftCount : rightCount;
      size_t n = leftCount > rightCount ? leftCount : rightCount;
      const uint32_t* rest = leftCount >= rightCount ? leftDigits : rightDigits;
      uint64_t carry = 0;
      size_t i = 0;
      for (; i < common; ++i)
      {
        uint64_t sum = carry + leftDigits[i] + rightDigits[i];
        raw[i] = (uint32_t)sum;
        carry = sum >> 32;
      }
      for (; i < n; ++i)
      {
        uint64_t sum = carry + rest[i];
        raw[i] = (uint32_t)sum;
        carry = sum >> 32;
      }
      rawCount = n;
      if (carry)
        raw[rawCount++] = (uint32_t)carry;
      negativeSign = self.negative;
    }
    else
    {
      int order = csCmpMagPtr_z(leftDigits, leftCount, rightDigits, rightCount);
      if (order == 0)
      {
        csStoreRaw_z(self, raw, 0, false);
        return self;
      }
      const uint32_t* high = order > 0 ? leftDigits : rightDigits;
      const uint32_t* low = order > 0 ? rightDigits : leftDigits;
      size_t highCount = order > 0 ? leftCount : rightCount;
      size_t lowCount = order > 0 ? rightCount : leftCount;
      size_t common = lowCount < highCount ? lowCount : highCount;
      int64_t borrow = 0;
      size_t i = 0;
      for (; i < common; ++i)
      {
        int64_t diff = (int64_t)high[i] - (int64_t)low[i] - borrow;
        if (diff < 0)
        {
          diff += 4294967296LL;
          borrow = 1;
        }
        else
          borrow = 0;
        raw[i] = (uint32_t)diff;
      }
      for (; i < highCount; ++i)
      {
        int64_t diff = (int64_t)high[i] - borrow;
        if (diff < 0)
        {
          diff += 4294967296LL;
          borrow = 1;
        }
        else
          borrow = 0;
        raw[i] = (uint32_t)diff;
      }
      rawCount = highCount;
      negativeSign = order > 0 ? self.negative : other.negative;
    }
    csStoreRaw_z(self, raw, rawCount, negativeSign);
    return self;
  }

  inline csInteger& csMulWide_z(csInteger& self, const csInteger& other)
  {
    if (self.isZero() || other.isZero())
    {
      self.clear();
      return self;
    }
    bool negativeSign = self.negative != other.negative;
    if (self.extended || other.extended)
      return self.widenMul(other);
    uint32_t leftWord[2], rightWord[2];
    const uint32_t* leftDigits = 0;
    const uint32_t* rightDigits = 0;
    size_t leftCount = 0, rightCount = 0;
    csMaterialize_z(self, leftDigits, leftCount, leftWord);
    csMaterialize_z(other, rightDigits, rightCount, rightWord);
    if (leftCount == 0 || rightCount == 0)
    {
      self.clear();
      return self;
    }
    if (leftCount + rightCount > (size_t)csIntegerStackLimbs)
      return self.widenMul(other);
    uint32_t raw[csIntegerStackLimbs];
    memset(raw, 0, (leftCount + rightCount) * sizeof(uint32_t));
    for (size_t i = 0; i < leftCount; ++i)
    {
      uint64_t carry = 0;
      uint32_t left = leftDigits[i];
      for (size_t j = 0; j < rightCount; ++j)
      {
        uint64_t sum = (uint64_t)raw[i + j] + (uint64_t)left * rightDigits[j] + carry;
        raw[i + j] = (uint32_t)sum;
        carry = sum >> 32;
      }
      raw[i + rightCount] = (uint32_t)carry;
    }
    csStoreRaw_z(self, raw, leftCount + rightCount, negativeSign);
    return self;
  }

  inline csInteger::csInteger()
    : value(0), limbs(0), count(0), negative(false), extended(false) {}

  inline csInteger::csInteger(const csInteger& other)
    : value(other.value), limbs(0), count(0), negative(other.negative), extended(false)
  {
    if (other.extended && other.limbs && other.count)
    {
      limbs = (char*)malloc(other.count * sizeof(uint32_t));
      memcpy(limbs, other.limbs, other.count * sizeof(uint32_t));
      count = other.count;
      extended = true;
      value = 0;
    }
    else
    {
      count = other.count;
      if (count)
        memcpy(stack, other.stack, count * sizeof(uint32_t));
    }
  }

  inline csInteger::csInteger(csInteger&& other) noexcept
    : value(other.value), limbs(other.extended ? other.limbs : 0), count(other.count), negative(other.negative), extended(other.extended)
  {
    if (!extended && count)
      memcpy(stack, other.stack, count * sizeof(uint32_t));
    other.value = 0;
    other.limbs = 0;
    other.count = 0;
    other.negative = false;
    other.extended = false;
  }

  inline csInteger::~csInteger()
  {
    if (extended && limbs)
      free(limbs);
  }

  inline void csInteger::clear()
  {
    if (extended && limbs)
      free(limbs);
    value = 0;
    limbs = 0;
    count = 0;
    negative = false;
    extended = false;
  }

  inline bool csInteger::isZero() const
  {
    if (!extended && count == 0)
      return value == 0;
    const uint32_t* digits = extended ? (const uint32_t*)limbs : stack;
    if (!digits || count == 0)
      return true;
    for (size_t i = 0; i < count; ++i)
    {
      if (digits[i] != 0)
        return false;
    }
    return true;
  }

  inline bool csInteger::negativeSign() const
  {
    return negative;
  }

  inline bool csInteger::isNegative() const
  {
    return negative && !isZero();
  }

  inline csInteger csInteger::absolute() const
  {
    csInteger result(*this);
    result.negative = false;
    return result;
  }

  inline csInteger& csInteger::operator=(const csInteger& other)
  {
    if (this == &other)
      return *this;
    if (extended && limbs)
      free(limbs);
    limbs = 0;
    extended = false;
    negative = other.negative;
    if (other.extended && other.limbs && other.count)
    {
      limbs = (char*)malloc(other.count * sizeof(uint32_t));
      memcpy(limbs, other.limbs, other.count * sizeof(uint32_t));
      count = other.count;
      value = 0;
      extended = true;
      return *this;
    }
    value = other.value;
    count = other.count;
    if (count)
      memcpy(stack, other.stack, count * sizeof(uint32_t));
    return *this;
  }

  inline csInteger& csInteger::operator+=(const csInteger& other)
  {
    if (!extended && count == 0 && !other.extended && other.count == 0)
    {
      if (negative == other.negative)
      {
        unsigned __int128 sum = (unsigned __int128)value + other.value;
        if (sum <= (unsigned __int128)~uint64_t(0))
        {
          value = (uint64_t)sum;
          negative = negative && value != 0;
          return *this;
        }
      }
      else if (value >= other.value)
      {
        value -= other.value;
        negative = negative && value != 0;
        return *this;
      }
      else
      {
        value = other.value - value;
        negative = other.negative && value != 0;
        return *this;
      }
    }
    return csAddWide_z(*this, other);
  }

  inline csInteger& csInteger::operator*=(const csInteger& other)
  {
    if (!extended && count == 0 && !other.extended && other.count == 0)
    {
      unsigned __int128 product = (unsigned __int128)value * other.value;
      if (product <= (unsigned __int128)~uint64_t(0))
      {
        bool negativeSign = negative != other.negative;
        value = (uint64_t)product;
        negative = negativeSign && value != 0;
        return *this;
      }
    }
    return csMulWide_z(*this, other);
  }

  inline csInteger csInteger::operator+(const csInteger& other) const
  {
    csInteger result(*this);
    result += other;
    return result;
  }

  inline csInteger csInteger::operator-(const csInteger& other) const
  {
    csInteger opposite(other);
    if (!opposite.isZero())
      opposite.negative = !opposite.negative;
    return *this + opposite;
  }

  inline csInteger& csInteger::operator-=(const csInteger& other)
  {
    return *this = *this - other;
  }

  inline csInteger& csInteger::operator/=(const csInteger& other)
  {
    return *this = *this / other;
  }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator-=(T n)
  {
    return *this -= csInteger((long long)n);
  }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator/=(T n)
  {
    return *this /= csInteger((long long)n);
  }

  inline csInteger csInteger::operator*(const csInteger& other) const
  {
    csInteger result(*this);
    result *= other;
    return result;
  }

  inline csInteger csInteger::operator-() const
  {
    csInteger result(*this);
    if (!result.isZero())
      result.negative = !result.negative;
    return result;
  }

  inline uint32_t csInteger::modulo(uint32_t mod) const
  {
    if (mod < 2)
      return 0;
    uint32_t residue;
    if (!extended && count == 0)
      residue = (uint32_t)(value % mod);
    else
    {
      const uint32_t* digits = extended ? (const uint32_t*)limbs : stack;
      uint64_t acc = 0;
      for (size_t i = count; i-- > 0; )
        acc = ((acc << 32) | (digits ? digits[i] : 0)) % mod;
      residue = (uint32_t)acc;
    }
    if (negative && residue)
      residue = mod - residue;
    return residue;
  }

  inline size_t csInteger::bitCount() const
  {
    if (!extended && count == 0)
    {
      if (value == 0)
        return 0;
      return (size_t)(64 - __builtin_clzll(value));
    }
    const uint32_t* digits = extended ? (const uint32_t*)limbs : stack;
    size_t n = count;
    if (!digits)
      return 0;
    while (n > 0 && digits[n - 1] == 0)
      --n;
    if (n == 0)
      return 0;
    return n * 32 - (size_t)__builtin_clz(digits[n - 1]);
  }

  struct csBitScratch_z
  {
    uint32_t local[csIntegerStackLimbs + 4];
    uint32_t* heap;
    uint32_t* p;
    explicit csBitScratch_z(size_t limbs) : heap(0), p(local)
    {
      if (limbs > sizeof(local) / sizeof(local[0]))
      {
        heap = (uint32_t*)malloc(limbs * sizeof(uint32_t));
        if (!heap)
          throw std::bad_alloc();
        p = heap;
      }
    }
    ~csBitScratch_z() { if (heap) free(heap); }
    csBitScratch_z(const csBitScratch_z&) = delete;
    csBitScratch_z& operator=(const csBitScratch_z&) = delete;
  };

  inline size_t csMagKeep_z(const uint32_t* digits, size_t count)
  {
    while (count > 0 && digits[count - 1] == 0)
      --count;
    return count;
  }

  inline size_t csMagAnd_z(const uint32_t* a, size_t an, const uint32_t* b, size_t bn, uint32_t* out)
  {
    size_t n = an < bn ? an : bn;
    const uint32_t* end = a + n;
    size_t w = 0;
    uint32_t* o = out;
    while (a != end)
    {
      uint32_t limb = *a & *b;
      *o = limb;
      if (limb)
        w = (size_t)(o - out) + 1;
      ++a;
      ++b;
      ++o;
    }
    return w;
  }

  inline size_t csMagOr_z(const uint32_t* a, size_t an, const uint32_t* b, size_t bn, uint32_t* out)
  {
    size_t n = an > bn ? an : bn;
    size_t w = 0;
    for (size_t i = 0; i < n; ++i)
    {
      uint32_t limb = (i < an ? a[i] : 0u) | (i < bn ? b[i] : 0u);
      out[i] = limb;
      if (limb)
        w = i + 1;
    }
    return w;
  }

  inline size_t csMagXor_z(const uint32_t* a, size_t an, const uint32_t* b, size_t bn, uint32_t* out)
  {
    size_t n = an > bn ? an : bn;
    size_t w = 0;
    for (size_t i = 0; i < n; ++i)
    {
      uint32_t limb = (i < an ? a[i] : 0u) ^ (i < bn ? b[i] : 0u);
      out[i] = limb;
      if (limb)
        w = i + 1;
    }
    return w;
  }

  inline size_t csMagAndNot_z(const uint32_t* a, size_t an, const uint32_t* b, size_t bn, uint32_t* out)
  {
    size_t w = 0;
    for (size_t i = 0; i < an; ++i)
    {
      uint32_t limb = a[i] & ~(i < bn ? b[i] : 0u);
      out[i] = limb;
      if (limb)
        w = i + 1;
    }
    return w;
  }

  inline size_t csMagSub1_z(const uint32_t* a, size_t an, uint32_t* out)
  {
    uint32_t borrow = 1;
    size_t w = 0;
    for (size_t i = 0; i < an; ++i)
    {
      uint32_t limb = a[i];
      uint32_t diff = limb - borrow;
      borrow = limb < borrow ? 1u : 0u;
      out[i] = diff;
      if (diff)
        w = i + 1;
    }
    return w;
  }

  inline size_t csMagAdd1_z(uint32_t* a, size_t n)
  {
    uint32_t carry = 1;
    uint32_t* p = a;
    uint32_t* end = a + n;
    while (p != end && carry)
    {
      uint64_t sum = (uint64_t)(*p) + carry;
      *p = (uint32_t)sum;
      carry = (uint32_t)(sum >> 32);
      ++p;
    }
    if (carry)
    {
      *p = 1;
      return n + 1;
    }
    while (n > 0 && a[n - 1] == 0)
      --n;
    return n;
  }

  inline csInteger csBitTwo_z(const csInteger& left, const csInteger& right, int op)
  {
    if (!left.extended && left.count == 0 && !right.extended && right.count == 0 && !left.negative && !right.negative)
    {
      uint64_t bits = op == 0 ? left.value & right.value : op == 1 ? left.value | right.value : left.value ^ right.value;
      csInteger out;
      out.set(bits, false);
      return out;
    }
    if (!left.extended && left.count == 0 && !right.extended && right.count == 0
        && left.value <= (uint64_t)INT64_MAX && right.value <= (uint64_t)INT64_MAX)
    {
      long long a = left.negative ? -(long long)left.value : (long long)left.value;
      long long b = right.negative ? -(long long)right.value : (long long)right.value;
      long long bits = op == 0 ? (a & b) : op == 1 ? (a | b) : (a ^ b);
      return csInteger(bits);
    }

    uint32_t leftWord[2], rightWord[2];
    const uint32_t* leftDigits = 0;
    const uint32_t* rightDigits = 0;
    size_t leftCount = 0, rightCount = 0;
    csMaterialize_z(left, leftDigits, leftCount, leftWord);
    csMaterialize_z(right, rightDigits, rightCount, rightWord);
    leftCount = csMagKeep_z(leftDigits, leftCount);
    rightCount = csMagKeep_z(rightDigits, rightCount);
    bool leftNeg = left.negative && leftCount != 0;
    bool rightNeg = right.negative && rightCount != 0;
    if (leftNeg && !rightNeg)
    {
      const uint32_t* swapDigits = leftDigits;
      leftDigits = rightDigits;
      rightDigits = swapDigits;
      size_t swapCount = leftCount;
      leftCount = rightCount;
      rightCount = swapCount;
      leftNeg = false;
      rightNeg = true;
    }

    size_t need = (leftCount > rightCount ? leftCount : rightCount) + 3;
    csBitScratch_z scratch(need * 3);
    uint32_t* low = scratch.p;
    uint32_t* high = low + need;
    uint32_t* acc = high + need;
    size_t outCount = 0;
    bool outNeg = false;
    if (!leftNeg && !rightNeg)
    {
      if (op == 0)
        outCount = csMagAnd_z(leftDigits, leftCount, rightDigits, rightCount, acc);
      else if (op == 1)
        outCount = csMagOr_z(leftDigits, leftCount, rightDigits, rightCount, acc);
      else
        outCount = csMagXor_z(leftDigits, leftCount, rightDigits, rightCount, acc);
    }
    else if (leftNeg && rightNeg)
    {
      size_t a1 = csMagSub1_z(leftDigits, leftCount, low);
      size_t b1 = csMagSub1_z(rightDigits, rightCount, high);
      if (op == 0)
      {
        outCount = csMagOr_z(low, a1, high, b1, acc);
        outCount = csMagAdd1_z(acc, outCount);
        outNeg = true;
      }
      else if (op == 1)
      {
        outCount = csMagAnd_z(low, a1, high, b1, acc);
        outCount = csMagAdd1_z(acc, outCount);
        outNeg = true;
      }
      else
        outCount = csMagXor_z(low, a1, high, b1, acc);
    }
    else
    {
      size_t b1 = csMagSub1_z(rightDigits, rightCount, high);
      if (op == 0)
        outCount = csMagAndNot_z(leftDigits, leftCount, high, b1, acc);
      else if (op == 1)
      {
        outCount = csMagAndNot_z(high, b1, leftDigits, leftCount, acc);
        outCount = csMagAdd1_z(acc, outCount);
        outNeg = true;
      }
      else
      {
        outCount = csMagXor_z(leftDigits, leftCount, high, b1, acc);
        outCount = csMagAdd1_z(acc, outCount);
        outNeg = true;
      }
    }
    csInteger result;
    csStoreRaw_z(result, acc, outCount, outNeg);
    return result;
  }

  inline csInteger csBitNot_z(const csInteger& number)
  {
    if (!number.extended && number.count == 0 && number.value != ~uint64_t(0))
    {
      csInteger out;
      if (!number.negative || number.value == 0)
        out.set(number.value + 1, true);
      else
        out.set(number.value - 1, false);
      return out;
    }
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    count = csMagKeep_z(digits, count);
    bool neg = number.negative && count != 0;
    csBitScratch_z scratch(count + 2);
    size_t outCount = 0;
    bool outNeg = false;
    if (!neg)
    {
      for (size_t i = 0; i < count; ++i)
        scratch.p[i] = digits[i];
      outCount = csMagAdd1_z(scratch.p, count);
      outNeg = true;
    }
    else
      outCount = csMagSub1_z(digits, count, scratch.p);
    csInteger result;
    csStoreRaw_z(result, scratch.p, outCount, outNeg);
    return result;
  }

  inline size_t csBitCountOf_z(const csInteger& number)
  {
    if (number.isNegative())
      csRaiseDomainError();
    if (number.bitCount() > sizeof(size_t) * 8)
      csRaiseDomainError();
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    count = csMagKeep_z(digits, count);
    size_t bits = 0;
    if (count > 0)
      bits = digits[0];
    if (count > 1)
    {
      if (sizeof(size_t) < 8)
        csRaiseDomainError();
      bits |= (size_t)digits[1] << 32;
    }
    if (count > 2)
      csRaiseDomainError();
    return bits;
  }

  inline csInteger csBitShl_z(const csInteger& number, size_t bits)
  {
    if (bits == 0 || number.isZero())
      return number;
    if (!number.extended && number.count == 0 && bits < 64)
    {
      unsigned __int128 wide = (unsigned __int128)number.value << bits;
      if ((wide >> 64) == 0)
      {
        csInteger out;
        out.value = (uint64_t)wide;
        out.negative = number.negative && out.value != 0;
        return out;
      }
    }
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    count = csMagKeep_z(digits, count);
    if (count == 0)
      return csInteger(0LL);
    size_t words = bits >> 5;
    unsigned shift = (unsigned)(bits & 31u);
    if (words > (size_t)-1 - count - 2)
      csRaiseDomainError();
    csBitScratch_z scratch(count + words + 1);
    uint32_t* out = scratch.p;
    for (size_t i = 0; i < words; ++i)
      out[i] = 0;
    size_t outCount = 0;
    if (shift == 0)
    {
      memcpy(out + words, digits, count * sizeof(uint32_t));
      outCount = count + words;
    }
    else
    {
      uint32_t carry = 0;
      for (size_t i = 0; i < count; ++i)
      {
        uint32_t limb = digits[i];
        out[words + i] = (limb << shift) | carry;
        carry = limb >> (32u - shift);
      }
      outCount = count + words;
      if (carry)
        out[outCount++] = carry;
    }
    csInteger result;
    csStoreRaw_z(result, out, outCount, number.negative);
    return result;
  }

  inline csInteger csBitShr_z(const csInteger& number, size_t bits)
  {
    if (bits == 0 || number.isZero())
      return number;
    if (!number.extended && number.count == 0)
    {
      csInteger out;
      if (bits >= 64)
      {
        if (number.negative)
        {
          out.value = 1;
          out.negative = true;
        }
        return out;
      }
      if (!number.negative)
      {
        out.value = number.value >> bits;
        return out;
      }
      uint64_t quot = number.value >> bits;
      if ((number.value & ((1ull << bits) - 1ull)) != 0)
        quot += 1ull;
      out.value = quot;
      out.negative = quot != 0;
      return out;
    }
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    count = csMagKeep_z(digits, count);
    if (count == 0)
      return csInteger(0LL);
    bool neg = number.negative;
    size_t words = bits >> 5;
    unsigned shift = (unsigned)(bits & 31u);
    if (words >= count)
    {
      csInteger out;
      if (neg)
        out.set(1ull, true);
      return out;
    }
    bool dropped = false;
    if (neg)
    {
      for (size_t i = 0; i < words; ++i)
      {
        if (digits[i])
        {
          dropped = true;
          break;
        }
      }
      if (shift && (digits[words] & ((1u << shift) - 1u)))
        dropped = true;
    }
    size_t outCount = count - words;
    csBitScratch_z scratch(outCount + 2);
    if (shift == 0)
      memcpy(scratch.p, digits + words, outCount * sizeof(uint32_t));
    else
    {
      for (size_t i = 0; i < outCount; ++i)
      {
        uint32_t limb = digits[words + i];
        uint32_t next = (words + i + 1 < count) ? digits[words + i + 1] : 0u;
        scratch.p[i] = (limb >> shift) | (next << (32u - shift));
      }
    }
    outCount = csMagKeep_z(scratch.p, outCount);
    if (neg && dropped)
      outCount = csMagAdd1_z(scratch.p, outCount);
    csInteger result;
    csStoreRaw_z(result, scratch.p, outCount, neg);
    return result;
  }

  template<class T>
  inline csInteger csBitsFromIntegral_z(T n)
  {
    csInteger out;
    if constexpr (std::is_signed<T>::value)
    {
      if (n < (T)0)
      {
        out.set((unsigned long long)0 - (unsigned long long)n, true);
        return out;
      }
    }
    out.set((unsigned long long)n, false);
    return out;
  }

  inline csInteger csInteger::operator&(const csInteger& other) const { return csBitTwo_z(*this, other, 0); }
  inline csInteger csInteger::operator|(const csInteger& other) const { return csBitTwo_z(*this, other, 1); }
  inline csInteger csInteger::operator^(const csInteger& other) const { return csBitTwo_z(*this, other, 2); }
  inline csInteger csInteger::operator~() const { return csBitNot_z(*this); }

  inline csInteger csInteger::operator<<(const csInteger& count) const
  {
    return csBitShl_z(*this, csBitCountOf_z(count));
  }

  inline csInteger csInteger::operator>>(const csInteger& count) const
  {
    return csBitShr_z(*this, csBitCountOf_z(count));
  }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger csInteger::operator&(T n) const { return *this & csBitsFromIntegral_z(n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger csInteger::operator|(T n) const { return *this | csBitsFromIntegral_z(n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger csInteger::operator^(T n) const { return *this ^ csBitsFromIntegral_z(n); }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger csInteger::operator<<(T count) const
  {
    if constexpr (std::is_signed<T>::value)
    {
      if (count < (T)0)
        csRaiseDomainError();
    }
    if ((unsigned long long)count > (unsigned long long)SIZE_MAX)
      csRaiseDomainError();
    return csBitShl_z(*this, (size_t)count);
  }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger csInteger::operator>>(T count) const
  {
    if constexpr (std::is_signed<T>::value)
    {
      if (count < (T)0)
        csRaiseDomainError();
    }
    if ((unsigned long long)count > (unsigned long long)SIZE_MAX)
      csRaiseDomainError();
    return csBitShr_z(*this, (size_t)count);
  }

  inline csInteger& csInteger::operator&=(const csInteger& other) { return *this = *this & other; }
  inline csInteger& csInteger::operator|=(const csInteger& other) { return *this = *this | other; }
  inline csInteger& csInteger::operator^=(const csInteger& other) { return *this = *this ^ other; }
  inline csInteger& csInteger::operator<<=(const csInteger& count) { return *this = *this << count; }
  inline csInteger& csInteger::operator>>=(const csInteger& count) { return *this = *this >> count; }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator&=(T n) { return *this = *this & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator|=(T n) { return *this = *this | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator^=(T n) { return *this = *this ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator<<=(T count) { return *this = *this << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csInteger& csInteger::operator>>=(T count) { return *this = *this >> count; }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csInteger operator&(T n, const csInteger& number) { return number & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csInteger operator|(T n, const csInteger& number) { return number | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csInteger operator^(T n, const csInteger& number) { return number ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csInteger operator<<(T n, const csInteger& count) { return csBitsFromIntegral_z(n) << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csInteger operator>>(T n, const csInteger& count) { return csBitsFromIntegral_z(n) >> count; }

  inline csRational csRational::operator&(const csRational& a) { return csRational(csInteger(*this) & csInteger(a)); }
  inline csRational csRational::operator|(const csRational& a) { return csRational(csInteger(*this) | csInteger(a)); }
  inline csRational csRational::operator^(const csRational& a) { return csRational(csInteger(*this) ^ csInteger(a)); }
  inline csRational csRational::operator~() { return csRational(~csInteger(*this)); }
  inline csRational csRational::operator<<(const csRational& count) { return csRational(csInteger(*this) << csInteger(count)); }
  inline csRational csRational::operator>>(const csRational& count) { return csRational(csInteger(*this) >> csInteger(count)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational csRational::operator&(T n) { return *this & csRational(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational csRational::operator|(T n) { return *this | csRational(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational csRational::operator^(T n) { return *this ^ csRational(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational csRational::operator<<(T count) { return csRational(csInteger(*this) << count); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational csRational::operator>>(T count) { return csRational(csInteger(*this) >> count); }
  inline csRational& csRational::operator&=(const csRational& a) { return *this = *this & a; }
  inline csRational& csRational::operator|=(const csRational& a) { return *this = *this | a; }
  inline csRational& csRational::operator^=(const csRational& a) { return *this = *this ^ a; }
  inline csRational& csRational::operator<<=(const csRational& count) { return *this = *this << count; }
  inline csRational& csRational::operator>>=(const csRational& count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational& csRational::operator&=(T n) { return *this = *this & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational& csRational::operator|=(T n) { return *this = *this | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational& csRational::operator^=(T n) { return *this = *this ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational& csRational::operator<<=(T count) { return *this = *this << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csRational& csRational::operator>>=(T count) { return *this = *this >> count; }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csRational operator&(T n, csRational number) { return number & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csRational operator|(T n, csRational number) { return number | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csRational operator^(T n, csRational number) { return number ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csRational operator<<(T n, csRational count) { return csRational(csBitsFromIntegral_z(n) << csInteger(count)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csRational operator>>(T n, csRational count) { return csRational(csBitsFromIntegral_z(n) >> csInteger(count)); }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csInteger operator+(T n, const csInteger& number) { return number + csInteger((long long)n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csInteger operator-(T n, const csInteger& number) { return csInteger((long long)n) - number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csInteger operator*(T n, const csInteger& number) { return number * csInteger((long long)n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csInteger operator/(T n, const csInteger& number) { return csInteger((long long)n) / number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csInteger operator%(T n, const csInteger& number) { return csInteger((long long)n) % number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator==(T n, const csInteger& number) { return number == csInteger((long long)n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator!=(T n, const csInteger& number) { return number != csInteger((long long)n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<(T n, const csInteger& number) { return csInteger((long long)n) < number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>(T n, const csInteger& number) { return csInteger((long long)n) > number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<=(T n, const csInteger& number) { return csInteger((long long)n) <= number; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>=(T n, const csInteger& number) { return csInteger((long long)n) >= number; }

/**
 * @brief Allocates an array of rationals.
 * @param nb Number of elements.
 * @return Pointer to the resulting rational or array.
 */
  csRational* csPtrAlloc_q(size_t nb);
/**
 * @brief Allocates an array of rationals.
 * @param nb Number of elements.
 * @param init Initial fill character.
 * @return Pointer to the resulting rational or array.
 */
  csRational* csPtrAlloc_q(size_t nb, csRational init);
/**
 * @brief Releases an array of rationals.
 * @param qn Array of rationals.
 * @param size Requested size.
 */
  void csPtrFree_q(csRational*& qn, size_t size);
/**
 * @brief Allocates an array of reals.
 * @param nb Number of elements.
 * @return Pointer to the resulting real or array.
 */
  csReal* csPtrAlloc_r(size_t nb);
/**
 * @brief Allocates an array of reals.
 * @param nb Number of elements.
 * @param init Initial fill character.
 * @return Pointer to the resulting real or array.
 */
  csReal* csPtrAlloc_r(size_t nb, csReal init);
/**
 * @brief Releases an array of reals.
 * @param rn Array of reals.
 * @param size Requested size.
 */
  void csPtrFree_r(csReal*& rn, size_t size);

  struct CSARITHMETIC_API csReal
  {
    char* mantissa=0;
    int exponent=0;
    bool sign = CS_POSITIVE_NUMBER;
    long precision=0;
    size_t mantSize;
    csReal(const char* mantissa="0", int exponent=0, bool sign=0);
/**
 * @brief Builds a real by repeating the mantissa.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the mantissa is repeated. A value below 1 yields zero.
 */
    csReal(const char* mantissa, int exponent, bool sign, int repeat);
/**
 * @brief Builds a real by repeating a section of the mantissa.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the section is repeated. A value below 1 yields zero.
 * @param pos Repeated section. Positive: from the first character through the pos-th, then the rest. Negative: from the pos-th character from the end through the last character, placed at the end.
 */
    csReal(const char* mantissa, int exponent, bool sign, int repeat, int pos);
/**
 * @brief Builds a real by repeating a slice of the mantissa.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the slice is repeated. A value below 1 yields zero.
 * @param length Length of the slice, in characters.
 * @param index Start index of the slice, from zero.
 */
    csReal(const char* mantissa, int exponent, bool sign, int repeat, int length, int index);
    csReal(unsigned long mantissa, int exponent=0, bool sign=0);
    csReal(long mantissa, int exponent=0);
/**
 * @brief Builds a real from a double.
 * @param value Value to convert to decimal.
 */
    csReal(double value);
    csReal(bool evaluate, const char* number);
    csReal(const csReal& a);
    csReal(csReal&& a) noexcept;
    csReal(const csInteger& number);
/**
 * @brief Initializes the object or the library tables.
 */
    void init();
    ~csReal();
/**
 * @brief Assigns a new value.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 */
    void set(const char* mantissa, int exponent, bool sign);
/**
 * @brief Assigns a repeated mantissa to an existing real.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the mantissa is repeated. A value below 1 yields zero.
 */
    void set(const char* mantissa, int exponent, bool sign, int repeat);
/**
 * @brief Assigns a repeated section of the mantissa to an existing real.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the section is repeated. A value below 1 yields zero.
 * @param pos Repeated section. Positive: from the first character through the pos-th, then the rest. Negative: from the pos-th character from the end through the last character, placed at the end.
 */
    void set(const char* mantissa, int exponent, bool sign, int repeat, int pos);
/**
 * @brief Assigns a repeated slice of the mantissa to an existing real.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 * @param repeat Number of times the slice is repeated. A value below 1 yields zero.
 * @param length Length of the slice, in characters.
 * @param index Start index of the slice, from zero.
 */
    void set(const char* mantissa, int exponent, bool sign, int repeat, int length, int index);
/**
 * @brief Assigns a new value.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 */
    void set(unsigned long mantissa, int exponent, bool sign);
/**
 * @brief Assigns a new value.
 * @param mantissa Decimal text of the mantissa.
 * @param exponent Decimal exponent.
 */
    void set(long mantissa, int exponent);
/**
 * @brief Assigns a new value.
 * @param evaluate Interprets the text as a number.
 * @param number Text of the number.
 */
    void set(bool evaluate, const char* number);
/**
 * @brief Sets the precision of this real.
 * @param precision Requested precision, in digits.
 */
    void setPrecision(int precision);
/**
 * @brief Forces the number of mantissa digits.
 * @param size Requested size.
 */
    void setDecimalPlaces(int size);
/**
 * @brief Increases the number of mantissa digits.
 * @param size Requested size.
 */
    void extendMantissa(size_t size);
/**
 * @brief Reduces the number of mantissa digits.
 * @param size Requested size.
 */
    void shortenMantissa(size_t size);
/**
 * @brief Reshapes the mantissa to the requested form.
 * @param newMantissaSize Parameter @p newMantissaSize.
 */
    void resizeMantissa(size_t newMantissaSize);
/**
 * @brief Removes cosmetic zeros from the mantissa.
 */
    void trimTrailingZeros();
/**
 * @brief Reduces the value to the requested size.
 * @param size Requested size.
 */
    void reduce(size_t size);
/**
 * @brief Returns the number of mantissa digits.
 * @return Computed value.
 */
    size_t digitCount();
/**
 * @brief Returns the absolute value.
 * @return Resulting real.
 */
    csReal abs();
/**
 * @brief Returns the absolute value.
 * @return Non-negative real.
 */
    csReal absolute() { return abs(); }
/**
 * @brief Reports whether the value is not zero.
 * @return True when the value is not zero.
 */
    bool isNonZero() { return !isZero(); }
/**
 * @brief Raises the real to an integer power.
 * A negative power takes the reciprocal. Zero to the power zero is one.
 * @param exponent Exponent.
 * @return Resulting real.
 */
    csReal power(long exponent)
    {
      if (exponent == 0)
        return csReal(1L);
      bool invert = exponent < 0;
      unsigned long long steps = invert ? (unsigned long long)0 - (unsigned long long)exponent : (unsigned long long)exponent;
      csReal base(*this);
      csReal result(1L);
      while (steps)
      {
        if (steps & 1ull)
          result = result * base;
        steps >>= 1;
        if (steps)
          base = base * base;
      }
      if (invert)
        result = csReal(1L) / result;
      return result;
    }
/**
 * @brief Returns the reciprocal.
 * Zero yields zero.
 * @return Reciprocal.
 */
    csReal reciprocal() { return csReal(1L) / *this; }
    csReal& operator+=(const csReal& a) { *this = *this + a; return *this; }
    csReal& operator-=(const csReal& a) { *this = *this - a; return *this; }
    csReal& operator*=(const csReal& a) { *this = *this * a; return *this; }
    csReal& operator/=(const csReal& a) { *this = *this / a; return *this; }
    csReal& operator+=(long a) { *this = *this + a; return *this; }
    csReal& operator-=(long a) { *this = *this - a; return *this; }
    csReal& operator*=(long a) { *this = *this * a; return *this; }
    csReal& operator/=(long a) { *this = *this / a; return *this; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal& operator+=(T a) { return *this += (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal& operator-=(T a) { return *this -= (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal& operator*=(T a) { return *this *= (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal& operator/=(T a) { return *this /= (long)a; }
    csReal operator+(const csReal& a);
    csReal operator-(const csReal& a);
    csReal operator*(const csReal& a);
    csReal operator/(const csReal& a);
    csReal operator+(long a);
    csReal operator-(long a);
    csReal operator*(long a);
/**
 * @brief Multiplies by a double, including values between 0 and 1.
 * @param a Decimal factor.
 * @return Resulting real.
 */
    csReal operator*(double a);
    csReal operator/(long a);
    csReal operator/(double a);
    csReal operator+(double a);
    csReal operator-(double a);
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal operator+(T a) { return (*this) + (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal operator-(T a) { return (*this) - (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal operator*(T a) { return (*this) * (long)a; }
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    csReal operator/(T a) { return (*this) / (long)a; }
/**
 * @brief Returns the integer quotient of division by @p n, truncated toward zero.
 * @param n Integer divisor.
 * @return Integer quotient, with a zero exponent.
 */
    csReal integerQuotient(long n);
/**
 * @brief Returns the integer part, truncated toward zero.
 * @return Integer part, with a zero exponent.
 */
    csReal integer();
/**
 * @brief Converts the real to double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Double value.
 */
    double toDouble() const;
/**
 * @brief Converts the real to long double.
 * The result is rounded to nearest. A value outside the range becomes infinite.
 * @return Long double value.
 */
    long double toLongDouble() const;
/**
 * @brief Converts the real to a long.
 * The fraction is dropped toward zero. A value outside the range stops at the limit of the type.
 * @return Long value.
 */
    long toLong() const;
/**
 * @brief Converts the real to a long long.
 * The fraction is dropped toward zero. A value outside the range stops at the limit of the type.
 * @return Long long value.
 */
    long long toLongLong() const;
/**
 * @brief Bitwise operators on the integer value.
 * The fraction is dropped toward zero, then the two's complement bits are used. The result is a real.
 * A shift count uses that same integer. A negative count, or a count that does not fit in size_t, raises csError.
 */
    csReal operator&(const csReal& a);
    csReal operator|(const csReal& a);
    csReal operator^(const csReal& a);
    csReal operator~();
    csReal operator<<(const csReal& count);
    csReal operator>>(const csReal& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal operator&(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal operator|(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal operator^(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal operator<<(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal operator>>(T count);
    csReal& operator&=(const csReal& a);
    csReal& operator|=(const csReal& a);
    csReal& operator^=(const csReal& a);
    csReal& operator<<=(const csReal& count);
    csReal& operator>>=(const csReal& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal& operator&=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal& operator|=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal& operator^=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal& operator<<=(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csReal& operator>>=(T count);
    csReal operator-() const;
    csReal& operator=(csReal a);
    void operator=(long a);
    void operator=(double a);
    template<class T, typename std::enable_if<std::is_integral<T>::value && !std::is_same<T, long>::value, int>::type = 0>
    void operator=(T a) { *this = (long)a; }
    void operator=(const char* a);
    bool operator==(const csReal& a);
    bool operator!=(const csReal& a);
    bool operator>(const csReal& a);
    bool operator<(const csReal& a);
    bool operator>=(const csReal& a);
    bool operator<=(const csReal& a);
    bool operator==(long a);
    bool operator!=(long a);
    bool operator>(long a);
    bool operator>=(long a);
    bool operator<(long a);
    bool operator<=(long a);
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator==(T a) { return *this == csReal((double)a); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator!=(T a) { return *this != csReal((double)a); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator>(T a) { return *this > csReal((double)a); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator>=(T a) { return *this >= csReal((double)a); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator<(T a) { return *this < csReal((double)a); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    bool operator<=(T a) { return *this <= csReal((double)a); }

/**
 * @brief Exact rational, numerator and denominator in limbs.
 */
    operator csRational() const;
    friend CSARITHMETIC_API std::ostream& operator<<(std::ostream& os, const csReal& a);
/**
 * @brief Copies the value.
 * @param a First operand.
 */
    void copy(const csReal& a);
/**
 * @brief Sets the real to zero.
 * @return True when the condition holds.
 */
    bool isZero();
/**
 * @brief Returns the stored sign, without testing for zero.
 * @return True when the negative flag is set.
 */
    bool negativeSign() const { return sign == CS_NEGATIVE_NUMBER; }
/**
 * @brief Reports whether the value is strictly negative.
 * @return True when the sign is negative and the value is not zero.
 */
    bool isNegative() { return negativeSign() && !isZero(); }
/**
 * @brief Prints the value.
 * @param title Title printed before the values.
 */
    void print(const char* title);
/**
 * @brief Prints the value with an extended format.
 * @param title Title printed before the values.
 */
    void printScientific(const char* title);
/**
 * @brief Returns a section of the mantissa.
 * @param first First index, inclusive.
 * @param last Last index, exclusive.
 * @return Resulting real.
 */
    csReal mantissaSection(size_t first, size_t last);
/**
 * @brief Assigns another real to this object.
 * @param a First operand.
 */
    void copyFrom(const csReal& a);
/**
 * @brief Assigns a new value.
 * @param id Index of the element.
 * @param digit Digit to write.
 */
    void setDigit(size_t id, char digit);
/**
 * @brief Assigns the integer part.
 * @param id Index of the element.
 * @param digit Digit to write.
 */
    void setIntegerDigit(size_t id, char digit);
/**
 * @brief Assigns the fractional part.
 * @param id Index of the element.
 * @param digit Digit to write.
 */
    void setFractionalDigit(size_t id, char digit);
/**
 * @brief Sets a power of ten.
 * @param power Power of ten.
 */
    void setPowerOfTen(long power);
/**
 * @brief Draws a random value.
 * @param nDigits Number of digits.
 * @param digitMin Argument @p digitMin.
 * @param digitMax Argument @p digitMax.
 * @param exponent Decimal exponent.
 * @param sign Sign. Zero when the number is positive.
 */
    void random(size_t nDigits, char digitMin=0, char digitMax=9, long exponent=0, bool sign=0);
/**
 * @brief Fills the real with a random value between two bounds.
 * The value lies on the grid @p lowerBound + k * 10^@p exponent. When every digit from 0 to 9 is allowed, k is uniform.
 * @param lowerBound Lower bound.
 * @param upperBound Upper bound.
 * @param digitMin Smallest digit of k, from 0 to 9.
 * @param digitMax Largest digit of k, from 0 to 9.
 * @param exponent Decimal exponent of the step.
 */
    void random(const csReal& lowerBound, const csReal& upperBound, char digitMin=0, char digitMax=9, long exponent=0);
/**
 * @brief Counts the significant zeros of the mantissa.
 * @param initialPos Parameter @p initialPos.
 * @return Computed value.
 */
    size_t significantZeroCount(size_t initialPos=0);
/**
 * @brief Releases the memory held by the object.
 */
    void clear();

    [[deprecated("use setDecimalPlaces")]]
    void forcePrecision(int size) { setDecimalPlaces(size); }
    [[deprecated("use extendMantissa")]]
    void increaseShape(size_t size) { extendMantissa(size); }
    [[deprecated("use shortenMantissa")]]
    void decreaseShape(size_t size) { shortenMantissa(size); }
    [[deprecated("use resizeMantissa")]]
    void reshape(size_t newMantissaSize) { resizeMantissa(newMantissaSize); }
    [[deprecated("use trimTrailingZeros")]]
    void shapeOutZeros() { trimTrailingZeros(); }
    [[deprecated("use digitCount")]]
    size_t getDigitNumber() { return digitCount(); }
    [[deprecated("use isZero")]]
    bool equalZero() { return isZero(); }
    [[deprecated("use printScientific")]]
    void print2(const char* title) { printScientific(title); }
    [[deprecated("use mantissaSection")]]
    csReal getMantissaSection(size_t first, size_t last) { return mantissaSection(first, last); }
    [[deprecated("use copyFrom")]]
    void assign(const csReal& a) { copyFrom(a); }
    [[deprecated("use setDigit")]]
    void set(size_t id, char digit) { setDigit(id, digit); }
    [[deprecated("use setIntegerDigit")]]
    void setInt(size_t id, char digit) { setIntegerDigit(id, digit); }
    [[deprecated("use setFractionalDigit")]]
    void setDec(size_t id, char digit) { setFractionalDigit(id, digit); }
    [[deprecated("use setPowerOfTen")]]
    void setAsTenPower(long power) { setPowerOfTen(power); }
    [[deprecated("use significantZeroCount")]]
    size_t significantZerosCount(size_t initialPos = 0) { return significantZeroCount(initialPos); }
  };

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csReal operator+(T n, csReal a) { return a + n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csReal operator-(T n, csReal a) { return csReal((long)n) - a; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csReal operator*(T n, csReal a) { return a * n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE csReal operator/(T n, csReal a) { return csReal((long)n) / a; }
  CS_FORCE_INLINE csReal operator+(double n, csReal a) { return a + n; }
  CS_FORCE_INLINE csReal operator-(double n, csReal a) { return csReal(n) - a; }
  CS_FORCE_INLINE csReal operator*(double n, csReal a) { return a * n; }
  CS_FORCE_INLINE csReal operator/(double n, csReal a) { return csReal(n) / a; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator==(T n, csReal a) { return a == n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator!=(T n, csReal a) { return a != n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<(T n, csReal a) { return a > n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>(T n, csReal a) { return a < n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<=(T n, csReal a) { return a >= n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>=(T n, csReal a) { return a <= n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator==(T n, csReal a) { return a == n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator!=(T n, csReal a) { return a != n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<(T n, csReal a) { return a > n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>(T n, csReal a) { return a < n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator<=(T n, csReal a) { return a >= n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_FORCE_INLINE bool operator>=(T n, csReal a) { return a <= n; }

/**
 * @brief Complex number a + bi. Both parts are reals.
 * The sign of each part is read on that part: real.negativeSign(), imag.isNegative().
 * Division by zero yields zero, as for the integer.
 */
  struct csComplex
  {
    csReal real;
    csReal imag;

    csComplex() = default;
    csComplex(const csComplex&) = default;
    csComplex(csComplex&&) noexcept = default;
    csComplex(const csReal& re) : real(re), imag((long)0) {}
    csComplex(const csReal& re, const csReal& im) : real(re), imag(im) {}
    csComplex(const csInteger& re) : real(csReal(re)), imag(0L) {}
    csComplex(const csInteger& re, const csInteger& im) : real(csReal(re)), imag(csReal(im)) {}
    csComplex(const csRational& re);
    csComplex(const csRational& re, const csRational& im);
    csComplex(const csComplex_q& value);
    operator csReal() const { return real; }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex(T re) : real((long)re), imag((long)0) {}
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex(T re) : real((double)re), imag((long)0) {}
    template<class T, class U, typename std::enable_if<std::is_integral<T>::value && std::is_integral<U>::value, int>::type = 0>
    csComplex(T re, U im) : real((long)re), imag((long)im) {}
    template<class T, class U, typename std::enable_if<(std::is_floating_point<T>::value || std::is_floating_point<U>::value) && (std::is_arithmetic<T>::value && std::is_arithmetic<U>::value), int>::type = 0>
    csComplex(T re, U im) : real((double)re), imag((double)im) {}

/**
 * @brief Assigns both parts.
 */
    void set(const csReal& re, const csReal& im)
    {
      real = re;
      imag = im;
    }
/**
 * @brief Assigns two integers.
 */
    void set(long re, long im)
    {
      real = re;
      imag = im;
    }
/**
 * @brief Assigns two machine decimals.
 */
    void set(double re, double im)
    {
      real = re;
      imag = im;
    }
/**
 * @brief Copies the value.
 */
    void copy(const csComplex& other)
    {
      real = other.real;
      imag = other.imag;
    }
/**
 * @brief Releases the memory of both parts.
 */
    void clear()
    {
      real.clear();
      imag.clear();
    }
/**
 * @brief Reports whether both parts are zero.
 */
    bool isZero()
    {
      return real.isZero() && imag.isZero();
    }
/**
 * @brief Reports whether the value is not zero.
 * @return True when at least one part is not zero.
 */
    bool isNonZero() { return !isZero(); }
/**
 * @brief Returns the integer part of each component, truncated toward zero.
 * @return Complex value with an integer real part and an integer imaginary part.
 */
    csComplex integer() { return csComplex(real.integer(), imag.integer()); }
/**
 * @brief Returns the integer quotient of each part by @p n.
 * @param n Integer divisor.
 * @return Complex quotient.
 */
    csComplex integerQuotient(long n) { return csComplex(real.integerQuotient(n), imag.integerQuotient(n)); }
/**
 * @brief Sets the value to a power of ten on the real axis.
 * @param power Power of ten.
 */
    void setPowerOfTen(long power)
    {
      real.setPowerOfTen(power);
      imag = 0L;
    }
/**
 * @brief Copies the value.
 * @param other Source value.
 */
    void copyFrom(const csComplex& other) { copy(other); }
/**
 * @brief Prints each part in scientific form.
 * @param title Title printed before each part.
 */
    void printScientific(const char* title)
    {
      real.printScientific(title);
      imag.printScientific(title);
    }
/**
 * @brief Reports whether the imaginary part is zero.
 */
    bool isReal()
    {
      return imag.isZero();
    }
/**
 * @brief Reports whether the real part is zero.
 */
    bool isImaginary()
    {
      return real.isZero();
    }
/**
 * @brief Returns the conjugate a - bi.
 */
    csComplex conjugate()
    {
      csComplex result;
      result.real = real;
      result.imag = -imag;
      return result;
    }
/**
 * @brief Returns the squared modulus, a² + b².
 */
    csReal norm()
    {
      return real * real + imag * imag;
    }
/**
 * @brief Returns the modulus.
 */
    csReal abs();
/**
 * @brief Returns the modulus.
 * @return Non-negative real.
 */
    csReal absolute() { return abs(); }
/**
 * @brief Returns the imaginary unit.
 */
    static csComplex imaginaryUnit()
    {
      return csComplex((long)0, (long)1);
    }
/**
 * @brief Converts the complex value to complex<double>.
 * Each part is rounded to nearest. A part outside the range becomes infinite.
 * @return Complexe machine.
 */
    std::complex<double> toDouble() const
    {
      return std::complex<double>(real.toDouble(), imag.toDouble());
    }
/**
 * @brief Converts the complex value to complex<long double>.
 * Each part is rounded to nearest. A part outside the range becomes infinite.
 * @return Complexe machine.
 */
    std::complex<long double> toLongDouble() const
    {
      return std::complex<long double>(real.toLongDouble(), imag.toLongDouble());
    }
/**
 * @brief Converts the complex value to complex<long>.
 * The fraction of each part is dropped toward zero. A part outside the range stops at the limit of the type.
 * @return Complex value of long integers.
 */
    std::complex<long> toLong() const
    {
      return std::complex<long>(real.toLong(), imag.toLong());
    }
/**
 * @brief Converts the complex value to complex<long long>.
 * The fraction of each part is dropped toward zero. A part outside the range stops at the limit of the type.
 * @return Complex value of long long integers.
 */
    std::complex<long long> toLongLong() const
    {
      return std::complex<long long>(real.toLongLong(), imag.toLongLong());
    }
/**
 * @brief Fills both parts with independent random values.
 * Each part is drawn like a real: same digits, same exponent. Each part has its own sign.
 * @param nDigits Number of digits in each part.
 * @param digitMin Smallest digit, from 0 to 9.
 * @param digitMax Largest digit, from 0 to 9.
 * @param exponent Decimal exponent.
 * @param signReal Sign of the real part. Zero when that part is positive.
 * @param signImag Sign of the imaginary part. Zero when that part is positive.
 */
    void random(size_t nDigits, char digitMin=0, char digitMax=9, long exponent=0, bool signReal=0, bool signImag=0)
    {
      real.random(nDigits, digitMin, digitMax, exponent, signReal);
      imag.random(nDigits, digitMin, digitMax, exponent, signImag);
    }
/**
 * @brief Fills both parts with random reals between two bounds.
 * Each part stays between the matching parts of the bounds, on the grid of step 10^@p exponent.
 * @param lowerBound Complex lower bound.
 * @param upperBound Complex upper bound.
 * @param digitMin Smallest digit of the offset, from 0 to 9.
 * @param digitMax Largest digit of the offset, from 0 to 9.
 * @param exponent Decimal exponent of the step.
 */
    void random(const csComplex& lowerBound, const csComplex& upperBound, char digitMin=0, char digitMax=9, long exponent=0)
    {
      real.random(lowerBound.real, upperBound.real, digitMin, digitMax, exponent);
      imag.random(lowerBound.imag, upperBound.imag, digitMin, digitMax, exponent);
    }

    csComplex operator+(const csComplex& other)
    {
      csComplex result(*this);
      result += other;
      return result;
    }
    csComplex operator-(const csComplex& other)
    {
      csComplex result(*this);
      result -= other;
      return result;
    }
    csComplex operator*(const csComplex& other)
    {
      csComplex result(*this);
      result *= other;
      return result;
    }
    csComplex operator/(const csComplex& other)
    {
      csComplex result(*this);
      result /= other;
      return result;
    }
    csComplex operator+(const csReal& other)
    {
      csComplex result(*this);
      result += other;
      return result;
    }
    csComplex operator-(const csReal& other)
    {
      csComplex result(*this);
      result -= other;
      return result;
    }
    csComplex operator*(const csReal& other)
    {
      csComplex result(*this);
      result *= other;
      return result;
    }
    csComplex operator/(const csReal& other)
    {
      csComplex result(*this);
      result /= other;
      return result;
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator+(T other) { return *this + csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator-(T other) { return *this - csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator*(T other) { return *this * csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator/(T other) { return *this / csReal((long)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex operator+(T other) { return *this + csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex operator-(T other) { return *this - csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex operator*(T other) { return *this * csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex operator/(T other) { return *this / csReal((double)other); }

    csComplex operator-()
    {
      csComplex result;
      result.real = -real;
      result.imag = -imag;
      return result;
    }
    csComplex& operator+=(const csComplex& other)
    {
      real = real + other.real;
      imag = imag + other.imag;
      return *this;
    }
    csComplex& operator-=(const csComplex& other)
    {
      real = real - other.real;
      imag = imag - other.imag;
      return *this;
    }
    csComplex& operator*=(const csComplex& other)
    {
      csReal a = real;
      csReal b = imag;
      csReal c = other.real;
      csReal d = other.imag;
      real = a * c - b * d;
      imag = a * d + b * c;
      return *this;
    }
    csComplex& operator/=(const csComplex& other)
    {
      csReal c = other.real;
      csReal d = other.imag;
      if (c.isZero() && d.isZero())
        csRaiseDivisionByZero();
      csReal a = real;
      csReal b = imag;
      csReal den = c * c + d * d;
      real = (a * c + b * d) / den;
      imag = (b * c - a * d) / den;
      return *this;
    }
    csComplex& operator+=(const csReal& other)
    {
      real = real + other;
      return *this;
    }
    csComplex& operator-=(const csReal& other)
    {
      real = real - other;
      return *this;
    }
    csComplex& operator*=(const csReal& other)
    {
      real = real * other;
      imag = imag * other;
      return *this;
    }
    csComplex& operator/=(const csReal& other)
    {
      csReal den = other;
      if (den.isZero())
        csRaiseDivisionByZero();
      real = real / den;
      imag = imag / den;
      return *this;
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator+=(T other) { return *this += csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator-=(T other) { return *this -= csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator*=(T other) { return *this *= csReal((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator/=(T other) { return *this /= csReal((long)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex& operator+=(T other) { return *this += csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex& operator-=(T other) { return *this -= csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex& operator*=(T other) { return *this *= csReal((double)other); }
    template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
    csComplex& operator/=(T other) { return *this /= csReal((double)other); }

    csComplex& operator=(const csComplex& other)
    {
      real = other.real;
      imag = other.imag;
      return *this;
    }
    csComplex& operator=(csComplex&& other) noexcept
    {
      real = std::move(other.real);
      imag = std::move(other.imag);
      return *this;
    }
    void operator=(const csReal& other)
    {
      real = other;
      imag = (long)0;
    }
    void operator=(long other)
    {
      real = other;
      imag = (long)0;
    }
    void operator=(double other)
    {
      real = other;
      imag = (long)0;
    }

    bool operator==(const csComplex& other)
    {
      return real == other.real && imag == other.imag;
    }
    bool operator!=(const csComplex& other)
    {
      return !(*this == other);
    }
    bool operator==(const csReal& other)
    {
      return imag.isZero() && real == other;
    }
    bool operator!=(const csReal& other)
    {
      return !(*this == other);
    }
    template<class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
    bool operator==(T other)
    {
      if constexpr (std::is_integral<T>::value)
        return *this == csReal((long)other);
      else
        return *this == csReal((double)other);
    }
    template<class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
    bool operator!=(T other)
    {
      return !(*this == other);
    }
/**
 * @brief Integer power. 0^0 is 1. A negative exponent takes the reciprocal.
 */
    csComplex power(long exponent)
    {
      if (exponent == 0)
        return csComplex((long)1);
      bool invert = exponent < 0;
      unsigned long long steps = invert ? (unsigned long long)(-(exponent + 1)) + 1ull : (unsigned long long)exponent;
      csComplex base(*this);
      csComplex result((long)1);
      while (steps)
      {
        if (steps & 1ull)
          result *= base;
        steps >>= 1;
        if (steps)
          base *= base;
      }
      if (invert)
        result = csComplex((long)1) / result;
      return result;
    }
/**
 * @brief Returns the reciprocal.
 */
    csComplex reciprocal()
    {
      return csComplex((long)1) / *this;
    }
/**
 * @brief Prints the value.
 * @param title Title printed before the values.
 */
    CSARITHMETIC_API void print(const char* title);
/**
 * @brief Bitwise operators on each part.
 * Each part uses the integer value of that part, in two's complement. The fraction of a part is dropped toward zero.
 * A shift moves both parts by the integer value of the count.
 */
    csComplex operator&(const csComplex& other);
    csComplex operator|(const csComplex& other);
    csComplex operator^(const csComplex& other);
    csComplex operator~();
    csComplex operator<<(const csComplex& count);
    csComplex operator>>(const csComplex& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator&(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator|(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator^(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator<<(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex operator>>(T count);
    csComplex& operator&=(const csComplex& other);
    csComplex& operator|=(const csComplex& other);
    csComplex& operator^=(const csComplex& other);
    csComplex& operator<<=(const csComplex& count);
    csComplex& operator>>=(const csComplex& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator&=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator|=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator^=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator<<=(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex& operator>>=(T count);
    friend CSARITHMETIC_API std::ostream& operator<<(std::ostream& os, const csComplex& value);
  };

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator+(T n, csComplex value) { return value + n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator-(T n, csComplex value) { return csComplex((long)n) - value; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator*(T n, csComplex value) { return value * n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator/(T n, csComplex value) { return csComplex((long)n) / value; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_INLINE csComplex operator+(T n, csComplex value) { return value + n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_INLINE csComplex operator-(T n, csComplex value) { return csComplex((double)n) - value; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_INLINE csComplex operator*(T n, csComplex value) { return value * n; }
  template<class T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
  CS_INLINE csComplex operator/(T n, csComplex value) { return csComplex((double)n) / value; }
  CS_INLINE csComplex operator+(const csReal& n, csComplex value) { return value + n; }
  CS_INLINE csComplex operator-(const csReal& n, csComplex value) { return csComplex(n) - value; }
  CS_INLINE csComplex operator*(const csReal& n, csComplex value) { return value * n; }
  CS_INLINE csComplex operator/(const csReal& n, csComplex value) { return csComplex(n) / value; }
  template<class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
  CS_INLINE bool operator==(T n, csComplex value) { return value == n; }
  template<class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
  CS_INLINE bool operator!=(T n, csComplex value) { return value != n; }
  CS_INLINE bool operator==(const csReal& n, csComplex value) { return value == n; }
  CS_INLINE bool operator!=(const csReal& n, csComplex value) { return value != n; }

/**
 * @brief Complex number a + bi. Both parts are exact rationals.
 * The sign of each part is read on that part: real.negativeSign(), imag.isNegative().
 * Division by zero yields zero. The squared modulus stays rational; the modulus itself is a real.
 */
  struct csComplex_q
  {
    csRational real;
    csRational imag;

    csComplex_q() = default;
    csComplex_q(const csComplex_q&) = default;
    csComplex_q(csComplex_q&&) noexcept = default;
    csComplex_q(const csRational& re) : real(re), imag((long)0) {}
    csComplex_q(const csRational& re, const csRational& im) : real(re), imag(im) {}
    csComplex_q(const csInteger& re) : real(re.toRational()), imag((long)0) {}
    csComplex_q(const csInteger& re, const csInteger& im) : real(re.toRational()), imag(im.toRational()) {}
    csComplex_q(const csReal& re);
    csComplex_q(const csReal& re, const csReal& im);
    csComplex_q(const csComplex& value);
    operator csRational() const { return real; }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q(T re) : real((long)re), imag((long)0) {}
    template<class T, class U, typename std::enable_if<std::is_integral<T>::value && std::is_integral<U>::value, int>::type = 0>
    csComplex_q(T re, U im) : real((long)re), imag((long)im) {}

  private:
    csRational negated(csRational value)
    {
      return csRational((long)0) - value;
    }
  public:
/**
 * @brief Assigns both parts.
 */
    void set(const csRational& re, const csRational& im)
    {
      real = re;
      imag = im;
    }
/**
 * @brief Assigns two integers.
 */
    void set(long re, long im)
    {
      real = re;
      imag = im;
    }
/**
 * @brief Copies the value.
 */
    void copy(const csComplex_q& other)
    {
      real = other.real;
      imag = other.imag;
    }
/**
 * @brief Releases the memory of both parts.
 */
    void clear()
    {
      real.clear();
      imag.clear();
    }
/**
 * @brief Reports whether both parts are zero.
 */
    bool isZero()
    {
      return real.isZero() && imag.isZero();
    }
/**
 * @brief Reports whether the value is not zero.
 * @return True when at least one part is not zero.
 */
    bool isNonZero() { return !isZero(); }
/**
 * @brief Returns the integer part of each component, truncated toward zero.
 * @return Rational complex with an integer real part and an integer imaginary part.
 */
    csComplex_q integer() { return csComplex_q(real.integer(), imag.integer()); }
/**
 * @brief Returns the integer quotient of each part by @p n.
 * @param n Integer divisor.
 * @return Rational complex quotient.
 */
    csComplex_q integerQuotient(long n) { return csComplex_q(real.integerQuotient(n), imag.integerQuotient(n)); }
/**
 * @brief Sets the value to a power of ten on the real axis.
 * @param power Power of ten.
 */
    void setPowerOfTen(long power)
    {
      real.setPowerOfTen(power);
      imag = (long)0;
    }
/**
 * @brief Copies the value.
 * @param other Source value.
 */
    void copyFrom(const csComplex_q& other) { copy(other); }
/**
 * @brief Returns the modulus.
 * @return Non-negative real.
 */
    csReal absolute() { return abs(); }
/**
 * @brief Prints each part in scientific form.
 * @param title Title printed before each part.
 */
    void printScientific(const char* title)
    {
      real.printScientific(title);
      imag.printScientific(title);
    }
/**
 * @brief Reports whether the imaginary part is zero.
 */
    bool isReal()
    {
      return imag.isZero();
    }
/**
 * @brief Reports whether the real part is zero.
 */
    bool isImaginary()
    {
      return real.isZero();
    }
/**
 * @brief Returns the conjugate a - bi.
 */
    csComplex_q conjugate()
    {
      csComplex_q result;
      result.real = real;
      result.imag = negated(imag);
      return result;
    }
/**
 * @brief Returns the squared modulus, a² + b², as an exact rational.
 */
    csRational norm()
    {
      return real * real + imag * imag;
    }
/**
 * @brief Returns the modulus as a real.
 */
    csReal abs();
/**
 * @brief Returns the imaginary unit.
 */
    static csComplex_q imaginaryUnit()
    {
      return csComplex_q((long)0, (long)1);
    }

    csComplex_q operator+(const csComplex_q& other)
    {
      csComplex_q result(*this);
      result += other;
      return result;
    }
    csComplex_q operator-(const csComplex_q& other)
    {
      csComplex_q result(*this);
      result -= other;
      return result;
    }
    csComplex_q operator*(const csComplex_q& other)
    {
      csComplex_q result(*this);
      result *= other;
      return result;
    }
    csComplex_q operator/(const csComplex_q& other)
    {
      csComplex_q result(*this);
      result /= other;
      return result;
    }
    csComplex_q operator+(const csRational& other)
    {
      csComplex_q result(*this);
      result += other;
      return result;
    }
    csComplex_q operator-(const csRational& other)
    {
      csComplex_q result(*this);
      result -= other;
      return result;
    }
    csComplex_q operator*(const csRational& other)
    {
      csComplex_q result(*this);
      result *= other;
      return result;
    }
    csComplex_q operator/(const csRational& other)
    {
      csComplex_q result(*this);
      result /= other;
      return result;
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator+(T other) { return *this + csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator-(T other) { return *this - csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator*(T other) { return *this * csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator/(T other) { return *this / csRational((long)other); }

    csComplex_q operator-()
    {
      csComplex_q result;
      result.real = negated(real);
      result.imag = negated(imag);
      return result;
    }
    csComplex_q& operator+=(const csComplex_q& other)
    {
      real = real + other.real;
      imag = imag + other.imag;
      return *this;
    }
    csComplex_q& operator-=(const csComplex_q& other)
    {
      real = real - other.real;
      imag = imag - other.imag;
      return *this;
    }
    csComplex_q& operator*=(const csComplex_q& other)
    {
      csRational a = real;
      csRational b = imag;
      csRational c = other.real;
      csRational d = other.imag;
      real = a * c - b * d;
      imag = a * d + b * c;
      return *this;
    }
    csComplex_q& operator/=(const csComplex_q& other)
    {
      csRational c = other.real;
      csRational d = other.imag;
      if (c.isZero() && d.isZero())
        csRaiseDivisionByZero();
      csRational a = real;
      csRational b = imag;
      csRational den = c * c + d * d;
      real = (a * c + b * d) / den;
      imag = (b * c - a * d) / den;
      return *this;
    }
    csComplex_q& operator+=(const csRational& other)
    {
      real = real + other;
      return *this;
    }
    csComplex_q& operator-=(const csRational& other)
    {
      real = real - other;
      return *this;
    }
    csComplex_q& operator*=(const csRational& other)
    {
      real = real * other;
      imag = imag * other;
      return *this;
    }
    csComplex_q& operator/=(const csRational& other)
    {
      csRational den = other;
      if (den.isZero())
        csRaiseDivisionByZero();
      real = real / den;
      imag = imag / den;
      return *this;
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator+=(T other) { return *this += csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator-=(T other) { return *this -= csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator*=(T other) { return *this *= csRational((long)other); }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator/=(T other) { return *this /= csRational((long)other); }

    csComplex_q& operator=(const csComplex_q& other)
    {
      real = other.real;
      imag = other.imag;
      return *this;
    }
    csComplex_q& operator=(csComplex_q&& other) noexcept
    {
      real = std::move(other.real);
      imag = std::move(other.imag);
      return *this;
    }
    void operator=(const csRational& other)
    {
      real = other;
      imag = (long)0;
    }
    void operator=(long other)
    {
      real = other;
      imag = (long)0;
    }

    bool operator==(const csComplex_q& other)
    {
      return real == other.real && imag == other.imag;
    }
    bool operator!=(const csComplex_q& other)
    {
      return !(*this == other);
    }
    bool operator==(const csRational& other)
    {
      return imag.isZero() && real == other;
    }
    bool operator!=(const csRational& other)
    {
      return !(*this == other);
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    bool operator==(T other)
    {
      return *this == csRational((long)other);
    }
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    bool operator!=(T other)
    {
      return !(*this == other);
    }
/**
 * @brief Integer power. 0^0 is 1. A negative exponent takes the reciprocal.
 */
    csComplex_q power(long exponent)
    {
      if (exponent == 0)
        return csComplex_q((long)1);
      bool invert = exponent < 0;
      unsigned long long steps = invert ? (unsigned long long)(-(exponent + 1)) + 1ull : (unsigned long long)exponent;
      csComplex_q base(*this);
      csComplex_q result((long)1);
      while (steps)
      {
        if (steps & 1ull)
          result *= base;
        steps >>= 1;
        if (steps)
          base *= base;
      }
      if (invert)
        result = csComplex_q((long)1) / result;
      return result;
    }
/**
 * @brief Returns the reciprocal.
 */
    csComplex_q reciprocal()
    {
      return csComplex_q((long)1) / *this;
    }
/**
 * @brief Converts the rational complex to complex<double>.
 * Each part is rounded to nearest. A part outside the range becomes infinite.
 * @return Complexe machine.
 */
    std::complex<double> toDouble() const
    {
      return std::complex<double>(real.toDouble(), imag.toDouble());
    }
/**
 * @brief Converts the rational complex to complex<long double>.
 * Each part is rounded to nearest. A part outside the range becomes infinite.
 * @return Complexe machine.
 */
    std::complex<long double> toLongDouble() const
    {
      return std::complex<long double>(real.toLongDouble(), imag.toLongDouble());
    }
/**
 * @brief Converts the rational complex to complex<long>.
 * The fraction of each part is dropped toward zero. A part outside the range stops at the limit of the type.
 * @return Complex value of long integers.
 */
    std::complex<long> toLong() const
    {
      return std::complex<long>(real.toLong(), imag.toLong());
    }
/**
 * @brief Converts the rational complex to complex<long long>.
 * The fraction of each part is dropped toward zero. A part outside the range stops at the limit of the type.
 * @return Complex value of long long integers.
 */
    std::complex<long long> toLongLong() const
    {
      return std::complex<long long>(real.toLongLong(), imag.toLongLong());
    }
/**
 * @brief Fills both parts with independent random rationals.
 * Each part is drawn like a rational: same digits, same exponent. Each part has its own sign.
 * @param nDigits Number of digits in each part.
 * @param digitMin Smallest digit, from 0 to 9.
 * @param digitMax Largest digit, from 0 to 9.
 * @param exponent Decimal exponent.
 * @param signReal Sign of the real part. Zero when that part is positive.
 * @param signImag Sign of the imaginary part. Zero when that part is positive.
 */
    void random(size_t nDigits, char digitMin=0, char digitMax=9, long exponent=0, bool signReal=0, bool signImag=0)
    {
      real.random(nDigits, digitMin, digitMax, exponent, signReal);
      imag.random(nDigits, digitMin, digitMax, exponent, signImag);
    }
/**
 * @brief Fills both parts with random rationals between two bounds.
 * Each part stays between the matching parts of the bounds, on the grid of step 10^@p exponent.
 * @param lowerBound Complex lower bound.
 * @param upperBound Complex upper bound.
 * @param digitMin Smallest digit of the offset, from 0 to 9.
 * @param digitMax Largest digit of the offset, from 0 to 9.
 * @param exponent Decimal exponent of the step.
 */
    void random(const csComplex_q& lowerBound, const csComplex_q& upperBound, char digitMin=0, char digitMax=9, long exponent=0)
    {
      real.random(lowerBound.real, upperBound.real, digitMin, digitMax, exponent);
      imag.random(lowerBound.imag, upperBound.imag, digitMin, digitMax, exponent);
    }
/**
 * @brief Prints the value.
 * @param title Title printed before the values.
 */
    CSARITHMETIC_API void print(const char* title);
/**
 * @brief Bitwise operators on each part.
 * Each part uses the integer value of that part, in two's complement. The fraction of a part is dropped toward zero.
 * A shift moves both parts by the integer value of the count.
 */
    csComplex_q operator&(const csComplex_q& other);
    csComplex_q operator|(const csComplex_q& other);
    csComplex_q operator^(const csComplex_q& other);
    csComplex_q operator~();
    csComplex_q operator<<(const csComplex_q& count);
    csComplex_q operator>>(const csComplex_q& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator&(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator|(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator^(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator<<(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q operator>>(T count);
    csComplex_q& operator&=(const csComplex_q& other);
    csComplex_q& operator|=(const csComplex_q& other);
    csComplex_q& operator^=(const csComplex_q& other);
    csComplex_q& operator<<=(const csComplex_q& count);
    csComplex_q& operator>>=(const csComplex_q& count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator&=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator|=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator^=(T n);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator<<=(T count);
    template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
    csComplex_q& operator>>=(T count);
    friend CSARITHMETIC_API std::ostream& operator<<(std::ostream& os, csComplex_q value);
  };

  inline csReal csReal::operator&(const csReal& a) { return csReal(csInteger(*this) & csInteger(a)); }
  inline csReal csReal::operator|(const csReal& a) { return csReal(csInteger(*this) | csInteger(a)); }
  inline csReal csReal::operator^(const csReal& a) { return csReal(csInteger(*this) ^ csInteger(a)); }
  inline csReal csReal::operator~() { return csReal(~csInteger(*this)); }
  inline csReal csReal::operator<<(const csReal& count) { return csReal(csInteger(*this) << csInteger(count)); }
  inline csReal csReal::operator>>(const csReal& count) { return csReal(csInteger(*this) >> csInteger(count)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal csReal::operator&(T n) { return *this & csReal(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal csReal::operator|(T n) { return *this | csReal(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal csReal::operator^(T n) { return *this ^ csReal(csBitsFromIntegral_z(n)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal csReal::operator<<(T count) { return csReal(csInteger(*this) << count); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal csReal::operator>>(T count) { return csReal(csInteger(*this) >> count); }
  inline csReal& csReal::operator&=(const csReal& a) { return *this = *this & a; }
  inline csReal& csReal::operator|=(const csReal& a) { return *this = *this | a; }
  inline csReal& csReal::operator^=(const csReal& a) { return *this = *this ^ a; }
  inline csReal& csReal::operator<<=(const csReal& count) { return *this = *this << count; }
  inline csReal& csReal::operator>>=(const csReal& count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal& csReal::operator&=(T n) { return *this = *this & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal& csReal::operator|=(T n) { return *this = *this | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal& csReal::operator^=(T n) { return *this = *this ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal& csReal::operator<<=(T count) { return *this = *this << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csReal& csReal::operator>>=(T count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csReal operator&(T n, csReal number) { return number & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csReal operator|(T n, csReal number) { return number | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csReal operator^(T n, csReal number) { return number ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csReal operator<<(T n, csReal count) { return csReal(csBitsFromIntegral_z(n) << csInteger(count)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csReal operator>>(T n, csReal count) { return csReal(csBitsFromIntegral_z(n) >> csInteger(count)); }

  inline csComplex csComplex::operator&(const csComplex& other) { return csComplex(real & other.real, imag & other.imag); }
  inline csComplex csComplex::operator|(const csComplex& other) { return csComplex(real | other.real, imag | other.imag); }
  inline csComplex csComplex::operator^(const csComplex& other) { return csComplex(real ^ other.real, imag ^ other.imag); }
  inline csComplex csComplex::operator~() { return csComplex(~real, ~imag); }
  inline csComplex csComplex::operator<<(const csComplex& count) { return csComplex(real << count.real, imag << count.real); }
  inline csComplex csComplex::operator>>(const csComplex& count) { return csComplex(real >> count.real, imag >> count.real); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex csComplex::operator&(T n) { return csComplex(real & n, imag & n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex csComplex::operator|(T n) { return csComplex(real | n, imag | n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex csComplex::operator^(T n) { return csComplex(real ^ n, imag ^ n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex csComplex::operator<<(T count) { return csComplex(real << count, imag << count); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex csComplex::operator>>(T count) { return csComplex(real >> count, imag >> count); }
  inline csComplex& csComplex::operator&=(const csComplex& other) { return *this = *this & other; }
  inline csComplex& csComplex::operator|=(const csComplex& other) { return *this = *this | other; }
  inline csComplex& csComplex::operator^=(const csComplex& other) { return *this = *this ^ other; }
  inline csComplex& csComplex::operator<<=(const csComplex& count) { return *this = *this << count; }
  inline csComplex& csComplex::operator>>=(const csComplex& count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex& csComplex::operator&=(T n) { return *this = *this & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex& csComplex::operator|=(T n) { return *this = *this | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex& csComplex::operator^=(T n) { return *this = *this ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex& csComplex::operator<<=(T count) { return *this = *this << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex& csComplex::operator>>=(T count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator&(T n, csComplex value) { return value & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator|(T n, csComplex value) { return value | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator^(T n, csComplex value) { return value ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator<<(T n, csComplex count) { return csComplex(csReal(csBitsFromIntegral_z(n)) << count.real, csReal(0L)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex operator>>(T n, csComplex count) { return csComplex(csReal(csBitsFromIntegral_z(n)) >> count.real, csReal(0L)); }

  inline csComplex_q csComplex_q::operator&(const csComplex_q& other) { return csComplex_q(real & other.real, imag & other.imag); }
  inline csComplex_q csComplex_q::operator|(const csComplex_q& other) { return csComplex_q(real | other.real, imag | other.imag); }
  inline csComplex_q csComplex_q::operator^(const csComplex_q& other) { return csComplex_q(real ^ other.real, imag ^ other.imag); }
  inline csComplex_q csComplex_q::operator~() { return csComplex_q(~real, ~imag); }
  inline csComplex_q csComplex_q::operator<<(const csComplex_q& count) { return csComplex_q(real << count.real, imag << count.real); }
  inline csComplex_q csComplex_q::operator>>(const csComplex_q& count) { return csComplex_q(real >> count.real, imag >> count.real); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q csComplex_q::operator&(T n) { return csComplex_q(real & n, imag & n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q csComplex_q::operator|(T n) { return csComplex_q(real | n, imag | n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q csComplex_q::operator^(T n) { return csComplex_q(real ^ n, imag ^ n); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q csComplex_q::operator<<(T count) { return csComplex_q(real << count, imag << count); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q csComplex_q::operator>>(T count) { return csComplex_q(real >> count, imag >> count); }
  inline csComplex_q& csComplex_q::operator&=(const csComplex_q& other) { return *this = *this & other; }
  inline csComplex_q& csComplex_q::operator|=(const csComplex_q& other) { return *this = *this | other; }
  inline csComplex_q& csComplex_q::operator^=(const csComplex_q& other) { return *this = *this ^ other; }
  inline csComplex_q& csComplex_q::operator<<=(const csComplex_q& count) { return *this = *this << count; }
  inline csComplex_q& csComplex_q::operator>>=(const csComplex_q& count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q& csComplex_q::operator&=(T n) { return *this = *this & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q& csComplex_q::operator|=(T n) { return *this = *this | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q& csComplex_q::operator^=(T n) { return *this = *this ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q& csComplex_q::operator<<=(T count) { return *this = *this << count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type>
  inline csComplex_q& csComplex_q::operator>>=(T count) { return *this = *this >> count; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator&(T n, csComplex_q value) { return value & n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator|(T n, csComplex_q value) { return value | n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator^(T n, csComplex_q value) { return value ^ n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator<<(T n, csComplex_q count) { return csComplex_q(csRational(csBitsFromIntegral_z(n)) << count.real, csRational((long)0)); }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator>>(T n, csComplex_q count) { return csComplex_q(csRational(csBitsFromIntegral_z(n)) >> count.real, csRational((long)0)); }

  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator+(T n, csComplex_q value) { return value + n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator-(T n, csComplex_q value) { return csComplex_q((long)n) - value; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator*(T n, csComplex_q value) { return value * n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE csComplex_q operator/(T n, csComplex_q value) { return csComplex_q((long)n) / value; }
  CS_INLINE csComplex_q operator+(const csRational& n, csComplex_q value) { return value + n; }
  CS_INLINE csComplex_q operator-(const csRational& n, csComplex_q value) { return csComplex_q(n) - value; }
  CS_INLINE csComplex_q operator*(const csRational& n, csComplex_q value) { return value * n; }
  CS_INLINE csComplex_q operator/(const csRational& n, csComplex_q value) { return csComplex_q(n) / value; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE bool operator==(T n, csComplex_q value) { return value == n; }
  template<class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
  CS_INLINE bool operator!=(T n, csComplex_q value) { return value != n; }
  CS_INLINE bool operator==(const csRational& n, csComplex_q value) { return value == n; }
  CS_INLINE bool operator!=(const csRational& n, csComplex_q value) { return value != n; }

/**
 * @brief Initializes the object or the library tables.
 */
  void init();
/**
 * @brief Prints an array of digits.
 * @param nb Number of elements.
 * @param separator Parameter @p separator.
 */
  void printDigits(char* nb, const char* separator=" ");
/**
 * @brief Returns the index of a digit pair.
 * @param tens Parameter @p tens.
 * @param units Parameter @p units.
 * @return Result.
 */
  uchar digitPairIndex(uchar tens, uchar units);
/**
 * @brief Returns the index of a digit triple.
 * @param cents Parameter @p cents.
 * @param tens Parameter @p tens.
 * @param units Parameter @p units.
 * @return Result.
 */
  uchar digitTripleIndex(int cents, uchar tens, uchar units);
/**
 * @brief Transforms the digits of a subtraction.
 * @param i Parameter @p i.
 * @return Result.
 */
  csBIDIGITS subtractionStep(int i);

/**
 * @brief Computes a decimal product in the secondary base.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param aSize Number of digits of the first text.
 * @param resSize Parameter @p resSize.
 * @param prevCarry Parameter @p prevCarry.
 * @param m Number of evaluation points.
 * @param n Number of elements.
 */
  void multiplyDigitBase2(char* a, uchar b, char*& result, size_t aSize, size_t resSize,csBIDIGITS& prevCarry, size_t m, size_t n);
/**
 * @brief Adds two texts during a multiplication.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param opSize Number of aligned digits.
 * @param resSize Parameter @p resSize.
 */
  void addShiftedProduct(char* a, char* b, char*& result, size_t opSize, size_t resSize);
/**
 * @brief Subtracts two texts during a division.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param opSize Number of aligned digits.
 * @param frontOffset Parameter @p frontOffset.
 */
  void subtractPartialQuotient(char* a, char* b, char*& result, size_t opSize, size_t frontOffset);
/**
 * @brief Multiplies during a division, in the first base.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param aSize Number of digits of the first text.
 * @param resSize Parameter @p resSize.
 */
  void multiplyDigitForDivision(char* a, uchar b, char*& result, size_t aSize, size_t resSize);
/**
 * @brief Multiplies during a division, in the second base.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param aSize Number of digits of the first text.
 * @param resSize Parameter @p resSize.
 */
  void multiplyDigitPairForDivision(char* a, uchar b, char*& result, size_t aSize, size_t resSize);

/**
 * @brief Groups decimal digits into pairs.
 * @param opTable Parameter @p opTable.
 * @return Result.
 */
  csBIDIGITS** packDigitPairs(int** opTable);
/**
 * @brief Builds the multiplication table.
 */
  void buildMultiplicationTable();
/**
 * @brief Builds the addition table.
 */
  void buildAdditionTable();
/**
 * @brief Builds the division table.
 */
  void buildDivisionTable();
/**
 * @brief Builds the subtraction table.
 */
  void buildSubtractionTable();
/**
 * @brief Prints a digit table.
 * @param opName Parameter @p opName.
 */
  void printDigitTable(char* opName);

/**
 * @brief Adds two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param opSize Number of aligned digits.
 * @param resSize Parameter @p resSize.
 */
  void addDecimal(char* a, char* b, char*& result, size_t opSize, size_t& resSize);
/**
 * @brief Adds two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* addDecimal(char* a,char* b);
/**
 * @brief Adds two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param resSize Parameter @p resSize.
 * @return Resulting text. The caller frees the memory.
 */
  char* addDecimal(char* a,char* b, size_t& resSize);
/**
 * @brief Adds two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* addDecimal(const char* a,const char* b);


/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param opSize Number of aligned digits.
 */
  void subtractDecimal(char* a, char* b, char*& result, size_t opSize);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(char* a,char* b);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param sign Sign. Zero when the number is positive.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(char* a,char* b, bool& sign);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(char* a,char* b, size_t aSize, size_t bSize);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param sign Sign. Zero when the number is positive.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(char* a,char* b, size_t aSize, size_t bSize, bool&sign);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(const char* a,const char*b);
/**
 * @brief Subtracts two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @param sign Sign. Zero when the number is positive.
 * @return Resulting text. The caller frees the memory.
 */
  char* subtractDecimal(char* a,char* b, size_t aSize, size_t bSize, size_t& resSize, bool& sign);

/**
 * @brief Computes a product in the current base.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param aSize Number of digits of the first text.
 * @param resSize Parameter @p resSize.
 */
  void multiplyByDigit(char* a, uchar b, char*& result, size_t aSize, size_t resSize);
/**
 * @brief Multiplies two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param tmpResult Parameter @p tmpResult.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 */
  void multiplyDecimal(char* a, char* b, char*& result, char*& tmpResult,
                          size_t aSize, size_t bSize, size_t resSize);
/**
 * @brief Multiplies two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* multiplyDecimal(char* a, char* b);
/**
 * @brief Multiplies two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @return Resulting text. The caller frees the memory.
 */
  char* multiplyDecimal(char* a, char* b, size_t aSize, size_t bSize);
/**
 * @brief Multiplies two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* multiplyDecimal(const char* a, const char* b);
/**
 * @brief Multiplies two decimal texts.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @return Resulting text. The caller frees the memory.
 */
  char* multiplyDecimal(char* a, char* b, size_t aSize, size_t bSize, size_t& resSize);

/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @param remain Receives the remainder of the division.
 * @return Resulting text. The caller frees the memory.
 */
  char* divideDecimal(char*a, char* b, char*& remain);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* divideDecimal(char*a, char* b);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param remain Receives the remainder of the division.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @param remSize Parameter @p remSize.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideDecimal(char* a, char* b, char*& result, char*& remain,
        size_t& aSize, size_t& bSize, size_t& resSize, size_t& remSize);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @param remain Receives the remainder of the division.
 * @return Resulting text. The caller frees the memory.
 */
  char* divideDecimal(const char* a, const char* b, char*&remain);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* divideDecimal(const char* a, const char* b);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @return Resulting text. The caller frees the memory.
 */
  char* divideDecimal(char* a, char* b, size_t aSize, size_t bSize, size_t& resSize);


/**
 * @brief Divides two decimal texts and keeps a fractional part.
 * @param _a First operand.
 * @param _b Second operand.
 * @param resInt Parameter @p resInt.
 * @param resDec Parameter @p resDec.
 * @param remain Receives the remainder of the division.
 * @param _aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @param resIntSize Parameter @p resIntSize.
 * @param resDecSize Parameter @p resDecSize.
 * @param remSize Parameter @p remSize.
 * @param nDecimals Parameter @p nDecimals.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideWithFraction(char*_a, char* _b, char*& resInt, char*& resDec, char*& remain,
                    size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t& remSize, size_t nDecimals);
/**
 * @brief Computes a real division, second variant.
 * @param _a First operand.
 * @param _b Second operand.
 * @param resInt Parameter @p resInt.
 * @param resDec Parameter @p resDec.
 * @param remain Receives the remainder of the division.
 * @param _aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @param resIntSize Parameter @p resIntSize.
 * @param resDecSize Parameter @p resDecSize.
 * @param remSize Parameter @p remSize.
 * @param nDecimals Parameter @p nDecimals.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideWithScale(char*_a, char* _b, char*& resInt, char*& resDec, char*& remain,
                    size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t& remSize, size_t nDecimals);
/**
 * @brief Computes a real division, second variant.
 * @param _a First operand.
 * @param _b Second operand.
 * @param resInt Parameter @p resInt.
 * @param resDec Parameter @p resDec.
 * @param _aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @param resIntSize Parameter @p resIntSize.
 * @param resDecSize Parameter @p resDecSize.
 * @param nDecimals Parameter @p nDecimals.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideWithScale(char*_a, char* _b, char*& resInt, char*& resDec,
                    size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t nDecimals);
/**
 * @brief Divides two decimal texts and returns the quotient.
 * @param a First operand.
 * @param b Second operand.
 * @param result Parameter @p result.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param resSize Parameter @p resSize.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideDecimal(char*a, char* b, char*& result,
        size_t& aSize, size_t& bSize, size_t& resSize);
/**
 * @brief Divides two decimal texts and keeps a fractional part.
 * @param a First operand.
 * @param b Second operand.
 * @param resInt Parameter @p resInt.
 * @param resDec Parameter @p resDec.
 * @param remain Receives the remainder of the division.
 * @param nDecimals Parameter @p nDecimals.
 * @return Resulting text. The caller frees the memory.
 */
  char const* divideWithFraction(char* a, char* b, char*& resInt, char*& resDec, char*& remain, size_t nDecimals);

/**
 * @brief Computes the remainder of a rational division.
 * @param a First operand.
 * @param b Second operand.
 * @param remain Receives the remainder of the division.
 * @param aSize Number of digits of the first text.
 * @param bSize Number of digits of the second text.
 * @param remSize Parameter @p remSize.
 * @return Resulting text. The caller frees the memory.
 */
  char const* remainderDecimal(char*a, char* b, char*& remain,
        size_t& aSize, size_t& bSize, size_t& remSize);
/**
 * @brief Computes the remainder of a rational division.
 * @param a First operand.
 * @param b Second operand.
 * @param remain Receives the remainder of the division.
 */
  void remainderDecimal(char*a, char* b, char*&remain);
/**
 * @brief Computes the remainder of a rational division.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* remainderDecimal(char*a, char* b);
/**
 * @brief Computes the remainder of a rational division.
 * @param a First operand.
 * @param b Second operand.
 * @return Resulting text. The caller frees the memory.
 */
  char* remainderDecimal(const char*a, const char* b);

/**
 * @brief Raises a rational to an integer power.
 * @param a First operand.
 * @param p Power or degree.
 * @return Resulting rational.
 */
  csRational pow(csRational a, size_t p);

  /**
   * @brief Integer roots and the real root built on them.
   * The square root doubles the number of correct bits and divides only a slice of that width.
   */

  inline long long csFloorDiv(long long a, long long b)
  {
    long long q = a / b;
    if (a % b != 0 && ((a < 0) != (b < 0)))
      --q;
    return q;
  }

  inline int csBitLength(size_t x)
  {
    if (x == 0)
      return 0;
    return 64 - __builtin_clzll((unsigned long long)x);
  }

  inline csInteger csShlBits(const csInteger& number, size_t bits)
  {
    if (number.isZero() || bits == 0)
      return number;
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    while (count > 1 && digits[count - 1] == 0)
      --count;
    size_t limb = bits >> 5;
    unsigned b = (unsigned)(bits & 31);
    std::vector<uint32_t> dst(count + limb + 1, 0);
    if (b == 0)
    {
      for (size_t i = 0; i < count; ++i)
        dst[i + limb] = digits[i];
      dst.resize(count + limb);
    }
    else
    {
      uint32_t carry = 0;
      for (size_t i = 0; i < count; ++i)
      {
        uint32_t cur = digits[i];
        dst[i + limb] = (cur << b) | carry;
        carry = cur >> (32 - b);
      }
      dst[count + limb] = carry;
      if (!carry)
        dst.resize(count + limb);
    }
    csInteger out;
    csStoreRaw_z(out, dst.data(), dst.size(), number.isNegative());
    return out;
  }

  inline csInteger csShrBits(const csInteger& number, size_t bits)
  {
    if (number.isZero() || bits == 0)
      return number;
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    while (count > 1 && digits[count - 1] == 0)
      --count;
    size_t limb = bits >> 5;
    unsigned b = (unsigned)(bits & 31);
    if (limb >= count)
      return csInteger(0LL);
    size_t n = count - limb;
    std::vector<uint32_t> dst(n, 0);
    if (b == 0)
    {
      for (size_t i = 0; i < n; ++i)
        dst[i] = digits[i + limb];
    }
    else
    {
      for (size_t i = 0; i + 1 < n; ++i)
        dst[i] = (digits[i + limb] >> b) | (digits[i + limb + 1] << (32 - b));
      dst[n - 1] = digits[count - 1] >> b;
    }
    csInteger out;
    csStoreRaw_z(out, dst.data(), dst.size(), false);
    return out;
  }

  inline csInteger csPow10(size_t k)
  {
    static csInteger cache[40];
    static int ready = 0;
    if (ready == 0)
    {
      cache[0] = csInteger(10LL);
      ready = 1;
    }
    int need = 0;
    size_t scan = k;
    while (scan > 1)
    {
      scan >>= 1;
      ++need;
    }
    while (ready <= need && ready < 40)
    {
      cache[ready] = cache[ready - 1] * cache[ready - 1];
      ++ready;
    }
    csInteger acc(1LL);
    int bit = 0;
    while (k)
    {
      if (k & 1)
        acc = acc * cache[bit];
      k >>= 1;
      ++bit;
    }
    return acc;
  }

  inline size_t csInteger::digitCount() const
  {
    if (isZero())
      return 1;
    if (!extended && count == 0)
    {
      uint64_t magnitude = value;
      size_t digits = 1;
      while (magnitude >= 10ull)
      {
        magnitude /= 10ull;
        ++digits;
      }
      return digits;
    }
    size_t bits = bitCount();
    if (bits <= 1)
      return 1;
    unsigned __int128 scaled = (unsigned __int128)(bits - 1) * 301029995663981ull;
    size_t digits = (size_t)(scaled / 1000000000000000ull) + 1;
    if (absolute() >= csPow10(digits))
      ++digits;
    return digits;
  }

  inline void csInteger::setPowerOfTen(long power)
  {
    if (power <= 0)
    {
      if (power == 0)
        set(1ull, false);
      else
        set(0ull, false);
      return;
    }
    *this = csPow10((size_t)power);
  }

  inline csInteger csInteger::reciprocal() const
  {
    if (isZero())
      csRaiseDivisionByZero();
    if (!(absolute() == csInteger(1LL)))
      return csInteger(0LL);
    return *this;
  }

  inline csRational csRational::abs()
  {
    csRational out;
    out.copy(*this);
    out.sign = CS_POSITIVE_NUMBER;
    return out;
  }

  inline csRational csRational::integer()
  {
    return csRational(csInteger(*this));
  }

  inline csRational csRational::integerQuotient(long n)
  {
    return csRational(csInteger(*this) / csInteger((long long)n));
  }

  inline size_t csRational::digitCount()
  {
    return csInteger(*this).digitCount();
  }

  inline void csRational::printScientific(const char* title)
  {
    csReal image = (csReal)(*this);
    image.printScientific(title);
  }

  inline csRational csRational::mantissaSection(size_t first, size_t last)
  {
    return csRational(csInteger(*this).mantissaSection(first, last));
  }

  inline void csRational::setPowerOfTen(long power)
  {
    if (power >= 0)
    {
      *this = csRational(csPow10((size_t)power));
      return;
    }
    unsigned long long magnitude = (unsigned long long)0 - (unsigned long long)power;
    if (magnitude > (unsigned long long)SIZE_MAX)
      csRaiseDomainError();
    *this = csRational(csInteger(1LL)) / csRational(csPow10((size_t)magnitude));
  }

  inline csRational csRational::power(long exponent)
  {
    if (exponent == 0)
      return csRational((long)1);
    bool invert = exponent < 0;
    unsigned long long steps = invert ? (unsigned long long)0 - (unsigned long long)exponent : (unsigned long long)exponent;
    csRational base(*this);
    csRational result((long)1);
    while (steps)
    {
      if (steps & 1ull)
        result *= base;
      steps >>= 1;
      if (steps)
        base *= base;
    }
    if (invert)
      result = csRational((long)1) / result;
    return result;
  }

  inline csRational csRational::reciprocal()
  {
    return csRational((long)1) / *this;
  }

  /**
   * @brief Floor of the square root. The correct bits double at every step.
   * @param number Non-negative integer.
   * @return Greatest integer whose square does not exceed @p number.
   */
  inline csInteger csIntegerSquareRoot(const csInteger& number)
  {
    if (number.isNegative())
      csRaiseDomainError();
    size_t bits = number.bitCount();
    if (bits <= 1)
      return number;
    size_t c = (bits - 1) / 2;
    int cbits = csBitLength(c);
    csInteger root(1LL);
    size_t d = 0;
    for (int s = cbits - 1; s >= 0; --s)
    {
      size_t e = d;
      d = c >> (unsigned)s;
      csInteger left = csShlBits(root, d - e - 1);
      csInteger shifted = csShrBits(number, 2 * c - e - d + 1);
      root = left + shifted / root;
    }
    if (root * root > number)
      root = root - csInteger(1LL);
    return root;
  }

  inline csInteger csNthRootSmall(unsigned long long value, long n)
  {
    if (value <= 1 || n < 2)
      return csInteger((long long)value);
    unsigned long long lo = 1;
    unsigned long long hi = value;
    while (lo < hi)
    {
      unsigned long long mid = lo + (hi - lo + 1) / 2;
      unsigned __int128 power = 1;
      bool overflow = false;
      for (long i = 0; i < n; ++i)
      {
        if (mid != 0 && power > (~(unsigned __int128)0) / mid)
        {
          overflow = true;
          break;
        }
        power *= mid;
      }
      if (overflow || power > value)
        hi = mid - 1;
      else
        lo = mid;
    }
    return csInteger((long long)lo);
  }

  /**
   * @brief Floor of the n-th root. Precision doubles, as for the square root.
   * @param number Non-negative integer.
   * @param n Order, at least 2.
   * @return Greatest integer whose n-th power does not exceed @p number.
   */
  inline csInteger csIntegerNthRoot(const csInteger& number, long n)
  {
    if (number.isNegative())
      csRaiseDomainError();
    if (n < 2 || number.isZero())
      return csInteger(0LL);
    if (n == 2)
      return csIntegerSquareRoot(number);
    if (number.bitCount() <= 62)
      return csNthRootSmall((unsigned long long)number.toLongLong(), n);

    size_t bits = number.bitCount();
    size_t rootBits = (bits + (size_t)n - 1) / (size_t)n;
    if (rootBits < 1)
      rootBits = 1;
    if (rootBits <= 12)
    {
      csInteger root(1LL);
      csInteger limit = csShlBits(csInteger(1LL), rootBits + 1);
      while (root < limit)
      {
        csInteger next = root + csInteger(1LL);
        if (next.power((size_t)n) > number)
          break;
        root = next;
      }
      return root;
    }

    size_t k = rootBits / 2;
    csInteger high = csShrBits(number, k * (size_t)n);
    csInteger root = csIntegerNthRoot(high, n);
    root = csShlBits(root, k);
    if (root.isZero())
      root = csInteger(1LL);
    csInteger pow = root.power((size_t)n - 1);
    if (!pow.isZero())
      root = (csInteger((long long)(n - 1)) * root + number / pow) / csInteger((long long)n);
    if (root.isZero())
      root = csInteger(1LL);
    for (int pass = 0; pass < 3; ++pass)
    {
      pow = root.power((size_t)n - 1);
      if (pow.isZero())
        break;
      csInteger next = (csInteger((long long)(n - 1)) * root + number / pow) / csInteger((long long)n);
      if (next == root || next + csInteger(1LL) == root)
      {
        if (next < root)
          root = next;
        break;
      }
      if (next.isZero())
        break;
      root = next;
    }
    for (int i = 0; i < 4; ++i)
    {
      csInteger power = root.power((size_t)n);
      csInteger next = root + csInteger(1LL);
      if (power <= number && next.power((size_t)n) > number)
        return root;
      if (power > number)
        root = root - csInteger(1LL);
      else
        root = next;
      if (root.isZero())
        return csInteger(0LL);
    }
    return root;
  }

  inline csInteger csMantissaInteger(const csReal& value)
  {
    if (!value.mantissa || value.mantSize == 0)
      return csInteger(0LL);
    csInteger out;
    csStoreRaw_z(out, (const uint32_t*)value.mantissa, value.mantSize, false);
    return out;
  }

  inline csReal csRealFromInteger(const csInteger& number, int exponent)
  {
    uint32_t word[2];
    const uint32_t* digits = 0;
    size_t count = 0;
    csMaterialize_z(number, digits, count, word);
    while (count > 1 && digits && digits[count - 1] == 0)
      --count;
    csReal out(0L);
    size_t n = count ? count : 1;
    uint32_t* stored = (uint32_t*)malloc(n * sizeof(uint32_t));
    if (!count)
      stored[0] = 0;
    else
      memcpy(stored, digits, count * sizeof(uint32_t));
    if (out.mantissa)
      free(out.mantissa);
    out.mantissa = (char*)stored;
    out.mantSize = n;
    out.exponent = exponent;
    out.sign = number.isNegative() && count ? CS_NEGATIVE_NUMBER : CS_POSITIVE_NUMBER;
    out.precision = 0;
    return out;
  }

  inline csRational::csRational(const csInteger& number)
    : csRational(number.toRational())
  {}

  inline csRational::csRational(const csComplex& number)
    : csRational((csRational)number.real)
  {}

  inline csRational::csRational(const csComplex_q& number)
    : csRational(number.real)
  {}

  inline csInteger::csInteger(const csRational& number)
    : csInteger()
  {
    const uint32_t* numDigits = number.numerator ? (const uint32_t*)number.numerator : 0;
    const uint32_t* denDigits = number.denominator ? (const uint32_t*)number.denominator : 0;
    csInteger num;
    csInteger den;
    if (numDigits && number.numSize)
      csStoreRaw_z(num, numDigits, number.numSize, number.negativeSign());
    if (denDigits && number.denomSize)
      csStoreRaw_z(den, denDigits, number.denomSize, false);
    if (den.isZero())
      return;
    *this = num / den;
  }

  inline csInteger::csInteger(const csReal& number)
    : csInteger()
  {
    csReal copy = number;
    csReal whole = copy.integer();
    csInteger mag = csMantissaInteger(whole);
    if (whole.negativeSign() && !mag.isZero())
      mag = -mag;
    *this = mag;
  }

  inline csInteger::csInteger(const csComplex& number)
    : csInteger(number.real)
  {}

  inline csInteger::csInteger(const csComplex_q& number)
    : csInteger(number.real)
  {}

  inline csReal::csReal(const csInteger& number)
    : csReal(csRealFromInteger(number, 0))
  {}

  inline csComplex::csComplex(const csRational& re)
    : real((csReal)re), imag(0L)
  {}

  inline csComplex::csComplex(const csRational& re, const csRational& im)
    : real((csReal)re), imag((csReal)im)
  {}

  inline csComplex::csComplex(const csComplex_q& value)
    : real((csReal)value.real), imag((csReal)value.imag)
  {}

  inline csComplex_q::csComplex_q(const csReal& re)
    : real((csRational)re), imag((long)0)
  {}

  inline csComplex_q::csComplex_q(const csReal& re, const csReal& im)
    : real((csRational)re), imag((csRational)im)
  {}

  inline csComplex_q::csComplex_q(const csComplex& value)
    : real((csRational)value.real), imag((csRational)value.imag)
  {}

  /**
   * @brief Real n-th root through the integer root, with @p decimalPlaces digits after the point.
   * @param value Non-negative real.
   * @param n Order, at least 2.
   * @param decimalPlaces Digits kept after the decimal point. Guard digits are computed, then kept in the exponent.
   * @return Root. A negative value raises csError. Zero, or a value too small for the requested places, yields zero.
   */
  inline csReal csRealRoot(csReal value, long n, int decimalPlaces)
  {
    if (value.isNegative())
      csRaiseDomainError();
    if (n < 2 || value.isZero())
      return csReal(0L);
    if (decimalPlaces < 0)
      decimalPlaces = 0;
    long long extra = (long long)decimalPlaces + 8;
    if (extra < 8)
      extra = 8;
    long long shift = (long long)value.exponent + extra * (long long)n;
    csInteger mag = csMantissaInteger(value);
    if (mag.isZero())
      return csReal(0L);
    if (shift >= 0)
    {
      if ((unsigned long long)shift > 4000000000ULL)
        shift = 4000000000LL;
      if (shift > 0)
        mag = mag * csPow10((size_t)shift);
    }
    else
    {
      unsigned long long drop = (unsigned long long)(-shift);
      if (drop > 4000000000ULL)
        return csReal(0L);
      csInteger divisor = csPow10((size_t)drop);
      if (mag < divisor)
        return csReal(0L);
      mag = mag / divisor;
    }
    csInteger root = csIntegerNthRoot(mag, n);
    if (root.isZero())
      return csReal(0L);
    long long resultExp = -extra;
    if (resultExp > 2147483647LL)
      resultExp = 2147483647LL;
    if (resultExp < -2147483647LL)
      resultExp = -2147483647LL;
    return csRealFromInteger(root, (int)resultExp);
  }

  /**
   * @brief Rounds to @p places digits after the decimal point, on the integer mantissa.
   * @param value Real modified in place.
   * @param places Digits after the decimal point.
   */
  inline void csRoundDecimal(csReal& value, int places)
  {
    if (places < 0)
      places = 0;
    if (value.isZero())
    {
      value.exponent = 0;
      value.precision = 0;
      return;
    }
    long long target = -(long long)places;
    long long exp = value.exponent;
    bool neg = value.negativeSign();
    csInteger mag = csMantissaInteger(value);
    if (mag.isZero())
    {
      value = csReal(0L);
      return;
    }
    if (exp > target)
    {
      unsigned long long grow = (unsigned long long)(exp - target);
      if (grow > 4000000000ULL)
        grow = 4000000000ULL;
      if (grow)
        mag = mag * csPow10((size_t)grow);
    }
    else if (exp < target)
    {
      unsigned long long drop = (unsigned long long)(target - exp);
      if (drop > 4000000000ULL)
      {
        value = csReal(0L);
        return;
      }
      csInteger divisor = csPow10((size_t)drop);
      csInteger rem;
      csInteger q = mag.quotientAndRemainder(divisor, rem);
      if (!rem.isZero() && rem * csInteger(2LL) >= divisor)
        q = q + csInteger(1LL);
      mag = q;
    }
    csReal rounded = csRealFromInteger(mag, (int)target);
    if (neg && !rounded.isZero())
      rounded.sign = CS_NEGATIVE_NUMBER;
    long prec = value.precision;
    value = rounded;
    value.precision = prec;
  }

/**
 * @brief Square root of a non-negative real, by the integer Newton iteration.
 * @param value Non-negative real. A negative value raises csError.
 * @return Square root at the working precision.
 */
  inline csReal csHypot(csReal value)
  {
    if (value.isZero())
      return csReal((long)0);
    if (value.isNegative())
      csRaiseDomainError();
    int precision = (int)value.precision;
    int global = realPrecision();
    if (global > precision)
      precision = global;
    if (precision < 20)
      precision = 20;
    value.precision = 0;
    csReal root = csRealRoot(value, 2, precision);
    csRoundDecimal(root, precision);
    root.precision = precision;
    return root;
  }

  inline csReal csComplex::abs()
  {
    if (imag.isZero())
      return real.abs();
    if (real.isZero())
      return imag.abs();
    int prec = (int)(real.precision > imag.precision ? real.precision : imag.precision);
    int global = realPrecision();
    if (global > prec)
      prec = global;
    if (prec < 20)
      prec = 20;
    csReal squared = norm();
    squared.precision = prec;
    return csHypot(squared);
  }

  inline csReal csComplex_q::abs()
  {
    if (imag.isZero())
    {
      csRational part = real;
      if (part.negativeSign())
        part = csRational((long)0) - part;
      return (csReal)part;
    }
    if (real.isZero())
    {
      csRational part = imag;
      if (part.negativeSign())
        part = csRational((long)0) - part;
      return (csReal)part;
    }
    csReal decimal = (csReal)norm();
    int prec = realPrecision();
    if (prec < 20)
      prec = 20;
    decimal.precision = prec;
    return csHypot(decimal);
  }
  }

/**
 * @brief Reduces the value to the requested size.
 * @param a First operand.
 * @param sizeCondition Requested size.
 * @return Resulting rational.
 */
CSARITHMETIC_API CSARITHMETIC::csRational csReduce(CSARITHMETIC_API CSARITHMETIC::csRational a, size_t sizeCondition);

using namespace CSARITHMETIC;


[[deprecated("use formatReal")]]
inline char* getPrintFormat(const csReal& a) { return formatReal(a); }
[[deprecated("use setRealPrecision")]]
inline void setRNumberPrecision(int precision) { setRealPrecision(precision); }
[[deprecated("use realPrecision")]]
inline int getRNumberPrecision() { return realPrecision(); }
[[deprecated("use printDigits")]]
inline void printNumber(char* nb, const char* seperator = " ") { printDigits(nb, seperator); }
[[deprecated("use digitPairIndex")]]
inline uchar bicharIndex(uchar tens, uchar units) { return digitPairIndex(tens, units); }
[[deprecated("use digitTripleIndex")]]
inline uchar tricharIndex(int cents, uchar tens, uchar units) { return digitTripleIndex(cents, tens, units); }
[[deprecated("use subtractionStep")]]
inline csBIDIGITS substractionTransform(int i) { return subtractionStep(i); }
[[deprecated("use multiplyDigitBase2")]]
inline void makeMultiplicationBase2(char* a, uchar b, char*& result, size_t aSize, size_t resSize, csBIDIGITS& prevCarry, size_t m, size_t n) { multiplyDigitBase2(a, b, result, aSize, resSize, prevCarry, m, n); }
[[deprecated("use addShiftedProduct")]]
inline void makeAdditionForMul(char* a, char* b, char*& result, size_t opSize, size_t resSize) { addShiftedProduct(a, b, result, opSize, resSize); }
[[deprecated("use subtractPartialQuotient")]]
inline void makeSubstractionForDiv(char* a, char* b, char*& result, size_t opSize, size_t frontOffset) { subtractPartialQuotient(a, b, result, opSize, frontOffset); }
[[deprecated("use multiplyDigitForDivision")]]
inline void makeMultiplicationForDivBase1(char* a, uchar b, char*& result, size_t aSize, size_t resSize) { multiplyDigitForDivision(a, b, result, aSize, resSize); }
[[deprecated("use multiplyDigitPairForDivision")]]
inline void makeMultiplicationForDivBase2(char* a, uchar b, char*& result, size_t aSize, size_t resSize) { multiplyDigitPairForDivision(a, b, result, aSize, resSize); }
[[deprecated("use packDigitPairs")]]
inline csBIDIGITS** toBIDIGITS(int** opTable) { return packDigitPairs(opTable); }
[[deprecated("use buildMultiplicationTable")]]
inline void makeMultiplicationTable() { buildMultiplicationTable(); }
[[deprecated("use buildAdditionTable")]]
inline void createAdditionTable() { buildAdditionTable(); }
[[deprecated("use buildDivisionTable")]]
inline void makeDivisionTable() { buildDivisionTable(); }
[[deprecated("use buildSubtractionTable")]]
inline void makeSubstractionTable() { buildSubtractionTable(); }
[[deprecated("use printDigitTable")]]
inline void printTable(char* opName) { printDigitTable(opName); }
[[deprecated("use addDecimal")]]
inline void makeAddition(char* a, char* b, char*& result, size_t opSize, size_t& resSize) { addDecimal(a, b, result, opSize, resSize); }
[[deprecated("use addDecimal")]]
inline char* makeAddition(char* a, char* b) { return addDecimal(a, b); }
[[deprecated("use addDecimal")]]
inline char* makeAddition(char* a, char* b, size_t& resSize) { return addDecimal(a, b, resSize); }
[[deprecated("use addDecimal")]]
inline char* makeAddition(const char* a, const char* b) { return addDecimal(a, b); }
[[deprecated("use subtractDecimal")]]
inline void makeSubstraction(char* a, char* b, char*& result, size_t opSize) { subtractDecimal(a, b, result, opSize); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(char* a, char* b) { return subtractDecimal(a, b); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(char* a, char* b, bool& sign) { return subtractDecimal(a, b, sign); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(char* a, char* b, size_t aSize, size_t bSize) { return subtractDecimal(a, b, aSize, bSize); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(char* a, char* b, size_t aSize, size_t bSize, bool& sign) { return subtractDecimal(a, b, aSize, bSize, sign); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(const char* a, const char* b) { return subtractDecimal(a, b); }
[[deprecated("use subtractDecimal")]]
inline char* makeSubstraction(char* a, char* b, size_t aSize, size_t bSize, size_t& resSize, bool& sign) { return subtractDecimal(a, b, aSize, bSize, resSize, sign); }
[[deprecated("use multiplyByDigit")]]
inline void makeMultiplicationBase(char* a, uchar b, char*& result, size_t aSize, size_t resSize) { multiplyByDigit(a, b, result, aSize, resSize); }
[[deprecated("use multiplyDecimal")]]
inline void makeMultiplication(char* a, char* b, char*& result, char*& tmpResult, size_t aSize, size_t bSize, size_t resSize) { multiplyDecimal(a, b, result, tmpResult, aSize, bSize, resSize); }
[[deprecated("use multiplyDecimal")]]
inline char* makeMultiplication(char* a, char* b) { return multiplyDecimal(a, b); }
[[deprecated("use multiplyDecimal")]]
inline char* makeMultiplication(char* a, char* b, size_t aSize, size_t bSize) { return multiplyDecimal(a, b, aSize, bSize); }
[[deprecated("use multiplyDecimal")]]
inline char* makeMultiplication(const char* a, const char* b) { return multiplyDecimal(a, b); }
[[deprecated("use multiplyDecimal")]]
inline char* makeMultiplication(char* a, char* b, size_t aSize, size_t bSize, size_t& resSize) { return multiplyDecimal(a, b, aSize, bSize, resSize); }
[[deprecated("use divideDecimal")]]
inline char* makeDivisionQ(char* a, char* b, char*& remain) { return divideDecimal(a, b, remain); }
[[deprecated("use divideDecimal")]]
inline char* makeDivisionQ(char* a, char* b) { return divideDecimal(a, b); }
[[deprecated("use divideDecimal")]]
inline char const* makeDivisionQ(char* a, char* b, char*& result, char*& remain, size_t& aSize, size_t& bSize, size_t& resSize, size_t& remSize) { return divideDecimal(a, b, result, remain, aSize, bSize, resSize, remSize); }
[[deprecated("use divideDecimal")]]
inline char* makeDivisionQ(const char* a, const char* b, char*& remain) { return divideDecimal(a, b, remain); }
[[deprecated("use divideDecimal")]]
inline char* makeDivisionQ(const char* a, const char* b) { return divideDecimal(a, b); }
[[deprecated("use divideDecimal")]]
inline char* makeDivisionQ(char* a, char* b, size_t aSize, size_t bSize, size_t& resSize) { return divideDecimal(a, b, aSize, bSize, resSize); }
[[deprecated("use divideDecimal")]]
inline char const* makeDivisionQ(char* a, char* b, char*& result, size_t& aSize, size_t& bSize, size_t& resSize) { return divideDecimal(a, b, result, aSize, bSize, resSize); }
[[deprecated("use divideWithFraction")]]
inline char const* makeDivisionR(char* _a, char* _b, char*& resInt, char*& resDec, char*& remain, size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t& remSize, size_t nDecimals) { return divideWithFraction(_a, _b, resInt, resDec, remain, _aSize, bSize, resSize, resIntSize, resDecSize, remSize, nDecimals); }
[[deprecated("use divideWithScale")]]
inline char const* makeDivisionR2(char* _a, char* _b, char*& resInt, char*& resDec, char*& remain, size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t& remSize, size_t nDecimals) { return divideWithScale(_a, _b, resInt, resDec, remain, _aSize, bSize, resSize, resIntSize, resDecSize, remSize, nDecimals); }
[[deprecated("use divideWithScale")]]
inline char const* makeDivisionR2(char* _a, char* _b, char*& resInt, char*& resDec, size_t _aSize, size_t bSize, size_t& resSize, size_t& resIntSize, size_t& resDecSize, size_t nDecimals) { return divideWithScale(_a, _b, resInt, resDec, _aSize, bSize, resSize, resIntSize, resDecSize, nDecimals); }
[[deprecated("use divideWithFraction")]]
inline char const* makeDivisionR(char* a, char* b, char*& resInt, char*& resDec, char*& remain, size_t nDecimals) { return divideWithFraction(a, b, resInt, resDec, remain, nDecimals); }
[[deprecated("use remainderDecimal")]]
inline char const* makeModulusQ(char* a, char* b, char*& remain, size_t& aSize, size_t& bSize, size_t& remSize) { return remainderDecimal(a, b, remain, aSize, bSize, remSize); }
[[deprecated("use remainderDecimal")]]
inline void makeModulusQ(char* a, char* b, char*& remain) { remainderDecimal(a, b, remain); }
[[deprecated("use remainderDecimal")]]
inline char* makeModulusQ(char* a, char* b) { return remainderDecimal(a, b); }
[[deprecated("use remainderDecimal")]]
inline char* makeModulusQ(const char* a, const char* b) { return remainderDecimal(a, b); }

typedef int (*csGpuMulFn)(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* r);
CSARITHMETIC_API void csSetGpuMul(csGpuMulFn fn);

#endif
