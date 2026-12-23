// src/f4staging/f4blk_1419f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1419f4270
namespace f4m_1419f4270 {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 FUN_1419f4270(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_1419f4270

// @f4 0x1419f43f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419f43f0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x1419f43f0
void computePlaneSafe(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                      bool invert, hkVector4f& plane)
{
    hkVector4f edgeAB;
    edgeAB.setSub(b, a);
    hkVector4f edgeAC;
    edgeAC.setSub(c, a);

    hkVector4f normal;
    normal.setCross(edgeAB, edgeAC);
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    if (invert)
        plane.setNeg<4>(plane);
}
}   // namespace f4m_1419f43f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f45e0
namespace f4m_1419f45e0 {
extern __m128 DAT_143828470;

struct Vector4List_1419f45e0
{
    __m128* data;
    int32_t count;
};

void FUN_1419f45e0(Vector4List_1419f45e0* list, const __m128* input, __m128* output)
{
    __m128 acc = *input;
    int64_t count = list->count;
    if (count > 0)
    {
        __m128* data = list->data;
        __m128 limit = DAT_143828470;
        do
        {
            __m128 v = *data;
            data++;

            __m128 product = _mm_mul_ps(v, acc);
            __m128 swapped = _mm_unpackhi_ps(product, v);
            product = _mm_shuffle_ps(product, swapped, 0xc4);

            __m128 half = _mm_shuffle_ps(product, product, 0x4e);
            half = _mm_add_ps(half, product);
            __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
            quarter = _mm_add_ps(quarter, half);

            __m128 clamped = _mm_min_ps(limit, quarter);
            acc = _mm_sub_ps(acc, _mm_mul_ps(clamped, v));

            --count;
        } while (count != 0);
    }
    *output = acc;
}
}   // namespace f4m_1419f45e0

// @f4 0x1419f4650
namespace f4m_1419f4650 {
int FUN_1419f4650(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419f4650

// @f4 0x1419f4660
namespace f4m_1419f4660 {
// src: PC_PDB_2019 0x1419f4660

struct hkResult {
    int m_value;

    hkResult() {}
    hkResult(const hkResult& other) : m_value(other.m_value) {}
};

class hkMemoryAllocator {
public:
    int m_unused;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* data, int capacity, int alignment);
};

extern hkMemoryAllocator DAT_14382a4d0;

namespace hkgpCgoInternal {

struct HTriangle {
    int m_data[4];
};

struct SortedArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayCollector {
    SortedArray* m_output;

    ArrayCollector(SortedArray& output) : m_output(&output) {}
};

} // namespace hkgpCgoInternal

using hkgpCgoInternal::SortedArray;
using hkgpCgoInternal::ArrayCollector;

void FUN_1419f4780(const SortedArray& a, const SortedArray& b, ArrayCollector& collector);

void FUN_1419f4660(const SortedArray& a, const SortedArray& b, SortedArray& output)
{
    int capacity = output.m_capacityAndFlags & 0x3fffffff;
    output.m_size = 0;
    int total = a.m_size + b.m_size;
    if (capacity < total) {
        int newCapacity = total;
        int grown = capacity + capacity;
        if (newCapacity < grown) {
            newCapacity = grown;
        }
        hkArrayUtil::_reserve(DAT_14382a4d0, &output.m_data, newCapacity, 8);
    }
    FUN_1419f4780(a, b, ArrayCollector(output));
}
}   // namespace f4m_1419f4660

// @f4 0x1419f46f0
namespace f4m_1419f46f0 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct Counter_1419f46f0
{
    int unk00;      
    int unk04;      
    int value;      
};

struct Table_1419f46f0
{
    int unk00;      
    int unk04;      
    int unk08;      
    int count;      
};

struct Slot_1419f46f0
{
    Table_1419f46f0* table;      
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);
void* FUN_1419f49e0(Counter_1419f46f0* first, Counter_1419f46f0* second, Slot_1419f46f0* slot);

void* FUN_1419f46f0(Counter_1419f46f0* first, Counter_1419f46f0* second, Table_1419f46f0* table)
{
    int count = table->count;
    table->unk08 = 0;
    int capacity = first->value + second->value;
    count &= 0x3fffffff;

    Slot_1419f46f0 slot;
    if (count < capacity)
    {
        int doubled = count + count;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419f5d90*)&slot, &DAT_14382a4d0, (HashTable_1419f5d90*)table, capacity, 4);
    }

    slot.table = table;
    return FUN_1419f49e0(first, second, &slot);
}
}   // namespace f4m_1419f46f0

// @f4 0x1419f4780
namespace f4m_1419f4780 {
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  char topology[64];
  hkUlong m_index;
};
} // namespace hkgpIndexedMeshDefinitions
namespace hkgpCgoInternal {
struct HTriangle {
  hkgpIndexedMeshDefinitions::Triangle *m_triangle;
};
template <class T> struct ArrayCollector {
  hkArray<T> &m_items;
  void operator()(const T &item) const { m_items.pushBack(item); }
};
} // namespace hkgpCgoInternal
using namespace hkgpCgoInternal;
template <class T, class C>
void computeUnionOfSortedArray(const hkArray<T> &a, const hkArray<T> &b,
                               C &collector);
// src: PC_PDB_2019 0x1419f4780
template <>
void computeUnionOfSortedArray(const hkArray<HTriangle> &a,
                               const hkArray<HTriangle> &b,
                               ArrayCollector<HTriangle> &collector) {
  int i = 0, j = 0;
  const int nb = b.getSize();
  const int na = a.getSize();
  while (i < na && j < nb) {
    const HTriangle &lhs = a[i];
    const HTriangle &rhs = b[j];
    const hkUlong aIndex = lhs.m_triangle->m_index;
    const hkUlong bIndex = rhs.m_triangle->m_index;
    if (aIndex < bIndex) {
      collector(lhs);
      ++i;
    } else if (bIndex < aIndex) {
      collector(rhs);
      ++j;
    } else {
      collector(lhs);
      ++i;
      ++j;
    }
  }
  while (i < na)
    collector(a[i++]);
  while (j < nb)
    collector(b[j++]);
}
}   // namespace f4m_1419f4780

// @f4 0x1419f49e0
namespace f4m_1419f49e0 {
namespace hkgpCgoInternal
{
template <typename T>
struct ArrayCollector
{
    hkArray<T>* m_array;

    __forceinline void operator()(const T& value)
    {
        m_array->pushBack(value);
    }
};
}

template <typename T, typename Collector>
void computeUnionOfSortedArray(const hkArray<T>& a, const hkArray<T>& b, Collector& collector);

// src: PC_PDB_2019 0x1419f49e0
template <>
void computeUnionOfSortedArray<int, hkgpCgoInternal::ArrayCollector<int> >(
    const hkArray<int>& a, const hkArray<int>& b, hkgpCgoInternal::ArrayCollector<int>& collector)
{
    const int aSize = a.getSize();
    const int bSize = b.getSize();
    int i = 0;
    int j = 0;
    while (i < aSize && j < bSize)
    {
        if (a[i] < b[j])
        {
            collector(a[i]);
            ++i;
        }
        else if (b[j] < a[i])
        {
            collector(b[j]);
            ++j;
        }
        else
        {
            collector(a[i]);
            ++i;
            ++j;
        }
    }

    for (; i < aSize; ++i)
        collector(a[i]);
    for (; j < bSize; ++j)
        collector(b[j]);
}
}   // namespace f4m_1419f49e0

// @f4 0x1419f4de0
namespace f4m_1419f4de0 {
namespace hkAlgorithm
{
    template <class T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <class T, class L>
    void quickSort(T* pArr, int iSize, L cmpLess);
}

// The float instantiation of the recursive sort (shares its code with the int one).
void FUN_1419f4ee0(float* pArr, int lo, int hi, hkAlgorithm::less<float> cmpLess);

// src: PC_PDB_2019 0x1419f4de0
template <>
void hkAlgorithm::quickSort<float, hkAlgorithm::less<float> >(float* pArr, int iSize, hkAlgorithm::less<float> cmpLess)
{
    if (iSize > 1)
    {
        FUN_1419f4ee0(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace f4m_1419f4de0

// @f4 0x1419f4e20
namespace f4m_1419f4e20 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_1419f4fb0(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x1419f4e20
void FUN_1419f4e20(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_1419f4fb0(apData, 0, count - 1, less);
}
}   // namespace f4m_1419f4e20

// @f4 0x1419f4e60
namespace f4m_1419f4e60 {
// src: PC_PDB_2019 0x1419f4e60

// The element the sort orders.
struct HTriangle;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void FUN_1419f5080(HTriangle* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void FUN_1419f4e60(HTriangle* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        FUN_1419f5080(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1419f4e60

// @f4 0x1419f4ea0
namespace f4m_1419f4ea0 {
// src: PC_PDB_2019 0x1419f4ea0

class HTriangle {
public:
    void* m_triangle;
};

class Less {
};

extern void FUN_1419f51c0(HTriangle* pArr, int iFirst, int iLast, Less cmpLess);

void FUN_1419f4ea0(HTriangle* pArr, int iSize, Less cmpLess) {
    if (iSize > 1)
        FUN_1419f51c0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1419f4ea0

// @f4 0x1419f4ec0
namespace f4m_1419f4ec0 {
// src: PC_PDB_2019 0x1419f4ec0
// hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T>
class greater
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpCgoInternal
{
public:
	struct Set
	{
	};
};

template void hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>(hkgpCgoInternal::Set* pArr, int iSize, hkAlgorithm::greater<hkgpCgoInternal::Set> cmpLess);
}   // namespace f4m_1419f4ec0

// @f4 0x1419f4ee0
namespace f4m_1419f4ee0 {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f4ee0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<int, less<int> >(int* pArr, int d, int h, less<int> cmpLess);
}
}   // namespace f4m_1419f4ee0
