// src/f4staging/f4blk_141f20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141f20820
namespace f4m_141f20820 {
void FUN_141f208d0(__m128i* output, const __m128i* input, uint32_t count);
void FUN_141f20c90(__m128i* output, const __m128i* input, uint32_t count);

struct WideValue_141f20820 {
    __m128 low;
    __m128 high;
};

struct WideIntValue_141f20820 {
    __m128i low;
    __m128i high;
};

struct Work_141f20820 {
    __m128i first;
    __m128i second;
    __m128i part0;
    __m128i part1;
};

void FUN_141f20820(WideIntValue_141f20820* result, const WideValue_141f20820* value, int shift)
{
    Work_141f20820 work;
    int count;
    __m128 v0 = _mm_load_ps((const float*)&value->low);
    __m128 v1 = _mm_load_ps((const float*)&value->high);

    _mm_store_ps((float*)&work.part0, v0);
    _mm_store_si128(&work.part1, _mm_castps_si128(v1));

    if (shift > 128) {
        count = shift - 128;
        if (shift > count) {
            work.part0 = work.part1;
            work.part1 = _mm_setzero_si128();
        }
    } else {
        count = shift;
    }

    FUN_141f208d0(&work.second, &work.part0, count);
    FUN_141f20c90(&work.first, &work.part1, 128 - count);
    result->low = _mm_or_si128(work.first, work.second);
    FUN_141f208d0(&result->high, &work.part1, count);
}
}   // namespace f4m_141f20820

// @f4 0x141f20f30
namespace f4m_141f20f30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f20f30 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f20f30 {
    uint8_t unk00[4];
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

// src: PC_PDB_2019 0x141f20f30
template <>
void hkArray<Elem_141f20f30, Alloc_141f20f30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f20f30::get(), this, newCap, static_cast<int>(sizeof(Elem_141f20f30)));
    }
    m_size = n;
}
}   // namespace f4m_141f20f30

// @f4 0x141f20f90
namespace f4m_141f20f90 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkIntVector
{
public:
    __m128i m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f20f90
template <>
void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int size, const hkIntVector& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkIntVector));
    }
    int count = size - m_size;
    hkIntVector* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkIntVector(fill);
    }
    m_size = size;
}
}   // namespace f4m_141f20f90
