// src/f4staging/f4blk_141980000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1419840c0
namespace f4m_1419840c0 {
class hkgpConvexHullImpl;
class hkgpConvexHullImpl {
public:
    struct Triangle;
public:
    void removeTriangle(hkgpConvexHullImpl::Triangle * t);
};

extern uint8_t * DAT_14382a4d0;

// src: PC_PDB_2019 0x1419840c0
void hkgpConvexHullImpl::removeTriangle(hkgpConvexHullImpl::Triangle * t)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)t;
    int *v1;
    int64_t v2;
    int64_t *v3;
    int64_t *v4;
    struct { uint8_t *v; } w_v5;
    int64_t v6;

    w_v5.v = a1 + 0x10;
    v6 = 3;
    do {
        v2 = *(int64_t *)w_v5.v;
        v1 = (int *)(v2 + 0x30);
        *v1 = *v1 + -1;
        if (*(int *)(v2 + 0x30) == 0) {
            v3 = *(int64_t **)w_v5.v;
            v2 = *v3;
            v4 = (int64_t *)v3[1];
            if (v2 != 0) {
                *(int64_t **)(v2 + 8) = v4;
            }
            if (v4 != (int64_t *)0x0) {
                *v4 = v2;
            }
            else {
                *(int64_t *)(self + 0x30) = v2;
            }
            *(int *)(self + 0x38) = *(int *)(self + 0x38) + -1;
            v2 = v3[8];
            v1 = (int *)(v2 + 0xa18);
            *v1 = *v1 + -1;
            if (*v1 == 0) {
                if (*(int64_t *)(v2 + 0xa08) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa08) + 0xa10) = *(uint64_t *)(v2 + 0xa10);
                }
                else {
                    *(uint64_t *)(self + 0x28) = *(uint64_t *)(v2 + 0xa10);
                }
                if (*(int64_t *)(v2 + 0xa10) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa10) + 0xa08) = *(uint64_t *)(v2 + 0xa08);
                }
                (*(void (**)(uint8_t * *, int64_t, uint64_t))(DAT_14382a4d0 + 0x10))(&DAT_14382a4d0,v2,0xa20);
            }
        }
        w_v5.v = w_v5.v + 8;
        v6 = v6 + -1;
    } while (v6 != 0);
    v6 = *(int64_t *)a1;
    v3 = *(int64_t **)(a1 + 8);
    if (v6 != 0) {
        *(int64_t **)(v6 + 8) = v3;
    }
    if (v3 != (int64_t *)0x0) {
        *v3 = v6;
    }
    else {
        *(int64_t *)(self + 0x48) = v6;
    }
    *(int *)(self + 0x50) = *(int *)(self + 0x50) + -1;
    v6 = *(int64_t *)(a1 + 0x70);
    v1 = (int *)(v6 + 0x1018);
    *v1 = *v1 + -1;
    if (*v1 == 0) {
        if (*(int64_t *)(v6 + 0x1008) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1008) + 0x1010) = *(uint64_t *)(v6 + 0x1010);
        }
        else {
            *(uint64_t *)(self + 0x40) = *(uint64_t *)(v6 + 0x1010);
        }
        if (*(int64_t *)(v6 + 0x1010) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1010) + 0x1008) = *(uint64_t *)(v6 + 0x1008);
        }
        (*(void (**)(uint8_t * *, int64_t, uint64_t))(DAT_14382a4d0 + 0x10))(&DAT_14382a4d0,v6,0x1020);
    }
    return;
}
}   // namespace f4m_1419840c0

// @f4 0x141984230
namespace f4m_141984230 {
void FUN_141984230(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141984230

// @f4 0x141984260
namespace f4m_141984260 {
namespace hkgpConvexHullImpl {
struct Edge;
struct Vertex;
struct Triangle {
    Triangle* previous;
    Triangle* next;
    Vertex* vertices[3];
    uintptr_t links[3];
};
}

namespace hkgpTopology {
template<class E, class V, class T, class P> class Edge {
public:
    T* triangle;
    int index;

    Edge opposite() const {
        uintptr_t link = triangle->links[index];
        Edge other;
        other.index = static_cast<int>(link) & 3;
        other.triangle = reinterpret_cast<T*>(link & ~uintptr_t(3));
        return other;
    }
    void clear() const { triangle->links[index] = 0; }
    void unbind() const;
};
using namespace hkgpConvexHullImpl;
// src: PC_PDB_2019 0x141984260
template<> void Edge<hkgpConvexHullImpl::Edge, Vertex, Triangle, Vertex*>::unbind() const {
    if (opposite().triangle)
        opposite().clear();
    clear();
}
}
}   // namespace f4m_141984260

// @f4 0x1419842a0
namespace f4m_1419842a0 {
extern __m128i DAT_143838940;
extern __m128i DAT_143838950;

void FUN_1419842a0(__m128i* out, const __m128i* in, uint32_t value)
{
    __m128i lo = _mm_load_si128(in);
    __m128i hi = _mm_load_si128(in + 1);

    __m128i signLo = _mm_srai_epi32(lo, 31);
    __m128i signHi = _mm_srai_epi32(hi, 31);

    signLo = _mm_or_si128(signLo, DAT_143838940);
    signHi = _mm_or_si128(signHi, DAT_143838940);

    lo = _mm_xor_si128(signLo, lo);
    hi = _mm_xor_si128(signHi, hi);

    lo = _mm_srli_epi32(lo, 1);
    hi = _mm_srli_epi32(hi, 1);

    hi = _mm_add_epi32(hi, DAT_143838950);

    lo = _mm_insert_epi16(lo, (int)value, 6);
    value >>= 16;
    lo = _mm_insert_epi16(lo, (int)value, 7);

    _mm_store_si128(out, lo);
    _mm_store_si128(out + 1, hi);
}
}   // namespace f4m_1419842a0

// @f4 0x141984bb0
namespace f4m_141984bb0 {
int64_t FUN_141984bb0(int64_t argument1,int argument2,int *argument3,int argument4,int *argument5)
{
  uint32_t *value1;
  int *value2;
  uint32_t value3;
  int value4;
  int value5;
  int value6;
  int value7;
  int *value8;
  int *value9;
  uint32_t value10;
  int *value11;
  uint32_t value12;
  uint32_t value13;
  uint32_t value14;

  argument2 = argument2 + -1;
  value2 = argument3 + (int64_t)argument4 * 2;
  *argument5 = 0;
  value8 = argument3;
  if (0 < argument2) {
    value9 = (int *)(argument1 + 0x18);
    do {
      value3 = value9[-2];
      if ((uint32_t)value9[2] <= value3) {
        value11 = value9 + 0xb;
        do {
          value4 = *value9;
          value5 = value9[-1];
          value7 = value9[-5];
          value6 = value9[-4];
          value10 = (value5 - value11[-8] | value4 - value11[-7] | value11[-3] - value6 |
                    value11[-4] - value7) & 0x80000000;
          value13 = (value4 - value11[1] | value11[5] - value6 | value11[4] - value7 | value5 - *value11)
                    & 0x80000000;
          value12 = (value5 - value11[8] | value4 - value11[9] | value11[0xd] - value6 |
                     value11[0xc] - value7) & 0x80000000;
          value14 = (value5 - value11[0x10] | value4 - value11[0x11] | value11[0x15] - value6 |
                     value11[0x14] - value7) & 0x80000000;
          if ((value10 & value14 & value12 & value13) == 0) {
            if (value10 == 0) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[-6];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value13 == 0) && ((uint32_t)value11[-1] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[2];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value12 == 0) && ((uint32_t)value11[7] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[10];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value14 == 0) && ((uint32_t)value11[0xf] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[0x12];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
          }
          value11 = value11 + 0x20;
          value1 = (uint32_t *)(value11 - 9);
        } while (*value1 <= value3);
      }
      argument2 = argument2 + -1;
      value9 = value9 + 8;
    } while (0 < argument2);
  }
  return ((int64_t)value8 - (int64_t)argument3) >> 3;
}
}   // namespace f4m_141984bb0
