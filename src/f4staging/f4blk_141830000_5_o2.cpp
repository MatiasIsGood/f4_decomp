// src/f4staging/f4blk_141830000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141835140
namespace f4m_141835140 {
struct Item_141835140 {
    int32_t key;
    uint8_t unk04[0x34];
};

struct ItemTable_141835140 {
    uint8_t unk00[8];
    Item_141835140* items;
    int32_t count;
};

Item_141835140* FUN_141835140(ItemTable_141835140* table, int32_t key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        Item_141835140* item = table->items;
        do {
            if (item->key == key)
                return &table->items[index];
            ++i;
            ++index;
            item = (Item_141835140*)((uint8_t*)item + 0x38);
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141835140

// @f4 0x141835180
namespace f4m_141835180 {
struct Object_141835180
{
    char unk00[0x30];
    uint8_t flag;        
    char unk31[7];
};

struct Container_141835180
{
    char unk00[8];
    Object_141835180* entries;   
    int count;                  
};

bool FUN_141835180(Container_141835180* container)
{
    int64_t count = container->count;
    int64_t index = 0;
    if (count > 0) {
        Object_141835180* entry = container->entries;
        do {
            if (entry->flag != 0)
                return false;
            ++index;
            ++entry;
        } while (index < count);
    }
    return true;
}
}   // namespace f4m_141835180

// @f4 0x1418351b0
namespace f4m_1418351b0 {
extern uint8_t DAT_142c4bb84[];
extern uint8_t DAT_142c5aa80[];
extern uint8_t DAT_142dcb664[];
extern void FUN_1416ddfb0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1416de070(uint64_t, uint64_t, uint64_t);
extern void FUN_1416de130(uint64_t);
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern uint64_t FUN_14174d150(uint64_t, uint64_t);

void FUN_1418351b0(uint32_t *argument1,int argument2)
{
  uint32_t *value1;
  uint64_t value2;
  uint32_t *value3;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value3 = (uint32_t *)((int64_t)argument2 * 0x38 + *(int64_t *)(argument1 + 2));
  if ((*(char *)((int64_t)value3 + 0x31) != '\0') && (1 < (int)value3[4])) {
    FUN_1416de070((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = *(uint32_t **)(value3 + 6);
    value2 = FUN_14174d030((uint64_t)(buffer228), (uint64_t)("Edge ("));
    value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(*value3));
    value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(DAT_142c5aa80));
    value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(*argument1));
    value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(") has inconsistent winding in triangles "));
    value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(*value1));
    value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(DAT_142dcb664));
    value2 = FUN_14174d150((uint64_t)(value2), (uint64_t)(value1[1]));
    FUN_14174d030((uint64_t)(value2), (uint64_t)(DAT_142c4bb84));
    FUN_1416ddfb0((uint64_t)(0xabba1daf), (uint64_t)(buffer208), (uint64_t)("Misc\\hkGeometryUtils.cpp"), (uint64_t)(0xfe));
    FUN_1416de130((uint64_t)(buffer228));
  }
  return;
}
}   // namespace f4m_1418351b0

// @f4 0x141835570
namespace f4m_141835570 {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

namespace
{
    // A triangle is degenerate when any two of its vertex indices are the same.
    // src: PC_PDB_2019 0x141835570
    bool hkTriangle_isDegenerate(const hkGeometry::Triangle& a)
    {
        return a.m_a == a.m_b || a.m_a == a.m_c || a.m_b == a.m_c;
    }
}
}   // namespace f4m_141835570

// @f4 0x1418355a0
namespace f4m_1418355a0 {
struct Object_1418355a0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

bool FUN_1418355a0(const Object_1418355a0* lhs, const Object_1418355a0* rhs)
{
    uint32_t lhsA = lhs->a;
    uint32_t rhsA = rhs->a;
    bool result;

    if (lhsA == rhsA
        && lhs->b == rhs->b
        && lhs->c == rhs->c)
    {
        result = true;
    }
    else
    {
        uint32_t rhsB = rhs->b;
        if (lhsA == rhsB
            && lhs->b == rhs->c
            && lhs->c == rhsA)
        {
            result = true;
        }
        else if (lhsA == rhs->c
            && lhs->b == rhsA
            && lhs->c == rhsB)
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}
}   // namespace f4m_1418355a0

// @f4 0x1418355f0
namespace f4m_1418355f0 {
namespace hkGeometry {
struct Triangle {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};
}

// src: PC_PDB_2019 0x1418355f0
unsigned __int64 hashTriangle(const hkGeometry::Triangle& t1)
{
    return (((unsigned __int64)(t1.a & 0x1fffff) << 21) | (t1.b & 0x1fffff)) << 21 | (t1.c & 0x1fffff);
}
}   // namespace f4m_1418355f0

// @f4 0x141835620
namespace f4m_141835620 {
struct Object_141835620
{
    __m128 v;
};

__m128* FUN_141835620(__m128* output, const Object_141835620* factor, const Object_141835620* a, const Object_141835620* b)
{
    __m128* result = output;
    __m128 x = a->v;
    __m128 y = b->v;
    __m128 s = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xc9), y);
    y = _mm_mul_ps(_mm_shuffle_ps(y, y, 0xc9), x);
    __m128 d = _mm_shuffle_ps(_mm_sub_ps(y, s), _mm_sub_ps(y, s), 0xc9);
    d = _mm_mul_ps(d, factor->v);
    __m128 r = _mm_shuffle_ps(d, d, 0x55);
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0));
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0xaa));
    *result = r;
    return result;
}
}   // namespace f4m_141835620

// @f4 0x141835670
namespace f4m_141835670 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_141835670(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_141835670

// @f4 0x1418356b0
namespace f4m_1418356b0 {
struct Allocator_1418356b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_1418356b0(Allocator_1418356b0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_1418356b0

// @f4 0x1418356f0
namespace f4m_1418356f0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_1418356f0(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_1418356f0

// @f4 0x141835730
namespace f4m_141835730 {
// src: PC_PDB_2019 0x141835730
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* FUN_141835730(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_141835730

// @f4 0x141835870
namespace f4m_141835870 {
void FUN_141834c30(void* item, void* arg);

struct Item56_141835870
{
    uint8_t unk00[0x38];                  
};

void FUN_141835870(Item56_141835870* items, int count, void* arg)
{
    Item56_141835870* item = items;
    for (int i = 0; i < count; ++i) {
        if (item != 0) {
            FUN_141834c30(item, arg);
        }
        ++item;
    }
}
}   // namespace f4m_141835870

// @f4 0x1418358c0
namespace f4m_1418358c0 {
extern void FUN_141834580(uint64_t, uint64_t);

void FUN_1418358c0(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        FUN_141834580((uint64_t)(argument1), (uint64_t)(argument3));
      }
      argument1 = argument1 + 0x18;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1418358c0

// @f4 0x1418359a0
namespace f4m_1418359a0 {
// src: PC_PDB_2019 0x1418359a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Inner24_1418359a0
{
	char m_pad[24];
};

class ArrInner_1418359a0
{
public:
	Inner24_1418359a0* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24_1418359a0));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt_1418359a0
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt_1418359a0() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1418359a0
{
	char m_pad0[8];
	ArrInner_1418359a0 m_inner;
	ArrInt_1418359a0 m_ints;
	char m_pad1[0x10];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1418359a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<Elem_1418359a0>(Elem_1418359a0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_1418359a0

// @f4 0x141835a60
namespace f4m_141835a60 {
void FUN_141836620(void* entry);

struct Object_141835a60 {
    char unk00[0x18];
};

struct Table_141835a60 {
    Object_141835a60 entries[1];
};

void FUN_141835a60(Table_141835a60* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_141836620(&table->entries[index]);
    }
}
}   // namespace f4m_141835a60

// @f4 0x141835b30
namespace f4m_141835b30 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_141835b90(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141835b30
void FUN_141835b30(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_141835b90(apData, 0, count - 1, less);
}
}   // namespace f4m_141835b30

// @f4 0x141835b50
namespace f4m_141835b50 {
// src: PC_PDB_2019 0x141835b50

struct triInfo
{
};

struct sortByIndex
{
};

namespace hkAlgorithm
{

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<triInfo, sortByIndex>(triInfo *pArr, int iSize, sortByIndex cmpLess);

}   // namespace hkAlgorithm
}   // namespace f4m_141835b50

// @f4 0x141835b70
namespace f4m_141835b70 {
// src: PC_PDB_2019 0x141835b70
// hkAlgorithm::quickSort<triInfo, sortByKey>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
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

struct triInfo
{
};

struct sortByKey
{
};

template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo* pArr, int iSize, sortByKey cmpLess);
}   // namespace f4m_141835b70

// @f4 0x141835b90
namespace f4m_141835b90 {
// src: PDB 1.10.155

struct __declspec(align(16)) VertexRef_141835b90 {
    __m128 pos;
    uint32_t idx;
    __forceinline VertexRef_141835b90() {}
    __forceinline VertexRef_141835b90(const VertexRef_141835b90& o) : pos(o.pos), idx(o.idx) {}
    __forceinline VertexRef_141835b90& operator=(const VertexRef_141835b90& o) { pos = o.pos; idx = o.idx; return *this; }
};
struct LessVRef_141835b90 {
    __forceinline bool operator()(const VertexRef_141835b90& a, const VertexRef_141835b90& b) const {
        return _mm_ucomilt_ss(a.pos, b.pos) != 0;
    }
};

void quickSortRecursive_141835b90(
    VertexRef_141835b90* pArr,
    int d,
    int h,
    LessVRef_141835b90 cmpLess)
{
    int i, j;
    __declspec(align(16)) VertexRef_141835b90 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                VertexRef_141835b90& a = pArr[i];
                VertexRef_141835b90& b = pArr[j];
                __declspec(align(16)) VertexRef_141835b90 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835b90(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835b90

// @f4 0x141835cc0
namespace f4m_141835cc0 {
// src: PDB 1.10.155

struct TriInfo_141835cc0 {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByIndex_141835cc0 {
    __forceinline bool operator()(const TriInfo_141835cc0& a, const TriInfo_141835cc0& b) const {
        return a.index < b.index;
    }
};

void quickSortRecursive_141835cc0(
    TriInfo_141835cc0* pArr,
    int d,
    int h,
    SortByIndex_141835cc0 cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo_141835cc0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo_141835cc0& a = pArr[i];
                TriInfo_141835cc0& b = pArr[j];
                __declspec(align(16)) TriInfo_141835cc0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835cc0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835cc0

// @f4 0x141835de0
namespace f4m_141835de0 {
// src: PDB 1.10.155

struct TriInfo_141835de0 {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByKey_141835de0 {
    __forceinline bool operator()(const TriInfo_141835de0& a, const TriInfo_141835de0& b) const {
        return (a.key < b.key) || (a.key == b.key && a.index < b.index);
    }
};

void quickSortRecursive_141835de0(
    TriInfo_141835de0* pArr,
    int d,
    int h,
    SortByKey_141835de0 cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo_141835de0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo_141835de0& a = pArr[i];
                TriInfo_141835de0& b = pArr[j];
                __declspec(align(16)) TriInfo_141835de0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141835de0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141835de0

// @f4 0x141835f10
namespace f4m_141835f10 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141835f10()
{
    return DAT_14382a4d0;
}

struct Element_141835f10 {
    char bytes[0x20];
};

struct Array_141835f10 {
    Element_141835f10* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141835f10 (hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141835f10* FUN_141835f10(Array_141835f10* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141835f10* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141835f10);
        data = (Element_141835f10*)getAllocator_141835f10().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141835f10);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141835f10
