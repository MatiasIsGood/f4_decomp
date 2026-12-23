// src/f4staging/f4blk_141fd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141fdd0e0
namespace f4m_141fdd0e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fdd0e0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fdd0e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fdd0e0
template <>
void hkArray<Elem_141fdd0e0, Alloc_141fdd0e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fdd0e0::get(), this, newCap, static_cast<int>(sizeof(Elem_141fdd0e0)));
    }
    m_size = n;
}
}   // namespace f4m_141fdd0e0

// @f4 0x141fdd1c0
namespace f4m_141fdd1c0 {
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer vertices in hkcdConvexCellsTree3D::computeCellVertices: by the third coordinate, then the second, then the first.
unsigned int FUN_141fdd1c0(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace f4m_141fdd1c0

// @f4 0x141fdd950
namespace f4m_141fdd950 {
extern uint8_t DAT_142eabd58[];
extern void FUN_141f036d0(void);

uint64_t * FUN_141fdd950(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabd58);
  FUN_141f036d0();
  return argument1;
}
}   // namespace f4m_141fdd950

// @f4 0x141fdd990
namespace f4m_141fdd990 {
extern uint8_t DAT_142eabd58[];
extern void FUN_141f03fc0(void);

uint64_t * FUN_141fdd990(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eabd58);
  FUN_141f03fc0();
  return argument1;
}
}   // namespace f4m_141fdd990
