// src/f4staging/f4blk_141a10000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <smmintrin.h>

// @f4 0x141a13580
namespace f4m_141a13580 {
union LARGE_INTEGER {
  __int64 QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceCounter(LARGE_INTEGER *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(LARGE_INTEGER *);
extern double DAT_145b0a4a8;
extern int DAT_1438cc1a0;
static inline unsigned __int64 counterTicks() {
  LARGE_INTEGER stamp;
  QueryPerformanceCounter(&stamp);
  return stamp.QuadPart;
}
static inline __int64 counterFrequency() {
  LARGE_INTEGER rate;
  QueryPerformanceFrequency(&rate);
  return rate.QuadPart;
}
namespace hkbInternal {
// src: PC_PDB_2019 0x141a13580
double hks_calculateFrequency() {
  if (DAT_145b0a4a8 != 0)
    return DAT_145b0a4a8;
  int tmp[255];
  unsigned sum = 0;
  int i = 0;
  if (DAT_1438cc1a0 >= 2) {
    __m128i ramp = _mm_set_epi32(3, 2, 1, 0);
    __m128i scale = _mm_set1_epi32(255);
    int *p = tmp;
    for (; i < 252; i += 4, p += 4) {
      __m128i v = _mm_set1_epi32(i);
      v = _mm_add_epi32(v, ramp);
      v = _mm_mullo_epi32(v, scale);
      _mm_storeu_si128(reinterpret_cast<__m128i *>(p), v);
    }
  }
  __int64 idx = i;
  if (i < 255) {
    int val = i * 255;
    do {
      tmp[idx] = val;
      val += 255;
      ++idx;
    } while (val < 255 * 255);
  }
  for (int j = 0; j < 255; ++j)
    sum += tmp[j];
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  unsigned __int64 startTicks = counterTicks();
  unsigned __int64 cycles = __rdtsc();
  QueryPerformanceCounter(&now);
  while (static_cast<unsigned __int64>(now.QuadPart - startTicks) < 10) {
    for (int j = 0; j < 1000000; ++j)
      sum += tmp[((j + 10) * sum) % 255];
    QueryPerformanceCounter(&now);
  }
  unsigned __int64 endCycles = __rdtsc();
  QueryPerformanceCounter(&now);
  tmp[sum % 255] = 0;
  __int64 rate = counterFrequency();
  unsigned __int64 ticks = now.QuadPart - startTicks;
  return DAT_145b0a4a8 = (endCycles - cycles) / (double(ticks) / rate) * 0.001;
}
} // namespace hkbInternal
}   // namespace f4m_141a13580
