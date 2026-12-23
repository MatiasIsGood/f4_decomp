// src/f4staging/f4blk_1419e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419e7360
namespace f4m_1419e7360 {
struct __declspec(align(16)) hkAabb24_16_24 {
  union Coords {
    unsigned __int64 m_u64;
    unsigned m_words[2];
  };
  Coords m_min, m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 {
  unsigned m_key;
};
extern const __m128i DAT_14383af50;
extern const __m128i DAT_142df0130;

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA, m_keyB;
  };
  static int collideSIMD(const AABB *pa, int numA, void *buffer,
                         int bufferSizeInBytes, KeyPair *__restrict pairsOut,
                         int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};
template <class Pair>
static inline Pair *emit(const hkAabb24_16_24_WithKey &a,
                         const hkAabb24_16_24_WithKey &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = a.m_key;
    out->m_keyB = b.m_key;
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}
template <class AABB, class KeyPair>
static __forceinline KeyPair *
scan(const AABB *pa, const AABB *__restrict boxes, const unsigned short *lo,
     const unsigned short *hi, KeyPair *__restrict out, const KeyPair *end,
     hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = pa->m_max.m_words[1];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = DAT_142df0130;
  while (boxes[0].m_min.m_words[1] <= maxX) {
    hkIntVector minB, maxB, overlap, zero;
    minB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(lo));
    maxB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(hi));
    minB.setSubU32(maxA, minB);
    maxB.setSubU32(maxB, minA);
    overlap.setOr(minB, maxB);
    overlap.setAnd(overlap, signMask);
    zero.setZero();
    int hit = overlap.compareEqualS32(zero).getMask();
    if (hit) {
      if (hit & 1)
        out = emit(*pa, boxes[0], out, end, numPairsSkippedOut);
      if ((hit & 2) && boxes[1].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e7360
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collideSIMD(const AABB *pa, int numA, void *buffer,
                                        int bufferSizeInBytes,
                                        KeyPair *__restrict pairsOut,
                                        int maxNumPairs,
                                        hkPadSpu<int> &numPairsSkippedOut) {
  unsigned short *minYZ = static_cast<unsigned short *>(buffer);
  unsigned short *maxYZ = minYZ + 2 * ((numA + 3) & ~3) + 16;
  int i = 0;
  for (; i < numA; i += 4) {
    hkIntVector a;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i]));
    hkIntVector b;
    b.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 1]));
    hkIntVector c;
    c.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 2]));
    hkIntVector d;
    d.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 3]));
    a.setShiftLeft128<2>(a);
    b.setShiftLeft128<2>(b);
    c.setShiftLeft128<2>(c);
    d.setShiftLeft128<2>(d);
    a.setPermutation<hkVectorPermutation::XZYW>(a);
    b.setPermutation<hkVectorPermutation::XZYW>(b);
    c.setPermutation<hkVectorPermutation::XZYW>(c);
    d.setPermutation<hkVectorPermutation::XZYW>(d);
    hkIntVector ac, bd, min4, max4;
    ac.setMergeHead32(a, c);
    bd.setMergeHead32(b, d);
    min4.setMergeHead32(ac, bd);
    max4.setMergeTail32(ac, bd);
    min4.store<4>(reinterpret_cast<hkUint32 *>(minYZ + 2 * i));
    max4.store<4>(reinterpret_cast<hkUint32 *>(maxYZ + 2 * i));
  }
  const __m128i sentinel = DAT_14383af50;
  _mm_store_si128(reinterpret_cast<__m128i *>(maxYZ + 2 * i),
                  _mm_setzero_si128());
  _mm_store_si128(reinterpret_cast<__m128i *>(minYZ + 2 * i), sentinel);
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (--numA; numA > 0; --numA, ++pa) {
    minYZ += 2;
    maxYZ += 2;
    out = scan(pa, pa + 1, minYZ, maxYZ, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb24_16_24_WithKey>;
}   // namespace f4m_1419e7360

// @f4 0x1419e7650
namespace f4m_1419e7650 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void FUN_1419e7650(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1419e7790(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::FUN_1419e7650(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)DAT_14382a4d0)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)DAT_14382a4d0)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    FUN_1419e7790(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace f4m_1419e7650

// @f4 0x1419e7790
namespace f4m_1419e7790 {
__declspec(align(16)) struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hkString
{
    static void memCpy16(void* dst, const void* src, int numQuads)
    {
        const __m128* srcQuad = reinterpret_cast<const __m128*>(src);
        __m128* dstQuad = reinterpret_cast<__m128*>(dst);
        for (int i = numQuads; i != 0; i--)
            *(dstQuad++) = *(srcQuad++);
    }
};

class hkContainerHeapAllocator;

template <class T, class A>
struct hkArray
{
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkRadixSort
{
    struct SortData16
    {
        unsigned short m_key;
        unsigned short m_userData;
    };
    static void sort16(SortData16* data, int numPoints, SortData16* buffer);
};

template <class K, class A>
class hk1AxisSweepT
{
public:
    static void sortAabbs(A* aabbs, int size, hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortBuffer,
                          hkArray<A, hkContainerHeapAllocator>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7790
template <>
void hk1AxisSweepT<unsigned short, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size,
    hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortArray,
    hkArray<hkAabb16, hkContainerHeapAllocator>& sortedAabbs)
{
    hkRadixSort::SortData16* sortData = sortArray.begin();
    int size4 = (size + 3) & ~3;
    {
        for (int i = 0; i < size4; i++)
        {
            hkRadixSort::SortData16& sd = sortData[i];
            sd.m_key = aabbs[i].m_min[0];
            sd.m_userData = (unsigned short)(i);
        }
        for (int i = size; i < size4; i++)
        {
            sortData[i].m_key = 0xffff;
        }
    }
    hkRadixSort::sort16(sortData, size4, sortArray.begin() + size4);
    for (int i = 0; i < size; i++)
        sortedAabbs[i] = aabbs[sortData[i].m_userData];
    hkString::memCpy16(aabbs, sortedAabbs.begin(), size);
}
}   // namespace f4m_1419e7790

// @f4 0x1419e7890
namespace f4m_1419e7890 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void FUN_1419e7890(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1419e79d0(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::FUN_1419e7890(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)DAT_14382a4d0)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)DAT_14382a4d0)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    FUN_1419e79d0(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace f4m_1419e7890

// @f4 0x1419e79d0
namespace f4m_1419e79d0 {
/// A 16 bit integer AABB.
struct hkAabb16
{
	public:

		__declspec(align(16)) hkUint16 m_min[3];
		hkUint16 m_key;
		hkUint16 m_max[3];
		hkUint16 m_key1;
};

class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

			/// sort data according to m_key
		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

/// Fast 1-axis sweep implementation
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e79d0
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = aabbs[i].m_min[0];
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size);
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb16>& tempAabbs);
}   // namespace f4m_1419e79d0

// @f4 0x1419e7ad0
namespace f4m_1419e7ad0 {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void FUN_1419e7ad0(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1419e7c10(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::FUN_1419e7ad0(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        (&sortBuffer.m_data)[0] = (SortData16*)((hkMemoryAllocator*)&DAT_14382a4d0)->bufAlloc(reqBytes);
        sortData = sortBuffer.m_data;
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 32;
        (&tempAabbs.m_data)[0] = (hkAabb16*)((hkMemoryAllocator*)&DAT_14382a4d0)->bufAlloc(reqBytes);
        aabbData = tempAabbs.m_data;
        aabbCap = reqBytes / 32;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    (&tempAabbs.m_size)[0] = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    FUN_1419e7c10(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)&DAT_14382a4d0)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 32);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)&DAT_14382a4d0)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace f4m_1419e7ad0

// @f4 0x1419e7c10
namespace f4m_1419e7c10 {
// hkAabb20.h
struct hkAabb24_16_24
{
	union Coords
	{
		hkUint64 m_u64;
		struct
		{
			hkUint32 m_lyzzz;
			hkUint32 m_xxxhy;
		} m_comp;
	};

	__declspec(align(16)) Coords m_min;
	Coords m_max;
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
	__forceinline hkUint32 getMinXSortKey() const { return m_min.m_comp.m_xxxhy; }

	hkUint32 m_key;
};

// hkRadixSort.h
class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

// hk1AxisSweep16.h
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7c10
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = hkUint16(aabbs[i].getMinXSortKey());
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size * (sizeof(AABB) / 16));
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::sortAabbs(hkAabb24_16_24_WithKey* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb24_16_24_WithKey>& tempAabbs);
}   // namespace f4m_1419e7c10

// @f4 0x1419e7d40
namespace f4m_1419e7d40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpConstraintData;

class hkpBridgeConstraintAtom
{
public:
    uint8_t unknown000[8];
    void* callData;
    hkpConstraintData* constraintData;
};

void hkBridgeConstraintAtom_callData(class hkpConstraintData*, class hkpConstraintQueryIn const&, class hkpConstraintQueryOut&);

void FUN_1419e7d40(hkpBridgeConstraintAtom* object, hkpConstraintData* constraintData)
{
    object->callData = &hkBridgeConstraintAtom_callData;
    object->constraintData = constraintData;
}
}   // namespace f4m_1419e7d40

// @f4 0x1419e7d60
namespace f4m_1419e7d60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_1419e7d60(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace f4m_1419e7d60

// @f4 0x1419e7d70
namespace f4m_1419e7d70 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1419e7d70(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1419e7d70
