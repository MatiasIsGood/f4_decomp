// src/f4staging/f4blk_1419e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e6080
namespace f4m_1419e6080 {
struct hkAabb_1419e6080 {
    uint64_t m_min64;
    uint64_t m_max64;
    uint32_t m_key;
    uint32_t m_unk14;
    uint64_t m_unk18;

    __forceinline uint32_t getMinX() const { return ((const uint32_t*)&m_min64)[1]; }
    __forceinline uint32_t getMaxX() const { return ((const uint32_t*)&m_max64)[1]; }
    __forceinline uint32_t getKey() const { return m_key; }
    __forceinline uint64_t yzDisjoint(const hkAabb_1419e6080& other) const {
        uint64_t d0 = other.m_max64 - m_min64;
        uint64_t d1 = m_max64 - other.m_min64;
        return (d0 | d1) & 0x0000008000800000ull;
    }
};

struct KeyPair_1419e6080 { uint32_t m_keyA; uint32_t m_keyB; };
struct hkPadSpu_1419e6080 { int32_t m_storage; };

static __forceinline KeyPair_1419e6080* scanList_1419e6080(
    const hkAabb_1419e6080& a,
    const hkAabb_1419e6080* __restrict pb,
    KeyPair_1419e6080* __restrict currentPair,
    const KeyPair_1419e6080* __restrict endPair,
    hkPadSpu_1419e6080& numPairsSkipped)
{
    uint32_t maxX = a.getMaxX();
    if (pb->getMinX() <= maxX) {
        do {
            uint64_t yz0 = a.yzDisjoint(pb[0]);
            uint64_t yz1 = a.yzDisjoint(pb[1]);
            if ((yz0 & yz1) == 0) {
                if (yz0 == 0) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[0].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
                if (yz1 == 0 && pb[1].getMinX() <= maxX) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[1].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
            }
            pb += 2;
        } while (pb->getMinX() <= maxX);
    }
    return currentPair;
}

struct hk1AxisSweepT_1419e6080 {
    static int32_t collide(const hkAabb_1419e6080* pa, int32_t numA, KeyPair_1419e6080* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu_1419e6080& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e6080
int32_t hk1AxisSweepT_1419e6080::collide(const hkAabb_1419e6080* pa, int32_t numA, KeyPair_1419e6080* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu_1419e6080& numPairsSkipped) {
    KeyPair_1419e6080* endPair = pairsOut + maxNumPairs;
    numPairsSkipped.m_storage = 0;
    KeyPair_1419e6080* currentPair = pairsOut;

    for (int32_t i = numA - 1; i > 0; --i, ++pa) {
        currentPair = scanList_1419e6080(*pa, pa + 1, currentPair, endPair, numPairsSkipped);
    }
    return (int32_t)(currentPair - pairsOut);
}
}   // namespace f4m_1419e6080

// @f4 0x1419e6590
namespace f4m_1419e6590 {
struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;
};
extern const __m128i DAT_14383af30;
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
static inline Pair *emit(const hkAabb16 &a,
                         const hkAabb16 &b, Pair *__restrict out,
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
  unsigned maxX = pa->m_max[0];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = DAT_142df0130;
  while (boxes[0].m_min[0] <= maxX) {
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
      if ((hit & 2) && boxes[1].m_min[0] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min[0] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min[0] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e6590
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
  const __m128i sentinel = DAT_14383af30;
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
template class hk1AxisSweepT<unsigned short, hkAabb16>;
}   // namespace f4m_1419e6590

// @f4 0x1419e6cc0
namespace f4m_1419e6cc0 {
struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;
  void getKey(unsigned &key) const { key = (m_key1 << 16) | m_key; }
};
extern const __m128i DAT_14383af40;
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
static inline Pair *emit(const hkAabb16 &a,
                         const hkAabb16 &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    a.getKey(out->m_keyA);
    b.getKey(out->m_keyB);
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
  unsigned maxX = pa->m_max[0];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = DAT_142df0130;
  while (boxes[0].m_min[0] <= maxX) {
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
      if ((hit & 2) && boxes[1].m_min[0] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min[0] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min[0] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e6cc0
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
  const __m128i sentinel = DAT_14383af40;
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
template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace f4m_1419e6cc0

// @f4 0x1419e6fb0
namespace f4m_1419e6fb0 {
// src: PDB 1.10.155 for the size (16 bytes, the base of hkAabb24_16_24_WithKey); field names reasoned.
// 24 bits of x, 16 of y and 24 of z per corner: the high dword of each corner holds the x bits the sweep sorts and
// compares on, bytes 2..5 of each corner hold y and z.
struct hkAabb24_16_24
{
    hkUint32 m_min[2];
    hkUint32 m_max[2];
};

// src: PDB 1.10.155
struct __declspec(align(16)) hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    hkUint32 m_key;
};

// The sign bits of the y and z halves of a packed corner dword.
extern const __m128i DAT_142df0130;

// src: PC_PDB_2019 (Havok/Common/Base/Algorithm/Collide/1AxisSweep16)
template <typename KEY, typename AABB>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        KEY m_keyA;
        KEY m_keyB;
    };

    static int collideSIMD(const AABB* pa, int numA, void* buffer, int bufferSizeInBytes,
        KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
    static int collideSIMD(const AABB* pa, int numA, const AABB* pb, int numB, void* buffer, int bufferSizeInBytes,
        KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: PC_PDB_2019 (hk1AxisSweepT_scanListSIMD<flip, KEY, AABB>, its out-of-line copies are 0x1419e3a40..0x1419e4210)
// Sweeps one aabb against the run of list aabbs that start inside its x extent, four at a time: the y and z overlap
// of four list aabbs is tested at once on their packed corner dwords (minPtr / maxPtr), x is checked per aabb.
template <int flip, typename KEY, typename AABB>
__forceinline typename hk1AxisSweepT<KEY, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(const AABB& query,
    const AABB* __restrict pb, const hkUint16* minPtr, const hkUint16* maxPtr,
    typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KEY, AABB>::KeyPair* pairsEnd, hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector q; q.load<4>((const hkUint32*)&query);
    q.setShiftLeft128<2>(q);
    const hkUint32 maxX = query.m_max[1];
    hkIntVector queryMax; queryMax.setBroadcast<2>(q);
    hkIntVector queryMin; queryMin.setBroadcast<0>(q);
    hkIntVector mask; mask.load<4>((const hkUint32*)&DAT_142df0130);

    const AABB* __restrict b = pb;
    while (b->m_min[1] <= maxX)
    {
        hkIntVector listMin; listMin.loadNotAligned<4>((const hkUint32*)minPtr);
        hkIntVector listMax; listMax.loadNotAligned<4>((const hkUint32*)maxPtr);
        listMax.setSubU32(listMax, queryMin);
        listMin.setSubU32(queryMax, listMin);
        listMax.setOr(listMax, listMin);
        listMax.setAnd(listMax, mask);
        const int hits = listMax.equalZeroS32().getMask();
        if (hits)
        {
            if (hits & 1)
            {
                if (pairsOut < pairsEnd)
                {
                    pairsOut->m_keyA = flip ? b[0].m_key : query.m_key;
                    pairsOut->m_keyB = flip ? query.m_key : b[0].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (hits & 2)
            {
                if (b[1].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[1].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[1].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
            if (hits & 4)
            {
                if (b[2].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[2].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[2].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
            if (hits & 8)
            {
                if (b[3].m_min[1] <= maxX)
                {
                    if (pairsOut < pairsEnd)
                    {
                        pairsOut->m_keyA = flip ? b[3].m_key : query.m_key;
                        pairsOut->m_keyB = flip ? query.m_key : b[3].m_key;
                        pairsOut++;
                    }
                    else
                    {
                        ++numPairsSkipped;
                    }
                }
            }
        }
        b += 4;
        minPtr += 8;
        maxPtr += 8;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e6fb0
template <typename KEY, typename AABB>
int hk1AxisSweepT<KEY, AABB>::collideSIMD(const AABB* pa, int numA, const AABB* pb, int numB, void* buffer,
    int bufferSizeInBytes, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    const KeyPair* pairsEnd = pairsOut + maxNumPairs;
    KeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;

    // Transpose the y/z corner dwords of the a aabbs into a min and a max array, four aabbs at a time.
    hkUint16* minPtrB = (hkUint16*)buffer;
    hkUint16* maxPtrB = minPtrB + numB + 8;
    hkUint16* minPtrA = minPtrB;
    hkUint16* maxPtrA = maxPtrB;
    for (int i = 0; i < numA; i += 4)
    {
        hkIntVector a0; a0.load<4>((const hkUint32*)&pa[i + 0]);
        hkIntVector a1; a1.load<4>((const hkUint32*)&pa[i + 1]);
        hkIntVector a2; a2.load<4>((const hkUint32*)&pa[i + 2]);
        hkIntVector a3; a3.load<4>((const hkUint32*)&pa[i + 3]);
        a0.setShiftLeft128<2>(a0);
        a1.setShiftLeft128<2>(a1);
        a2.setShiftLeft128<2>(a2);
        a3.setShiftLeft128<2>(a3);
        a0.setPermutation<hkVectorPermutation::XZYW>(a0);
        a1.setPermutation<hkVectorPermutation::XZYW>(a1);
        a2.setPermutation<hkVectorPermutation::XZYW>(a2);
        a3.setPermutation<hkVectorPermutation::XZYW>(a3);
        hkIntVector a02; a02.setMergeHead32(a0, a2);
        hkIntVector a13; a13.setMergeHead32(a1, a3);
        hkIntVector mins; mins.setMergeHead32(a02, a13);
        hkIntVector maxs; maxs.setMergeTail32(a02, a13);
        mins.store<4>((hkUint32*)(minPtrB + i * 2));
        maxs.store<4>((hkUint32*)(maxPtrB + i * 2));
    }

    // Sweep both lists in x order: whichever aabb starts first is tested against the other list.
    for (;;)
    {
        if (pb->m_min[1] < pa->m_min[1])
        {
            pairs = hk1AxisSweepT_scanListSIMD<1, KEY, AABB>(*pb, pa, minPtrB, maxPtrB, pairs, pairsEnd, numPairsSkipped);
            pb++;
            minPtrB += 2;
            maxPtrB += 2;
            if (--numB <= 0)
            {
                break;
            }
        }
        else
        {
            pairs = hk1AxisSweepT_scanListSIMD<0, KEY, AABB>(*pa, pb, minPtrA, maxPtrA, pairs, pairsEnd, numPairsSkipped);
            pa++;
            minPtrA += 2;
            maxPtrA += 2;
            if (--numA <= 0)
            {
                break;
            }
        }
    }
    return int(pairs - pairsOut);
}

template int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collideSIMD(const hkAabb24_16_24_WithKey*, int,
    const hkAabb24_16_24_WithKey*, int, void*, int, KeyPair* __restrict, int, hkPadSpu<int>&);
}   // namespace f4m_1419e6fb0
