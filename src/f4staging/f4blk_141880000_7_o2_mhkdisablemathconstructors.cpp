// src/f4staging/f4blk_141880000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141887300
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141887300 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void normalizeRotations(hkQsTransformf* transformsInOut, int numTransforms);
};

// src: PC_PDB_2019 0x141887300
void hkaSkeletonUtils::normalizeRotations(hkQsTransformf* transformsInOut, int numTransforms)
{
    const hkUint32 numBlocks = numTransforms / 4;
    const hkUint32 rest = numTransforms % 4;
    for (hkUint32 i = 0; i < numBlocks; i++) {
        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot4_4vs4(transformsInOut[0].m_rotation.m_vec, transformsInOut[0].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec,
                                                transformsInOut[2].m_rotation.m_vec, transformsInOut[2].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, dots);
        hkVector4f invLength;
        invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(dots);
        transformsInOut[0].m_rotation.m_vec.mul(invLength.getComponent<0>());
        transformsInOut[1].m_rotation.m_vec.mul(invLength.getComponent<1>());
        transformsInOut[2].m_rotation.m_vec.mul(invLength.getComponent<2>());
        transformsInOut[3].m_rotation.m_vec.mul(invLength.getComponent<3>());
        transformsInOut += 4;
    }
    for (hkUint32 i = 0; i < rest; i++)
        transformsInOut[i].m_rotation.normalize();
}
}   // namespace f4m_141887300
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418878e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418878e0 {
// src: rebuilt from the listing and PDB layouts; bit-field ops ported from Havok 2014.1 Common/Base/Container/BitField/hkBitField.inl (assignAll:75, assignRange:95, orWith:274, andWith:294, bitCount:378, anyIsSet:520; all HK_FORCE_INLINE) and the hkBitField.h:58 hkBitFieldStorage(int startBit,int numBits) ctor (HK_FORCE_INLINE), added to the PDB layout class as in the SDK
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkaSkeletonUtils::hasValidPartitions (0x1418878e0, 1080 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?hasValidPartitions@hkaSkeletonUtils@@SA?AVhkBool@@AEBVhkaSkeleton@@@Z
// signature:  public: static class hkBool __cdecl hkaSkeletonUtils::hasValidPartitions(class hkaSkeleton const &)
// params:     hkaSkeleton const & skeleton
// locals:     buffer, partitionsCoverage, currentPartitionCoverage  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418885b0 hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >::operator=
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkaSkeleton: virtuals declared in vftable order (1 entries)
// lines:      28 statement groups from the dev PDB line table (1.10.155 rva 0x18878d0, relocations only)
//   +0x00..+0x11 hkaskeletonutils.cpp:646  5 ins
//   +0x12..+0x20 hkaskeletonutils.cpp:647  4 ins
//   +0x21..+0x26 hkaskeletonutils.cpp:649  2 ins
//   +0x27..+0x43 hkaskeletonutils.cpp:673  6 ins
//   +0x44..+0x66 hkaskeletonutils.cpp:653  6 ins
//   +0x67..+0x6a hkaskeletonutils.cpp:654  1 ins
//   +0x6b..+0x6e hkaskeletonutils.cpp:655  1 ins
//   +0x6f..+0x77 hkaskeletonutils.cpp:653  2 ins
//   +0x78..+0x7a hkaskeletonutils.cpp:655  1 ins
//   +0x7b..+0x85 hkaskeletonutils.cpp:656  2 ins
//   +0x86..+0x88 hkaskeletonutils.cpp:653  1 ins
//   +0x89..+0x8b hkaskeletonutils.cpp:654  1 ins
//   +0x8c..+0x8e hkaskeletonutils.cpp:655  1 ins
//   +0x8f..+0xa6 hkaskeletonutils.cpp:653  6 ins
//   +0xa7..+0xc2 hkaskeletonutils.cpp:654  7 ins
//   +0xc3..+0xdd hkaskeletonutils.cpp:655  7 ins
//   +0xde..+0xff hkaskeletonutils.cpp:656  6 ins
//   +0x100..+0x103 hkaskeletonutils.cpp:658  1 ins
//   +0x104..+0x1ad hkaskeletonutils.cpp:659  55 ins  calls ??4?$hkBitFieldStorage@V?$hkInplaceArray@I$07UhkContainerHea
//   +0x1ae..+0x1eb hkaskeletonutils.cpp:662  15 ins
//   +0x1ec..+0x220 hkaskeletonutils.cpp:663  18 ins
//   +0x221..+0x24a hkaskeletonutils.cpp:668  13 ins
//   +0x24b..+0x261 hkaskeletonutils.cpp:669  8 ins
//   +0x262..+0x274 hkaskeletonutils.cpp:656  4 ins
//   +0x275..+0x288 hkaskeletonutils.cpp:665  5 ins
//   +0x289..+0x405 hkaskeletonutils.cpp:672  86 ins  calls qword ptr [rax + 0x20], qword ptr [rax + 0x20], qword ptr [rax + 0x20]
//   +0x406..+0x412 hkaskeletonutils.cpp:673  5 ins
//   +0x413..+0x437 hkaskeletonutils.cpp:665  7 ins
//   statement order: 646 647 649 673 653 654 655 653 655 656 653 654 655 653 654 655 656 658 659 662 663 668 669 656 665 672 673 665
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaSkeletonUtils.obj  (module hkaSkeletonUtils.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Animation/Animation/Rig/hkaSkeletonUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  Havok/animation/animation/rig/hkaskeletonutils.h:23
// types:      6 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkaSkeletonUtils;
// Havok/animation/animation/rig/hkaskeletonutils.h:23  (size 0x1)
class hkaSkeletonUtils
{
public:
    static hkBool hasValidPartitions(hkaSkeleton const & skeleton) throw();   // the target
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaSkeleton();   // slot 0 (+0x0)
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
// havok/source/animation/animation/rig/hkabone.h:17  (size 0x10)
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
// Havok/common/base/container/bitfield/hkbitfield.h:43  (size 0x38)
template<> struct hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >
{
    hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > & operator=(hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > const & __that) throw();   // callee 0x1418885b0
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) { m_words.setSize((numBits + 31) >> 5); }
    hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x30
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaSkeletonUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkaSkeleton hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 136 ? 1 : -1];
typedef char hkl_off1_m_name[offsetof(hkl_t1, m_name) == 16 ? 1 : -1];
typedef char hkl_off1_m_parentIndices[offsetof(hkl_t1, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off1_m_bones[offsetof(hkl_t1, m_bones) == 40 ? 1 : -1];
typedef char hkl_off1_m_referencePose[offsetof(hkl_t1, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off1_m_referenceFloats[offsetof(hkl_t1, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off1_m_floatSlots[offsetof(hkl_t1, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off1_m_localFrames[offsetof(hkl_t1, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off1_m_partitions[offsetof(hkl_t1, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 0 ? 1 : -1];
typedef char hkl_off2_m_lockTranslation[offsetof(hkl_t2, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_localFrame[offsetof(hkl_t3, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off3_m_boneIndex[offsetof(hkl_t3, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_name[offsetof(hkl_t4, m_name) == 0 ? 1 : -1];
typedef char hkl_off4_m_startBoneIndex[offsetof(hkl_t4, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off4_m_numBones[offsetof(hkl_t4, m_numBones) == 10 ? 1 : -1];
typedef hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 56 ? 1 : -1];
typedef char hkl_off5_m_words[offsetof(hkl_t5, m_words) == 0 ? 1 : -1];
typedef char hkl_off5_m_numBits[offsetof(hkl_t5, m_numBits) == 48 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts; bit-field operations ported from havokstuff 2014 SDK Common/Base/Container/BitField/hkBitField.inl
// (assignRange :111 HK_FORCE_INLINE, assignAll :97, anyIsSet :~560, andWith/orWith via inplaceBitwiseOp :~190, bitCount :~385; all HK_FORCE_INLINE)
typedef hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > BF;

static __forceinline void bf_zero(BF& b)
{
    hkString::memSet4(b.m_words.begin(), 0, b.m_words.getSize());
}

static __forceinline void bf_assignAll(BF& b, int bitVal)
{
    hkString::memSet4(b.m_words.begin(), -bitVal, b.m_words.getSize());
}

static __forceinline void bf_assignRange(BF& b, int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int sWord = (startBit >> 5);
    const int eWord = (endBit >> 5);
    const int sMask = (-1 << (startBit & 31));
    const int eMask = ~(-1 << (endBit & 31));
    const hkUint32 c = (hkUint32)-bitVal;

    hkUint32* __restrict words = b.m_words.begin();
    if ( sWord != eWord )
    {
        words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
        if ( eMask )
        {
            words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
        }
        hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
    }
    else
    {
        const int mask = sMask & eMask;
        if ( mask )
        {
            words[sWord] = (words[sWord] & (~mask)) | (c & mask);
        }
    }
}

static __forceinline void bf_andWith(BF& ret, const BF& a)
{
    hkUint32* __restrict wThis = &ret.m_words.begin()[0];
    const hkUint32* __restrict wOther = a.m_words.begin();
    int len = a.m_words.getSize();
    while ( len-- )
    {
        wThis[len] = wThis[len] & wOther[len];
    }
}

static __forceinline void bf_orWith(BF& ret, const BF& a)
{
    hkUint32* __restrict wThis = &ret.m_words.begin()[0];
    const hkUint32* __restrict wOther = a.m_words.begin();
    int len = a.m_words.getSize();
    while ( len-- )
    {
        wThis[len] = wThis[len] | wOther[len];
    }
}

static __forceinline bool bf_anyIsSet(const BF& b)
{
    const int bitEnd = b.m_numBits - 1;
    hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;
    for (int k = b.m_words.getSize() - 1; k >= 0; k--, endMask = (hkUint32)-1)
    {
        if ( b.m_words[k] & endMask )
        {
            return true;
        }
    }
    return false;
}

static __forceinline int bf_bitCount(const BF& b)
{
    int count = 0;
    const hkUint32* __restrict words = b.m_words.begin();
    const int numWords = b.m_words.getSize();
    const int bitEnd = b.m_numBits - 1;
    hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;

    for (int ei = numWords - 1; ei >= 0; ei--, endMask = (hkUint32)-1)
    {
        count += hkMath::countBitsSet(words[ei] & endMask);
    }
    return count;
}

hkBool hkaSkeletonUtils::hasValidPartitions(const hkaSkeleton& skeleton) throw()
{
    if ( skeleton.m_partitions.getSize() == 0 )
    {
        return true;
    }

    BF partitionsCoverage(0, 256);
    bf_zero(partitionsCoverage);
    BF currentPartitionCoverage(0, 256);
    bf_zero(currentPartitionCoverage);
    BF buffer(0, 256);
    bf_zero(buffer);

    hkBool result;
    for (int i = 0; i < skeleton.m_partitions.getSize(); i++)
    {
        const hkaSkeleton::Partition& p = skeleton.m_partitions[i];
        bf_assignRange(currentPartitionCoverage, p.m_startBoneIndex, p.m_numBones, 1);
        buffer = partitionsCoverage;
        bf_andWith(buffer, currentPartitionCoverage);
        if ( bf_anyIsSet(buffer) )
        {
            return false;
        }
        bf_orWith(partitionsCoverage, currentPartitionCoverage);
        bf_assignAll(currentPartitionCoverage, 0);
    }

    result = ( bf_bitCount(partitionsCoverage) == skeleton.m_bones.getSize() );
    return result;
}
}   // namespace f4m_1418878e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
