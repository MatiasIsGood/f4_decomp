// src/f4staging/f4blk_141fd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141fdab70
namespace f4m_141fdab70 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_141fdab70(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_141fdab70

// @f4 0x141fdac30
namespace f4m_141fdac30 {
// src: PC_PDB_2019 0x141fdac30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

namespace hkTrait {
template <int N>
struct TraitBool {};
}

struct hkcdConvexCellsCollection {
    struct CellIdDiscriminant {};
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get(this).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>) {
    for (int i = n - 1; i >= 0; --i) {
        t[i].~T();
    }
}

template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> >(
    hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>* t,
    int n,
    hkTrait::TraitBool<0>);
}   // namespace f4m_141fdac30

// @f4 0x141fdacb0
namespace f4m_141fdacb0 {
extern "C" const __m128 DAT_142eab9f0;
extern "C" const unsigned char DAT_142dcab80[];

struct __declspec(align(32)) hkQuadUlong {
    __m128i m_quad[2];
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    template <int N>
    __int64 horizontalMax() const;

    template <int N>
    int getIndexOfMaxComponent() const;
};

// src: PC_PDB_2019 0x141fdacb0
template <>
int hkInt64Vector4::getIndexOfMaxComponent<3>() const
{
    __int64 hmax = horizontalMax<3>();
    int low = (int)hmax;
    int high = (int)(hmax >> 32);
    __m128i hmaxVec = _mm_set_epi32(high, low, high, low);

    __m128 cmp0 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[0], hmaxVec));
    __m128 cmp1 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[1], hmaxVec));
    __m128 lo = _mm_shuffle_ps(cmp0, cmp1, 0x88);
    __m128 hi = _mm_shuffle_ps(cmp0, cmp1, 0xdd);
    __m128 eq = _mm_and_ps(hi, lo);
    __m128 masked = _mm_and_ps(eq, DAT_142eab9f0);
    int mask = _mm_movemask_ps(masked);
    return DAT_142dcab80[mask];
}
}   // namespace f4m_141fdacb0

// @f4 0x141fdae40
namespace f4m_141fdae40 {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Math/Vector/hkIntVector.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;
typedef __m128i hkQuadUint;

class hkIntVector
{
public:
    hkQuadUint m_quad;
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkIntVector, hkUint32 (*)(const hkIntVector&, const hkIntVector&)>(
    hkIntVector* pArr, int d, int h, hkUint32 (*cmpLess)(const hkIntVector&, const hkIntVector&));
}   // namespace f4m_141fdae40
