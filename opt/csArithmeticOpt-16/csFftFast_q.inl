// Exact integer product by a floating-point Fourier transform.
// Digits are short enough that each convolution value is an integer
// well below 2^53. The fractional part is checked; a value that is
// not close to an integer rejects the product, and the modular
// transform remains the fallback. Twiddles are cached per length.
// An AVX2 butterfly is used when the compiler enables it.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <cstring>

#if defined(_WIN32)
#include <malloc.h>
#endif

#if defined(__AVX2__) && defined(__FMA__)
#include <immintrin.h>
#define CS_FFT_AVX2 1
#else
#define CS_FFT_AVX2 0
#endif

struct csFftSlot_q {
  size_t L;
  double* re;
  double* im;
};

struct csFftWs_q {
  double* re;
  double* im;
  double* re2;
  double* im2;
  uint32_t* dig;
  size_t cap;
  csFftSlot_q slot[4];
  int nextSlot;
  csFftWs_q();
  ~csFftWs_q();
};

static double csFftMaxErr_q = 0;

static void* csFftAlloc_q(size_t bytes) {
  if (bytes == 0)
    return 0;
  void* p = 0;
#if defined(_WIN32)
  p = _aligned_malloc(bytes, 32);
#else
  if (posix_memalign(&p, 32, bytes) != 0)
    p = 0;
#endif
  return p;
}

static void csFftFree_q(void* p) {
  if (!p)
    return;
#if defined(_WIN32)
  _aligned_free(p);
#else
  free(p);
#endif
}

csFftWs_q::csFftWs_q() : re(0), im(0), re2(0), im2(0), dig(0), cap(0), nextSlot(0) {
  for (int i = 0; i < 4; ++i) {
    slot[i].L = 0;
    slot[i].re = 0;
    slot[i].im = 0;
  }
}

csFftWs_q::~csFftWs_q() {
  csFftFree_q(re);
  csFftFree_q(im);
  csFftFree_q(re2);
  csFftFree_q(im2);
  csFftFree_q(dig);
  for (int i = 0; i < 4; ++i) {
    csFftFree_q(slot[i].re);
    csFftFree_q(slot[i].im);
  }
}

static thread_local csFftWs_q csFftWs_v;

static int csFftGrow_q(csFftWs_q& ws, size_t L) {
  if (ws.cap >= L)
    return 1;
  csFftFree_q(ws.re);
  csFftFree_q(ws.im);
  csFftFree_q(ws.re2);
  csFftFree_q(ws.im2);
  csFftFree_q(ws.dig);
  ws.re = (double*)csFftAlloc_q(L * sizeof(double));
  ws.im = (double*)csFftAlloc_q(L * sizeof(double));
  ws.re2 = (double*)csFftAlloc_q(L * sizeof(double));
  ws.im2 = (double*)csFftAlloc_q(L * sizeof(double));
  ws.dig = (uint32_t*)csFftAlloc_q(L * sizeof(uint32_t));
  ws.cap = (ws.re && ws.im && ws.re2 && ws.im2 && ws.dig) ? L : 0;
  if (!ws.cap) {
    csFftFree_q(ws.re);
    csFftFree_q(ws.im);
    csFftFree_q(ws.re2);
    csFftFree_q(ws.im2);
    csFftFree_q(ws.dig);
    ws.re = ws.im = ws.re2 = ws.im2 = 0;
    ws.dig = 0;
    return 0;
  }
  return 1;
}

static csFftSlot_q* csFftTwiddles_q(csFftWs_q& ws, size_t L) {
  for (int i = 0; i < 4; ++i) {
    if (ws.slot[i].L == L)
      return &ws.slot[i];
  }
  int at = ws.nextSlot & 3;
  ws.nextSlot = (ws.nextSlot + 1) & 3;
  csFftSlot_q& slot = ws.slot[at];
  csFftFree_q(slot.re);
  csFftFree_q(slot.im);
  slot.re = (double*)csFftAlloc_q(L * sizeof(double));
  slot.im = (double*)csFftAlloc_q(L * sizeof(double));
  slot.L = 0;
  if (!slot.re || !slot.im)
    return 0;
  size_t off = 0;
  const double pi = 3.141592653589793238462643383279502884;
  for (size_t len = 2; len <= L; len <<= 1) {
    size_t half = len >> 1;
    double base = -2.0 * pi / (double)len;
    for (size_t j = 0; j < half; ++j) {
      double ang = base * (double)j;
      slot.re[off + j] = std::cos(ang);
      slot.im[off + j] = std::sin(ang);
    }
    off += half;
  }
  slot.L = L;
  return &slot;
}

static void csFftBitReverse_q(double* re, double* im, size_t n) {
  for (size_t i = 1, j = 0; i < n; ++i) {
    size_t bit = n >> 1;
    for (; j & bit; bit >>= 1)
      j ^= bit;
    j ^= bit;
    if (i < j) {
      double tr = re[i];
      re[i] = re[j];
      re[j] = tr;
      double ti = im[i];
      im[i] = im[j];
      im[j] = ti;
    }
  }
}

template <int Inverse>
static void csFftDitStages_q(double* re, double* im, const double* twRe, const double* twIm, size_t L) {
  size_t off = 0;
#if CS_FFT_AVX2
  const __m256d signMask = _mm256_set1_pd(-0.0);
#endif
  for (size_t len = 2; len <= L; len <<= 1) {
    size_t half = len >> 1;
    const double* wr = twRe + off;
    const double* wi = twIm + off;
    for (size_t i = 0; i < L; i += len) {
      double* reLo = re + i;
      double* imLo = im + i;
      double* reHi = reLo + half;
      double* imHi = imLo + half;
      size_t j = 0;
#if CS_FFT_AVX2
      for (; j + 4 <= half; j += 4) {
        __m256d wrv = _mm256_loadu_pd(wr + j);
        __m256d wiv = _mm256_loadu_pd(wi + j);
        if (Inverse)
          wiv = _mm256_xor_pd(wiv, signMask);
        __m256d ur = _mm256_loadu_pd(reLo + j);
        __m256d ui = _mm256_loadu_pd(imLo + j);
        __m256d xr = _mm256_loadu_pd(reHi + j);
        __m256d xi = _mm256_loadu_pd(imHi + j);
        __m256d tr = _mm256_fmsub_pd(xr, wrv, _mm256_mul_pd(xi, wiv));
        __m256d ti = _mm256_fmadd_pd(xr, wiv, _mm256_mul_pd(xi, wrv));
        _mm256_storeu_pd(reLo + j, _mm256_add_pd(ur, tr));
        _mm256_storeu_pd(imLo + j, _mm256_add_pd(ui, ti));
        _mm256_storeu_pd(reHi + j, _mm256_sub_pd(ur, tr));
        _mm256_storeu_pd(imHi + j, _mm256_sub_pd(ui, ti));
      }
#endif
      for (; j < half; ++j) {
        double wjr = wr[j];
        double wji = Inverse ? -wi[j] : wi[j];
        double xr = reHi[j];
        double xi = imHi[j];
        double tr = xr * wjr - xi * wji;
        double ti = xr * wji + xi * wjr;
        double ur = reLo[j];
        double ui = imLo[j];
        reLo[j] = ur + tr;
        imLo[j] = ui + ti;
        reHi[j] = ur - tr;
        imHi[j] = ui - ti;
      }
    }
    off += half;
  }
}

static void csFftDit_q(double* re, double* im, const double* twRe, const double* twIm, size_t L, int inverse) {
  csFftBitReverse_q(re, im, L);
  if (inverse)
    csFftDitStages_q<1>(re, im, twRe, twIm, L);
  else
    csFftDitStages_q<0>(re, im, twRe, twIm, L);
}

static int csFftChooseBits_q(size_t na, size_t nb, int slack, size_t& L, size_t& da, size_t& db) {
  int bits = 16;
  for (int iter = 0; iter < 8; ++iter) {
    da = (na * 32 + (size_t)bits - 1) / (size_t)bits;
    db = (nb * 32 + (size_t)bits - 1) / (size_t)bits;
    if (da < 1)
      da = 1;
    if (db < 1)
      db = 1;
    size_t need = da + db;
    L = 1;
    int logL = 0;
    while (L < need) {
      if (logL >= 26)
        return 0;
      L <<= 1;
      ++logL;
    }
    int room = slack - logL;
    int maxBits = room / 2;
    if (maxBits > 16)
      maxBits = 16;
    if (maxBits < 8)
      return 0;
    if (bits > maxBits) {
      bits = maxBits;
      continue;
    }
    return bits;
  }
  return 0;
}

static void csFftUnpack_q(const uint32_t* a, size_t na, int bits, double* re, size_t L) {
  memset(re, 0, L * sizeof(double));
  uint64_t mask = (bits == 64) ? ~0ull : ((1ull << bits) - 1ull);
  uint64_t acc = 0;
  int accBits = 0;
  size_t di = 0;
  for (size_t i = 0; i < na && di < L; ++i) {
    acc |= (uint64_t)a[i] << accBits;
    accBits += 32;
    while (accBits >= bits && di < L) {
      re[di++] = (double)(acc & mask);
      acc >>= bits;
      accBits -= bits;
    }
  }
  if (acc && di < L)
    re[di] = (double)acc;
}

static int csFftPack_q(const double* re, const double* im, size_t L, int bits, double invL, uint32_t* r, size_t outLimbs, uint32_t* dig) {
  uint64_t mask = (1ull << bits) - 1ull;
  int64_t carry = 0;
  double worst = 0;
  for (size_t i = 0; i < L; ++i) {
    double x = re[i] * invL;
    double y = im[i] * invL;
    double n = std::floor(x + 0.5);
    double err = std::fabs(x - n);
    double ierr = std::fabs(y);
    if (ierr > err)
      err = ierr;
    if (err > worst)
      worst = err;
    if (err > 0.25 || n < -0.5) {
      if (worst > csFftMaxErr_q)
        csFftMaxErr_q = worst;
      return 0;
    }
    int64_t v = (int64_t)n + carry;
    if (v < 0)
      return 0;
    dig[i] = (uint32_t)((uint64_t)v & mask);
    carry = v >> bits;
  }
  if (worst > csFftMaxErr_q)
    csFftMaxErr_q = worst;
  if (carry)
    return 0;
  uint64_t acc = 0;
  int accBits = 0;
  size_t o = 0;
  for (size_t i = 0; i < L; ++i) {
    acc |= (uint64_t)dig[i] << accBits;
    accBits += bits;
    while (accBits >= 32) {
      uint32_t word = (uint32_t)acc;
      acc >>= 32;
      accBits -= 32;
      if (o < outLimbs)
        r[o++] = word;
      else if (word)
        return 0;
    }
  }
  if (accBits) {
    uint32_t word = (uint32_t)acc;
    if (o < outLimbs)
      r[o++] = word;
    else if (word)
      return 0;
  }
  while (o < outLimbs)
    r[o++] = 0;
  return 1;
}

static void csFftPoint_q(double* ar, double* ai, const double* br, const double* bi, size_t L, int square) {
  size_t i = 0;
#if CS_FFT_AVX2
  if (square) {
    for (; i + 4 <= L; i += 4) {
      __m256d xr = _mm256_loadu_pd(ar + i);
      __m256d xi = _mm256_loadu_pd(ai + i);
      __m256d tr = _mm256_fmsub_pd(xr, xr, _mm256_mul_pd(xi, xi));
      __m256d ti = _mm256_mul_pd(_mm256_add_pd(xr, xr), xi);
      _mm256_storeu_pd(ar + i, tr);
      _mm256_storeu_pd(ai + i, ti);
    }
  } else {
    for (; i + 4 <= L; i += 4) {
      __m256d xr = _mm256_loadu_pd(ar + i);
      __m256d xi = _mm256_loadu_pd(ai + i);
      __m256d yr = _mm256_loadu_pd(br + i);
      __m256d yi = _mm256_loadu_pd(bi + i);
      __m256d tr = _mm256_fmsub_pd(xr, yr, _mm256_mul_pd(xi, yi));
      __m256d ti = _mm256_fmadd_pd(xr, yi, _mm256_mul_pd(xi, yr));
      _mm256_storeu_pd(ar + i, tr);
      _mm256_storeu_pd(ai + i, ti);
    }
  }
#endif
  for (; i < L; ++i) {
    double xr = ar[i];
    double xi = ai[i];
    double yr = square ? xr : br[i];
    double yi = square ? xi : bi[i];
    ar[i] = xr * yr - xi * yi;
    ai[i] = xr * yi + xi * yr;
  }
}

static int csFftMulFastTry_q(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* r, int slack) {
  size_t L = 0, da = 0, db = 0;
  int bits = csFftChooseBits_q(na, nb, slack, L, da, db);
  if (!bits)
    return 0;
  csFftWs_q& ws = csFftWs_v;
  if (!csFftGrow_q(ws, L))
    return 0;
  csFftSlot_q* tw = csFftTwiddles_q(ws, L);
  if (!tw)
    return 0;
  memset(ws.im, 0, L * sizeof(double));
  csFftUnpack_q(a, na, bits, ws.re, L);
  int square = (a == b) || (na == nb && memcmp(a, b, na * sizeof(uint32_t)) == 0);
  csFftDit_q(ws.re, ws.im, tw->re, tw->im, L, 0);
  if (square) {
    csFftPoint_q(ws.re, ws.im, 0, 0, L, 1);
  } else {
    memset(ws.im2, 0, L * sizeof(double));
    csFftUnpack_q(b, nb, bits, ws.re2, L);
    csFftDit_q(ws.re2, ws.im2, tw->re, tw->im, L, 0);
    csFftPoint_q(ws.re, ws.im, ws.re2, ws.im2, L, 0);
  }
  csFftDit_q(ws.re, ws.im, tw->re, tw->im, L, 1);
  return csFftPack_q(ws.re, ws.im, L, bits, 1.0 / (double)L, r, na + nb, ws.dig);
}

/**
 * @brief Multiplies two integers with a floating-point Fourier transform.
 * @param a First operand.
 * @param na Number of limbs of the first operand.
 * @param b Second operand.
 * @param nb Number of limbs of the second operand.
 * @param r Limb array of length at least na + nb.
 * @return 1 when the rounded product is exact, 0 when the caller must use the modular transform.
 */
CS_INLINE int csFftMulFast_q(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* r) {
  return csFftMulFastTry_q(a, na, b, nb, r, 46);
}
