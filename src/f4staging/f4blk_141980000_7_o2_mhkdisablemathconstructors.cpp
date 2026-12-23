// src/f4staging/f4blk_141980000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419872d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419872d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

class hkaSkeleton;
class hkaMirroredSkeleton : public hkReferencedObject {
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;

    void canonicalize(hkQuaternionf&, float, const hkQuaternionf[], int);
public:
    void setBoneInvariant(int, const hkQuaternionf&);
    short getBonePair(short) const;
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf&, float, const hkQsTransformf*);
};
extern int FUN_1419881d0(const hkaMirroredSkeleton*);

// src: PC_PDB_2019 0x1419872d0
void hkaMirroredSkeleton::setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf& worldAxis, float tolerance,
        const hkQsTransformf* poseModelSpace) {
    setBoneInvariant(-1, worldAxis);
    const hkQuaternionf cardinals[] = {
        hkQuaternionf(1.0f, 0.0f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 1.0f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 1.0f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 0.0f, 1.0f),
        hkQuaternionf(0.707106769f, 0.707106769f, 0.0f, 0.0f),
        hkQuaternionf(0.707106769f, -0.707106769f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, 0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, -0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 0.707106769f, 0.707106769f),
        hkQuaternionf(0.0f, 0.0f, 0.707106769f, -0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.707106769f, 0.0f),
        hkQuaternionf(0.707106769f, 0.0f, -0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, 0.0f, 0.707106769f),
        hkQuaternionf(0.0f, 0.707106769f, 0.0f, -0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.0f, 0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.0f, -0.707106769f),
        hkQuaternionf(0.5f, 0.5f, 0.5f, 0.5f),
        hkQuaternionf(0.5f, 0.5f, 0.5f, -0.5f),
        hkQuaternionf(0.5f, 0.5f, -0.5f, 0.5f),
        hkQuaternionf(0.5f, 0.5f, -0.5f, -0.5f),
        hkQuaternionf(0.5f, -0.5f, 0.5f, 0.5f),
        hkQuaternionf(0.5f, -0.5f, 0.5f, -0.5f),
        hkQuaternionf(0.5f, -0.5f, -0.5f, 0.5f),
        hkQuaternionf(0.5f, -0.5f, -0.5f, -0.5f)
    };
    for (int i = 0; i < FUN_1419881d0(this); ++i) {
        hkQuaternionf relative, axis;
        relative.setInverseMul(poseModelSpace[i].m_rotation, worldAxis);
        axis.setMul(relative, poseModelSpace[getBonePair((short)i)].m_rotation);
        axis.normalize();
        canonicalize(axis, tolerance, cardinals, 24);
        setBoneInvariant(i, axis);
    }
}
}   // namespace f4m_1419872d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419877f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419877f0 {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (hkaMirroredSkeleton.cpp lines 265-310)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
class hkLocalFrame;
struct hkStringMapOperations;
class hkaBone;
class hkaMirroredSkeleton;
class hkaSkeleton;
struct hkStringMapOperations
{
};
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
template<> class hkStringMap<char const *,hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;   // 0x0
};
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
class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaMirroredSkeleton();   // slot 0 (+0x0)
    static void computeBonePairingFromNames(hkArrayBase<hkStringPtr> const & ltag, hkArrayBase<hkStringPtr> const & rtag, hkaSkeleton const * skeleton, short * bonePairMap) throw();   // the target
    short* m_bonePairMap;   // 0x10
    short* m_partitionPairMap;   // 0x18
    const hkaSkeleton* m_skeleton;   // 0x20
    const short* m_parentIndices;   // 0x28
    int m_numBones;   // 0x30
    hkQuaternionf* m_boneInvariants;   // 0x38
    hkStringMap<char const *,hkContainerHeapAllocator> m_annotationNameMap;   // 0x40
    const hkaSkeleton::Partition* m_partitions;   // 0x58
    short m_numPartitions;   // 0x60
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
extern "C" int FUN_14175be00(const hkStringBuf* self, char const * other);   // hkStringBuf::compareToIgnoreCase (its decorated name ?compareToIgnoreCase@hkStringBuf@@QEBAHPEBD@Z is not in the checker's symbol map, so the call binds by address)

typedef hkStringMap<char const *,hkContainerHeapAllocator> hkl_t5;


// src: rebuilt from the listing and PDB layouts (hkaMirroredSkeleton.cpp)
void hkaMirroredSkeleton::computeBonePairingFromNames(const hkArrayBase<hkStringPtr>& ltag, const hkArrayBase<hkStringPtr>& rtag, const hkaSkeleton* skeleton, short* bonePairMap) throw()
{
    const int numBones = skeleton->m_bones.getSize();
    for (short i = 0; i < numBones; i++)
    {
        short paired = i;
        for (int t = 0; t < ltag.getSize(); t++)
        {
            hkStringBuf name((const char*)skeleton->m_bones[i].m_name);
            const char unique[2] = { (char)0xff, 0 };
            name.replace(ltag[t], unique, hkStringBuf::REPLACE_ALL);
            name.replace(rtag[t], ltag[t], hkStringBuf::REPLACE_ALL);
            name.replace(unique, rtag[t], hkStringBuf::REPLACE_ALL);
            for (short j = 0; j < numBones; j++)
            {
                if (j != i && FUN_14175be00(&name, skeleton->m_bones[j].m_name) == 0) { paired = j; break; }
            }
            if (paired != i) break;
        }
        bonePairMap[i] = paired;
    }
}
}   // namespace f4m_1419877f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141987cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141987cc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (class name and members)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    static void inplaceSwap(hkQsTransformf* qInOut, const hkInt16* bonePairMap, int numBones);
    static void mirrorBonesNormal(
        hkQsTransformf* qInOut,
        const hkInt16* parentIndices,
        const hkQuaternionf* qInvariants,
        const hkInt16* bonePairMap,
        int numBones);
};

// src: PC_PDB_2019 0x141987cc0
void hkaMirroredSkeleton::mirrorBonesNormal(
    hkQsTransformf* qInOut,
    const hkInt16* parentIndices,
    const hkQuaternionf* qInvariants,
    const hkInt16* bonePairMap,
    int numBones)
{
    if (numBones > 0) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(numBones); ++i, ++parentIndices) {
            int p = *parentIndices;
            hkQuaternionf qTmp;
            qTmp.setMulInverse(qInOut[i].m_rotation, qInvariants[i + 1]);
            qInOut[i].m_rotation.setMul(qInvariants[p + 1], qTmp);

            hkVector4f t = qInOut[i].m_translation;
            t._setRotatedDir(qInvariants[p + 1], t);
            qInOut[i].m_translation.setNeg<4>(t);
        }
    }
    inplaceSwap(qInOut, bonePairMap, numBones);
}
}   // namespace f4m_141987cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141987ea0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141987ea0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (class name and members)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    static void inplaceSwap(hkQsTransformf* qInOut, const hkInt16* bonePairMap, int numBones);
    static void mirrorBonesAdditive(
        hkQsTransformf* qInOut,
        const hkInt16* parentIndices,
        const hkQuaternionf* qInvariants,
        const hkInt16* bonePairMap,
        int numBones);
};

// src: PC_PDB_2019 0x141987ea0
void hkaMirroredSkeleton::mirrorBonesAdditive(
    hkQsTransformf* qInOut,
    const hkInt16* parentIndices,
    const hkQuaternionf* qInvariants,
    const hkInt16* bonePairMap,
    int numBones)
{
    if (numBones > 0) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(numBones); ++i, ++parentIndices) {
            int p = *parentIndices;
            hkQuaternionf qTmp;
            qTmp.setMulInverse(qInOut[i].m_rotation, qInvariants[p + 1]);
            qInOut[i].m_rotation.setMul(qInvariants[p + 1], qTmp);

            hkVector4f t = qInOut[i].m_translation;
            t._setRotatedDir(qInvariants[p + 1], t);
            qInOut[i].m_translation.setNeg<4>(t);
        }
    }
    inplaceSwap(qInOut, bonePairMap, numBones);
}
}   // namespace f4m_141987ea0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
