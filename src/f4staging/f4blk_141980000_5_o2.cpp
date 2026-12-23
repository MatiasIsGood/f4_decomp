// src/f4staging/f4blk_141980000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141985280
namespace f4m_141985280 {
// src: PC_PDB_2019 0x141985280

class hkRadixSort {
public:
    struct SortData32 {
        union {
            hkUint32 m_key;
            hkUint8 m_keys[4];
        };
        hkUint32 m_userData;
    };

    static void __cdecl sort32(SortData32* data, int numData, SortData32* buffer);
};

class hk1AxisSweep {
public:
    struct AabbInt : public hkAabbUint32 {
    };

    static void __cdecl sortAabbs(
        AabbInt* aabbs,
        int size,
        hkArrayBase<hkRadixSort::SortData32>& sortArray,
        hkArrayBase<AabbInt>& sortedAabbs);
};

void __cdecl hk1AxisSweep::sortAabbs(
    AabbInt* aabbs,
    int size,
    hkArrayBase<hkRadixSort::SortData32>& sortArray,
    hkArrayBase<AabbInt>& sortedAabbs)
{
    const int paddedSize = (size + 3) & ~3;
    for (int i = 0; i < paddedSize; ++i) {
        hkRadixSort::SortData32& sd = sortArray[i];
        const hkUint32 minX = aabbs[i].m_min[0];
        sd.m_userData = i;
        sd.m_key = minX;
    }
    hkRadixSort::sort32(sortArray.begin(), paddedSize, reinterpret_cast<hkRadixSort::SortData32*>(sortedAabbs.begin()));
    for (int i = 0; i < size; ++i) {
        const hkUint32 idx = sortArray[i].m_userData;
        hkString::memCpy16<sizeof(AabbInt)>(&sortedAabbs[i], &aabbs[idx]);
    }
    hkString::memCpy16(aabbs, sortedAabbs.begin(), static_cast<int>((size * sizeof(AabbInt)) >> 4));
}
}   // namespace f4m_141985280

// @f4 0x1419853e0
namespace f4m_1419853e0 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_1419853e0(int64_t argument1,int64_t argument2,int64_t *argument3)
{
  uint32_t *value1;

  if (*(uint32_t *)(argument3 + 1) == (*(uint32_t *)((int64_t)argument3 + 0xc) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(argument3), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*argument3 + (int64_t)(int)argument3[1] * 8);
  *(int *)(argument3 + 1) = (int)argument3[1] + 1;
  *value1 = *(uint32_t *)(argument2 + 0xc);
  value1[1] = *(uint32_t *)(argument1 + 0xc);
  return;
}
}   // namespace f4m_1419853e0

// @f4 0x141985450
namespace f4m_141985450 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_141985450(int64_t argument1,int64_t argument2,int64_t *argument3)
{
  uint32_t *value1;

  if (*(uint32_t *)(argument3 + 1) == (*(uint32_t *)((int64_t)argument3 + 0xc) & 0x3fffffff)) {
    FUN_1414d7200((uint64_t)(DAT_14382a4d0), (uint64_t)(argument3), (uint64_t)(8));
  }
  value1 = (uint32_t *)(*argument3 + (int64_t)(int)argument3[1] * 8);
  *(int *)(argument3 + 1) = (int)argument3[1] + 1;
  *value1 = *(uint32_t *)(argument1 + 0xc);
  value1[1] = *(uint32_t *)(argument2 + 0xc);
  return;
}
}   // namespace f4m_141985450

// @f4 0x1419854c0
namespace f4m_1419854c0 {
struct hkKeyPair {
  hkUint32 m_keyA, m_keyB;
};
class hk1AxisSweep {
public:
  struct AabbInt : hkAabbUint32 {
    hkUint32 getKey() const {
      return *reinterpret_cast<const hkUint32 *>(m_expansionMin);
    }
    hkUint32 yzDisjoint(const AabbInt &other) const {
      return ((m_max[1] - other.m_min[1]) | (m_max[2] - other.m_min[2]) |
              (other.m_max[1] - m_min[1]) | (other.m_max[2] - m_min[2])) &
             0x80000000u;
    }
    void addPair(const AabbInt &other, hkArray<hkKeyPair> &out) const {
      hkKeyPair &pair = out.expandOne();
      pair.m_keyA = getKey();
      pair.m_keyB = other.getKey();
    }
  };
};

template <int Flip>
void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt &,
                                const hk1AxisSweep::AabbInt *__restrict,
                                hkArray<hkKeyPair> &);
// src: PC_PDB_2019 0x1419854c0
template <>
void hk1AxisSweep_arrayScanList<1>(const hk1AxisSweep::AabbInt &query,
                                   const hk1AxisSweep::AabbInt *__restrict sxyz,
                                   hkArray<hkKeyPair> &pairsOut) {
  const hkUint32 maxX = query.m_max[0];
  while (sxyz[0].m_min[0] <= maxX) {
    hkUint32 d0 = query.yzDisjoint(sxyz[0]), d1 = query.yzDisjoint(sxyz[1]);
    hkUint32 d2 = query.yzDisjoint(sxyz[2]), d3 = query.yzDisjoint(sxyz[3]);
    if (!(d0 & d1 & d2 & d3)) {
      if (!d0)
        sxyz[0].addPair(query, pairsOut);
      if (!d1 && sxyz[1].m_min[0] <= maxX)
        sxyz[1].addPair(query, pairsOut);
      if (!d2 && sxyz[2].m_min[0] <= maxX)
        sxyz[2].addPair(query, pairsOut);
      if (!d3 && sxyz[3].m_min[0] <= maxX)
        sxyz[3].addPair(query, pairsOut);
    }
    sxyz += 4;
  }
}
}   // namespace f4m_1419854c0

// @f4 0x141985960
namespace f4m_141985960 {
struct AabbInt
{
    uint32_t minX;
    int32_t minY;
    int32_t minZ;
    uint32_t key;
    uint32_t maxX;
    int32_t maxY;
    int32_t maxZ;
    uint32_t pad;
};

struct hkKeyPair
{
    uint32_t m_keyA;
    uint32_t m_keyB;
};

struct PadSpuInt
{
    int m_storage;
};

static inline uint32_t overlapYZ(const AabbInt& query, const AabbInt& box)
{
    return ((query.maxY - box.minY) | (query.maxZ - box.minZ) | (box.maxY - query.minY) | (box.maxZ - query.minZ)) & 0x80000000;
}

hkKeyPair* FUN_141985960(const AabbInt& query, const AabbInt* __restrict sxyz, hkKeyPair* __restrict pairsOut, const hkKeyPair* __restrict end, PadSpuInt& numPairsSkipped)
{
    uint32_t qMaxX = query.maxX;
    if (sxyz[0].minX <= qMaxX)
    {
        do
        {
            uint32_t c0 = overlapYZ(query, sxyz[0]);
            uint32_t c1 = overlapYZ(query, sxyz[1]);
            uint32_t c2 = overlapYZ(query, sxyz[2]);
            uint32_t c3 = overlapYZ(query, sxyz[3]);
            if ((c0 & c1 & c2 & c3) == 0)
            {
                if (c0 == 0)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[0].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c1 == 0 && sxyz[1].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[1].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c2 == 0 && sxyz[2].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[2].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
                if (c3 == 0 && sxyz[3].minX <= qMaxX)
                {
                    if (pairsOut < end)
                    {
                        pairsOut->m_keyA = sxyz[3].key;
                        pairsOut->m_keyB = query.key;
                        pairsOut++;
                    }
                    else
                    {
                        numPairsSkipped.m_storage++;
                    }
                }
            }
            sxyz += 4;
        } while (sxyz[0].minX <= qMaxX);
    }
    return pairsOut;
}
}   // namespace f4m_141985960

// @f4 0x141985ce0
namespace f4m_141985ce0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141985ce0()
{
    return DAT_14382a4c8;
}

struct Element_141985ce0 {
    char bytes[0x20];
};

struct Array_141985ce0 {
    Element_141985ce0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141985ce0 (hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141985ce0* FUN_141985ce0(Array_141985ce0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141985ce0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141985ce0);
        data = (Element_141985ce0*)getAllocator_141985ce0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141985ce0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141985ce0

// @f4 0x141985de0
namespace f4m_141985de0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985de0)

struct hkMemoryAllocator_141985de0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141985de0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141985de0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985de0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985de0<Elem_141985de0>;
}   // namespace f4m_141985de0

// @f4 0x141985e40
namespace f4m_141985e40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985e40)

struct hkMemoryAllocator_141985e40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141985e40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141985e40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985e40*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985e40<Elem_141985e40>;
}   // namespace f4m_141985e40

// @f4 0x141985ea0
namespace f4m_141985ea0 {
// src: PC_PDB_2019 0x141985ea0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkKeyPair
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141985ea0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkKeyPair>;
}   // namespace f4m_141985ea0

// @f4 0x141985ef0
namespace f4m_141985ef0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985ef0)

struct hkMemoryAllocator_141985ef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141985ef0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141985ef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985ef0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985ef0<Elem_141985ef0>;
}   // namespace f4m_141985ef0

// @f4 0x141985f50
namespace f4m_141985f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141985f50)

struct hkMemoryAllocator_141985f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141985f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141985f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141985f50*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141985f50<Elem_141985f50>;
}   // namespace f4m_141985f50

// @f4 0x141985fb0
namespace f4m_141985fb0 {
struct QwordArray_141985fb0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_141985fb0* array, uint32_t itemSize);

uint64_t* FUN_141985fb0(QwordArray_141985fb0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141985fb0
